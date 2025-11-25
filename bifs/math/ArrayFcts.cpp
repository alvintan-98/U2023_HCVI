// ****************************** Unison ***************************************
// ArrayFcts.cpp
// Source for array math functions
// ****************************** Unison ***************************************

#include "Unison.h"
#include <MtStack.h>
#include "list"
#include "bitset"
#include "VarSites.h"
#include "stdint.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include <limits.h>
#include <math.h>

namespace UTL {
  UTL_MATH MATH; // useless since all methods are static be still define for completeness
}

//######################################################################
//###########    Min       #############################################
//######################################################################

// Compares values in array and returns smaller one.
// Parameters:
// array_from  - pointer to begining of array 
// array_to  - pointer to end of array 

template <class T>
T min(const T *array_from, const T *array_to)
{
	T result = 0;

	for (result = *array_from++; array_from != array_to; array_from++)
    {
		if (result > *array_from)
        result = *array_from;
    }
	return result;
}


//----------------------------------------------------------------------
//--------   Integer    ------------------------------------------------
//----------------------------------------------------------------------

IntS UTL_MATH::Min (const IntS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    IntS result = -1;

    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
		{
		result = min(array_from, array_to);
		}
    return result;
    }

IntS UTL_MATH::Min (const IntS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    IntS result = -1;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = min(array_from, array_to);
        }
    return result;
    }

#ifdef ENABLE_3D
IntS UTL_MATH::Min (const IntS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    IntS result = -1;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = min(array_from, array_to);
        }
    return result;
    }
#endif

//
// Single site min routine
//
void min_iss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const int *array_from, *array_to;
    int       *result_from, *result_to;
    
    
    if (stack.PopConstInt (array_from, array_to) &&
		stack.PopInt (result_from, result_to) )
        {        
            *result_from = min(array_from, array_to);                    
        }
    }


IntM UTL_MATH::Min (const IntM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (min_iss, stack);
    return result;
    }

IntM UTL_MATH::Min (const IntM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (min_iss, stack);
    return result;
    }

#ifdef ENABLE_3D
IntM UTL_MATH::Min (const IntM3D& Array)
{
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (min_iss, stack);
    return result;
}
#endif

//----------------------------------------------------------------------
//--------   Unsigned   ------------------------------------------------
//----------------------------------------------------------------------

UnsignedS UTL_MATH::Min (const UnsignedS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    UnsignedS result = 0;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = min(array_from, array_to);
        }
    return result;
    }

UnsignedS UTL_MATH::Min (const UnsignedS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    UnsignedS result = 0;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = min(array_from, array_to);
        }
    return result;
    }

#ifdef ENABLE_3D
UnsignedS UTL_MATH::Min (const UnsignedS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    UnsignedS result = 0;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = min(array_from, array_to);
        }
    return result;
    }
#endif

//
// Single site min routine
//
void min_uss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const unsigned *array_from, *array_to;
    unsigned       *result_from, *result_to;
    
    if (stack.PopConstUnsigned (array_from, array_to) &&
		stack.PopUnsigned (result_from, result_to) )
        {        
        *result_from = min(array_from, array_to);                    
        }
    }


UnsignedM UTL_MATH::Min (const UnsignedM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (min_uss, stack);
    return result;
    }

UnsignedM UTL_MATH::Min (const UnsignedM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (min_uss, stack);
    return result;
    }

#ifdef ENABLE_3D
UnsignedM UTL_MATH::Min (const UnsignedM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (min_uss, stack);
    return result;
    }
#endif


//------------------------------------------------------------------------------
//--------   Float      --------------------------------------------------------
//------------------------------------------------------------------------------

FloatS UTL_MATH::Min (const FloatS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    FloatS result = -1;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = min(array_from, array_to);
        }

    return result;
    }

FloatS UTL_MATH::Min (const FloatS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    FloatS result = -1;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = min(array_from, array_to);
		}
    return result;
    }

#ifdef ENABLE_3D
FloatS UTL_MATH::Min (const FloatS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    FloatS result = -1;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = min(array_from, array_to);
        }
    return result;
    }
#endif

//
// Single site min routine
//
void min_fss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const double *array_from, *array_to;
    double       *result_from, *result_to;
    
    if (stack.PopConstFloat (array_from, array_to) &&
		stack.PopFloat (result_from, result_to) )
        {        
        *result_from = min(array_from, array_to);                    
        }
    }


FloatM UTL_MATH::Min (const FloatM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1.0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (min_fss, stack);
    return result;
    }

FloatM UTL_MATH::Min (const FloatM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1.0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (min_fss, stack);
    return result;
    }

#ifdef ENABLE_3D
FloatM UTL_MATH::Min (const FloatM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1.0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (min_fss, stack);
    return result;
    }
#endif

//------------------------------------------------------------------------------
//--------   Min 2 Values  -----------------------------------------------------
//------------------------------------------------------------------------------

// Compares two values and returns smaller one.
// Parameters:
// v1  - specifies the first of two values.
// v2  - specifies the second of two values.

template <class T>
T min_2(const T& v1, const T& v2)
{
	if (v1 > v2)
		return v2;
    
	return v1;
}

IntS UTL_MATH::Min (const IntS& Value1, const IntS& Value2)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	return min_2(Value1, Value2);
    
    }

IntM UTL_MATH::Min (const IntM& Value1, const IntM& Value2)
    {
    UTL_TRACE_BIFS_MSITE(); 

    IntM result = Value1;
        
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
		result[*si1] = min_2(Value1[*si1], Value2[*si1]);        
        }

    return result;
    }

UnsignedS UTL_MATH::Min (const UnsignedS& Value1, const UnsignedS& Value2)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	return min_2(Value1, Value2);
    }

UnsignedM UTL_MATH::Min (const UnsignedM& Value1, const UnsignedM& Value2)
    {
    UTL_TRACE_BIFS_MSITE(); 

    UnsignedM result = Value1;
        
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        result[*si1] = min_2(Value1[*si1], Value2[*si1]);
        }

    return result;
    }

FloatS UTL_MATH::Min (const FloatS& Value1, const FloatS& Value2)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    return min_2(Value1, Value2);
    }

FloatM UTL_MATH::Min (const FloatM& Value1, const FloatM& Value2)
    {
    UTL_TRACE_BIFS_MSITE(); 

    FloatM result = Value1;
        
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        result[*si1] = min_2(Value1[*si1], Value2[*si1]);
        }

    return result;
    }




//######################################################################
//###########    Max       #############################################
//######################################################################
 
// Compares values in array and returns larger one.
// Parameters:
// array_from  - pointer to begining of array 
// array_to  - pointer to end of array 

template <class T>
T max(const T *array_from, const T *array_to)
{
	T result = 0;

	for (result = *array_from++; array_from != array_to; array_from++)
    {
		if (result < *array_from)
        result = *array_from;
    }
	return result;
}
 
//----------------------------------------------------------------------
//--------   Integer    ------------------------------------------------
//----------------------------------------------------------------------

IntS UTL_MATH::Max (const IntS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    IntS result = 0;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = max(array_from, array_to);
        }
    return result;
    }

IntS UTL_MATH::Max (const IntS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    IntS result = 0;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = max(array_from, array_to);
        }
    return result;
    }

#ifdef ENABLE_3D
IntS UTL_MATH::Max (const IntS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    IntS result = 0;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = max(array_from, array_to);
        }
    return result;
   }
#endif

//
// Single site max routine
//
void max_iss (UTL_MT_StackS& stack)
    // This function computes max for a single site array.
    {
    // Pop pointers to the arguments from the stack:
    const int *array_from, *array_to;
    int       *result_from, *result_to;
    
    if (stack.PopConstInt (array_from, array_to) &&
		stack.PopInt (result_from, result_to) )
        {        
        *result_from = max(array_from, array_to);        
        }
    }

IntM UTL_MATH::Max (const IntM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (max_iss, stack);
    return result;
    }

IntM UTL_MATH::Max (const IntM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (max_iss, stack);
    return result;
    }

#ifdef ENABLE_3D
IntM UTL_MATH::Max (const IntM3D& Array)
{
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (max_iss, stack);
    return result;
}
#endif

//----------------------------------------------------------------------
//--------   Unsigned   ------------------------------------------------
//----------------------------------------------------------------------

UnsignedS UTL_MATH::Max (const UnsignedS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    UnsignedS result = 0;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = max(array_from, array_to);
        }
    return result;
    }

UnsignedS UTL_MATH::Max (const UnsignedS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    UnsignedS result = 0;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = max(array_from, array_to);
        }
    return result;
    }

#ifdef ENABLE_3D
UnsignedS UTL_MATH::Max (const UnsignedS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    UnsignedS result = 0;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = max(array_from, array_to);
        }
    return result;
    }
#endif

//
// Single site max routine
//
void max_uss (UTL_MT_StackS& stack)
    // This function computes max for a single site array.
    {
    // Pop pointers to the arguments from the stack:
    const unsigned *array_from, *array_to;
    unsigned       *result_from, *result_to;    
    
    if (stack.PopConstUnsigned (array_from, array_to) &&
		stack.PopUnsigned (result_from, result_to) )
        {
        *result_from = max(array_from, array_to);
        }
    }

UnsignedM UTL_MATH::Max (const UnsignedM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (max_uss, stack);
    return result;
    }

UnsignedM UTL_MATH::Max (const UnsignedM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (max_uss, stack);
    return result;
    }

#ifdef ENABLE_3D
UnsignedM UTL_MATH::Max (const UnsignedM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (max_uss, stack);
    return result;
    }
#endif

//------------------------------------------------------------------------------
//--------   Float      --------------------------------------------------------
//------------------------------------------------------------------------------

FloatS UTL_MATH::Max (const FloatS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    FloatS result = 0;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = max(array_from, array_to);
        }
    return result;
    }
    
FloatS UTL_MATH::Max (const FloatS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    FloatS result = 0;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = max(array_from, array_to);
        }
    return result;
    }

#ifdef ENABLE_3D
FloatS UTL_MATH::Max (const FloatS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    FloatS result = 0;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = max(array_from, array_to);
        }
    return result;
    }
#endif

//
// Single site max routine
//
void max_fss (UTL_MT_StackS& stack)
    // This function computes max for a single site array.
    {
    // Pop pointers to the arguments from the stack:
    const double *array_from, *array_to;
    double       *result_from, *result_to;
    
    if (stack.PopConstFloat (array_from, array_to) &&
		stack.PopFloat (result_from, result_to) )
        {        
        *result_from = max(array_from, array_to);                    
        }
    }

FloatM UTL_MATH::Max (const FloatM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1.0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (max_fss, stack);
    return result;
    }

FloatM UTL_MATH::Max (const FloatM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1.0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (max_fss, stack);
    return result;
    }

#ifdef ENABLE_3D
FloatM UTL_MATH::Max (const FloatM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1.0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (max_fss, stack);
    return result;
    }
#endif

//------------------------------------------------------------------------------
//--------   Max 2 Values  -----------------------------------------------------
//------------------------------------------------------------------------------

// Compares two values and returns larger one.
// Parameters:
// v1  - specifies the first of two values.
// v2  - specifies the second of two values.

template <class T>
T max_2(const T& v1, const T& v2)
{
	if (v1 < v2)
		return v2;
    
	return v1;
}

IntS UTL_MATH::Max (const IntS& Value1, const IntS& Value2)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    return max_2(Value1, Value2);
    }

IntM UTL_MATH::Max (const IntM& Value1, const IntM& Value2)
    {
    UTL_TRACE_BIFS_MSITE(); 

    IntM result = Value1;
        
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        result[*si1] = max_2(Value1[*si1], Value2[*si1]);
        }

    return result;
    }

UnsignedS UTL_MATH::Max (const UnsignedS& Value1, const UnsignedS& Value2)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    return max_2(Value1, Value2);
    }

UnsignedM UTL_MATH::Max (const UnsignedM& Value1, const UnsignedM& Value2)
    {
    UTL_TRACE_BIFS_MSITE(); 

    UnsignedM result = Value1;
        
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        result[*si1] = max_2(Value1[*si1], Value2[*si1]);
        }

    return result;
    }

FloatS UTL_MATH::Max (const FloatS& Value1, const FloatS& Value2)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    return max_2(Value1, Value2);
    }

FloatM UTL_MATH::Max (const FloatM& Value1, const FloatM& Value2)
    {
    UTL_TRACE_BIFS_MSITE(); 

    FloatM result = Value1;
        
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        {
        result[*si1] = max_2(Value1[*si1], Value2[*si1]);
        }

    return result;
    }




//######################################################################
//###########    Xtrm      #############################################
//######################################################################

// Finds minimum and maxumum values in array.
// Parameters:
// array_from  - pointer to begining of array 
// array_to  - pointer to end of array
// offset - offset of array
// result - pointer to begining of resutl array

template <class T>
void extremum(const T *array_from, const T *array_to, int offset, T* result)
{
	T min, max;
    int min_i = 0, max_i = 0, index = 0;
        
	min = max = *array_from++;
	index++;
	
	// Go through the array values and find the min
	for (; array_from != array_to; array_from++, index++)
		{
		if (min > *array_from)
			{
			min = *array_from;
			min_i = index;
			}
		if (max < *array_from)
			{
			max = *array_from;
			max_i = index;
			}
		}
	
	result[0] = max; //*result++
	result[1] = max_i + offset;//(T)offset
	result[2] = min;
	result[3] = min_i + offset;		
}

//----------------------------------------------------------------------
//--------   Integer    ------------------------------------------------
//----------------------------------------------------------------------
IntS1D UTL_MATH::Xtrm (const IntS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();     
    IntS1D result(4, -1);
    int offset = 0 /* Array.GetOffset() */;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
			int *result_from, *result_to;
			if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))			
				extremum(array_from, array_to, offset, result_from);
        }

	return result;
    }

IntS1D UTL_MATH::Xtrm (const IntS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    IntS1D result(4, 0);
    int offset = 0 /* Array.GetOffset() */;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
			int *result_from, *result_to;
			if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))			
				extremum(array_from, array_to, offset, result_from);
        }
    
    return result;
    }

#ifdef ENABLE_3D
IntS1D UTL_MATH::Xtrm (const IntS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    IntS1D result(4, 0);
    int offset = 0 /* Array.GetOffset() */;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
			int *result_from, *result_to;
			if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))			
				extremum(array_from, array_to, offset, result_from);
        }
    
    return result;
    }
#endif

//
// Single site xtrm routine
//
void xtrm_iss (UTL_MT_StackS& stack)
    // This function computes xtrm for a single site array.
    {
    // Pop pointers to the arguments from the stack:
    const int *array_from, *array_to;
    int       *result_from, *result_to;        
    
    if (stack.PopConstInt (array_from, array_to) &&
		stack.PopInt (result_from, result_to) )
        {
		int offset = stack.PopIntS();
		extremum(array_from, array_to, offset, result_from);
        }
    }


IntM1D UTL_MATH::Xtrm (const IntM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM1D result(4, -1);

	IntM Offset(0 /* Array.GetOffset() */);

    UTL_MT_Stack stack;
    stack.Push (Array);	
    stack.Push (result);
	stack.Push (Offset);
    UTL_MT_Execute (xtrm_iss, stack);
    
    return result;
    }


IntM1D UTL_MATH::Xtrm (const IntM2D& Array)
    {
     UTL_TRACE_BIFS_MSITE(); 
    
    IntM1D result(4, -1);
    IntM Offset(0 /* Array.GetOffset() */);
    
    UTL_MT_Stack stack;
    stack.Push (Array);	
    stack.Push (result);
	stack.Push (Offset);
    UTL_MT_Execute (xtrm_iss, stack);
    
    return result;
    }

#ifdef ENABLE_3D
IntM1D UTL_MATH::Xtrm (const IntM3D& Array)
    { 
	UTL_TRACE_BIFS_MSITE(); 
    
    IntM1D result(4, -1);
    IntM Offset(0 /* Array.GetOffset() */);
    
    UTL_MT_Stack stack;
    stack.Push (Array);	
    stack.Push (result);
	stack.Push (Offset);
    UTL_MT_Execute (xtrm_iss, stack);
    
    return result;
	}
#endif

//----------------------------------------------------------------------
//--------   Unsigned   ------------------------------------------------
//----------------------------------------------------------------------

UnsignedS1D UTL_MATH::Xtrm (const UnsignedS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();     
    UnsignedS1D result(4, 0);
    unsigned offset = 0 /* Array.GetOffset() */;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        unsigned *result_from, *result_to;
		if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))			
			extremum(array_from, array_to, offset, result_from);
        }
    
    return result;
    }

UnsignedS1D UTL_MATH::Xtrm (const UnsignedS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    UnsignedS1D result(4, 0);
    unsigned offset = 0 /* Array.GetOffset() */;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        unsigned *result_from, *result_to;
		if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))			
			extremum(array_from, array_to, offset, result_from);
            
        }
    return result;
    }

#ifdef ENABLE_3D
UnsignedS1D UTL_MATH::Xtrm (const UnsignedS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    UnsignedS1D result(4, 0);
    unsigned offset = 0 /* Array.GetOffset() */;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        unsigned *result_from, *result_to;
		if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))			
			extremum(array_from, array_to, offset, result_from);
        }
    return result;
    }
#endif

//
// Single site xtrm routine
//
void xtrm_uss (UTL_MT_StackS& stack)
    // This function computes xtrm for a single site array.
    {
    // Pop pointers to the arguments from the stack:
    const unsigned *array_from, *array_to;
    unsigned       *result_from, *result_to;
    
    if (stack.PopConstUnsigned (array_from, array_to) &&
		stack.PopUnsigned (result_from, result_to) )
        {        
		int offset = stack.PopIntS();
		extremum(array_from, array_to, offset, result_from);
        }
    }


UnsignedM1D UTL_MATH::Xtrm (const UnsignedM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM1D result(4, 0);
    IntM Offset(0 /* Array.GetOffset() */);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
	stack.Push (Offset);
    UTL_MT_Execute (xtrm_uss, stack);

    return result;
    }

UnsignedM1D UTL_MATH::Xtrm (const UnsignedM2D& Array)
    {
		UTL_TRACE_BIFS_MSITE(); 

		UnsignedM1D result(4, 0);
		IntM Offset(0 /* Array.GetOffset() */);

		// Create argument stack and push array of arrays and result array
		UTL_MT_Stack stack;
		stack.Push (Array);
		stack.Push (result);
		stack.Push (Offset);
		UTL_MT_Execute (xtrm_uss, stack);

		return result;
    }

#ifdef ENABLE_3D
UnsignedM1D UTL_MATH::Xtrm (const UnsignedM3D& Array)
    {    
	UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM1D result(4, 0);
    IntM Offset(0 /* Array.GetOffset() */);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
	stack.Push (Offset);
    UTL_MT_Execute (xtrm_uss, stack);

    return result;
	}
#endif

//------------------------------------------------------------------------------
//--------   Float      --------------------------------------------------------
//------------------------------------------------------------------------------

FloatS1D UTL_MATH::Xtrm (const FloatS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    FloatS1D result(4, 0.0);
    int offset = 0 /* Array.GetOffset() */;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        double *result_from, *result_to;
		if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))			
			extremum(array_from, array_to, offset, result_from);
        }
    
    return result;
    }

FloatS1D UTL_MATH::Xtrm (const FloatS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    FloatS1D result(4, 0.0);
    int offset = 0 /* Array.GetOffset() */;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        double *result_from, *result_to;
		if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))			
			extremum(array_from, array_to, offset, result_from);
        }

	return result;
    }

#ifdef ENABLE_3D
FloatS1D UTL_MATH::Xtrm (const FloatS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    FloatS1D result(4, 0.0);
    int offset = 0 /* Array.GetOffset() */;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        double *result_from, *result_to;
		if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))			
			extremum(array_from, array_to, offset, result_from);
        }

    return result;
    }
#endif

//
// Single site xtrm routine
//
void xtrm_fss (UTL_MT_StackS& stack)
    // This function computes xtrm for a single site array.
    {
    // Pop pointers to the arguments from the stack:
    const double *array_from, *array_to;
    double       *result_from, *result_to;
    
    if (stack.PopConstFloat (array_from, array_to) &&
		stack.PopFloat (result_from, result_to) )
        {
		int offset = stack.PopIntS();
		extremum(array_from, array_to, offset, result_from);		
        }
    }


FloatM1D UTL_MATH::Xtrm (const FloatM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM1D result(4, -1.0);
    IntM Offset(0 /* Array.GetOffset() */);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
	stack.Push (Offset);
    UTL_MT_Execute (xtrm_fss, stack);

    return result;
    }

FloatM1D UTL_MATH::Xtrm (const FloatM2D& Array)
    {
	UTL_TRACE_BIFS_MSITE(); 

	FloatM1D result(4, -1.0);
	IntM Offset(0 /* Array.GetOffset() */);

	// Create argument stack and push array of arrays and result array
	UTL_MT_Stack stack;
	stack.Push (Array);
	stack.Push (result);
	stack.Push (Offset);
	UTL_MT_Execute (xtrm_fss, stack);

	return result;
    }

#ifdef ENABLE_3D
FloatM1D UTL_MATH::Xtrm (const FloatM3D& Array)
    {	UTL_TRACE_BIFS_MSITE(); 

	FloatM1D result(4, -1.0);
	IntM Offset(0 /* Array.GetOffset() */);

	// Create argument stack and push array of arrays and result array
	UTL_MT_Stack stack;
	stack.Push (Array);
	stack.Push (result);
	stack.Push (Offset);
	UTL_MT_Execute (xtrm_fss, stack);

	return result;
	}
#endif



//######################################################################
//###########    Average   #############################################
//######################################################################
// Calculates average of the values in the array.
// Parameters:
// array_from  - pointer to begining of array 
// array_to  - pointer to end of array

template <class T>
T average(const T *array_from, const T *array_to)
{
	T result = 0;

	double sum = 0.0;
	int elements = 0;
	// Go through the array values and compute the sum
	for ( elements = 0; array_from != array_to; elements++)
		sum += (double)(*array_from++);

	if(elements != 0 )
		result = (T)(sum/elements);

	return result;
}
 
//----------------------------------------------------------------------
//--------   Integer    ------------------------------------------------
//----------------------------------------------------------------------

IntS UTL_MATH::Average (const IntS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    IntS result = 0;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = average(array_from, array_to);
        }
    return result;
    }

IntS UTL_MATH::Average (const IntS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    IntS result = 0;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = average(array_from, array_to);
        }
    return result;
    }


#ifdef ENABLE_3D
IntS UTL_MATH::Average (const IntS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    IntS result = 0;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        result = average(array_from, array_to);
        }
    return result;
     }
#endif

//
// Single site average routine
//
void average_iss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const int *array_from, *array_to;
    int       *result_from, *result_to;

    if (stack.PopConstInt (array_from, array_to) &&
		stack.PopInt (result_from, result_to) )
        {
		*result_from = average(array_from, array_to);
        }
    }


IntM UTL_MATH::Average (const IntM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (average_iss, stack);
    
    return result;
    }


IntM UTL_MATH::Average (const IntM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (average_iss, stack);
    
    return result;
    }

#ifdef ENABLE_3D
IntM UTL_MATH::Average (const IntM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (average_iss, stack);
    
    return result;
    }
#endif

//----------------------------------------------------------------------
//--------   Unsigned   ------------------------------------------------
//----------------------------------------------------------------------

UnsignedS UTL_MATH::Average (const UnsignedS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    UnsignedS result = 0;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		result = average(array_from, array_to);
        }
    return result;
    }


UnsignedS UTL_MATH::Average (const UnsignedS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    UnsignedS result = 0;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		result = average(array_from, array_to);
        }
    return result;
    }


#ifdef ENABLE_3D
UnsignedS UTL_MATH::Average (const UnsignedS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    UnsignedS result = 0;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		result = average(array_from, array_to);
        }
    return result;
    }
#endif


//
// Single site average routine
//
void average_uss (UTL_MT_StackS& stack)
    // This function computes average for a single site array.
    {
    // Pop pointers to the arguments from the stack:
    const unsigned *array_from, *array_to;
    unsigned       *result_from, *result_to;

    if (stack.PopConstUnsigned (array_from, array_to) &&
		stack.PopUnsigned (result_from, result_to))
        {
			*result_from = average(array_from, array_to);
        }
        
    }


UnsignedM UTL_MATH::Average (const UnsignedM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (average_uss, stack);
    
    return result;
    }

UnsignedM UTL_MATH::Average (const UnsignedM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (average_uss, stack);
    
    return result;
    }

#ifdef ENABLE_3D
UnsignedM UTL_MATH::Average (const UnsignedM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (average_uss, stack);
    
    return result;
    }
#endif

//------------------------------------------------------------------------------
//--------   Float      --------------------------------------------------------
//------------------------------------------------------------------------------

FloatS UTL_MATH::Average (const FloatS1D& Array)  // 1 Dimension array
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    FloatS result = -1.0;
         
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		result = average(array_from, array_to);
		}
    return result;
    }


FloatS UTL_MATH::Average (const FloatS2D& Array)  // 2 Dimension array
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    FloatS result = -1.0;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		result = average(array_from, array_to);
		}
    return result;
    }


#ifdef ENABLE_3D
FloatS UTL_MATH::Average (const FloatS3D& Array)  // 3 Dimension array
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

    FloatS result = 0.0;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		result = average(array_from, array_to);
		}
    return result;
    }
#endif

// ==================== Multisite

//
// Single site average routine
//
void average_fss (UTL_MT_StackS& stack)
    // This function computes average for a single site array.
    {
    // Pop pointers to the arguments from the stack:
    const double *array_from, *array_to;
    double       *result_from, *result_to;

    if (stack.PopConstFloat (array_from, array_to) && stack.PopFloat (result_from, result_to))
        {
            *result_from = average(array_from, array_to);
        }
    }

FloatM UTL_MATH::Average (const FloatM1D& Array)  // 1 Dimension multisite array
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(0.0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (average_fss, stack);
    
    return result;
    }


FloatM UTL_MATH::Average (const FloatM2D& Array)  // 2 Dimension multisite array
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(0.0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (average_fss, stack);
    
    return result;
    }


#ifdef ENABLE_3D
FloatM UTL_MATH::Average (const FloatM3D& Array)  // 3 Dimension multisite array
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(0.0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (average_fss, stack);
    
    return result;
    }
#endif
    
//######################################################################
//###########    Average Every N #######################################
//######################################################################

// Calculates average of every N values in the array.
// Parameters:
// array_from  - pointer to begining of array 
// array_to  - pointer to end of array
// N - scalar which describes the number of samples to take
// result - pointer to the  begining of the result array

template <class T>
void average(const T *array_from, const T *array_to, unsigned int N, T *result)
{
	double dresult = 0.0;
    unsigned int index = 0;
         
	const T *array_init, *array_ptr;
	
	array_init = array_from;
	for (; array_from < array_to; )
		{
		array_ptr = array_from;
		// Go through the array values and average 'N' values
		for (index = 0, dresult = 0.0; index < N;  index ++, array_from++)
			{
			if (array_ptr >= array_to)
				array_ptr = array_init;
			
			dresult += (double)*array_ptr++;
			}
		
		*result++ = (T)(dresult/(double)index);
		}
}

//
// Shows an error message in case of illegal count size
//
static bool msgAverage(const UnsignedS Count, const StringS& fName, SITE site)
{	
	bool ret = true;

	if (Count == 0)
	{
		UTL_ErrorValueList values;
		values.push_back( UTL_ErrorValueInfo("Count", Count));
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, fName + " function - "
												   "Illegal Count size", 
						UTL_VOID, site, values, __FILE__, __LINE__);
		ret = false;
	}

	return ret;
}

 
//----------------------------------------------------------------------
//--------   Integer    ------------------------------------------------
//----------------------------------------------------------------------

IntS1D UTL_MATH::Average (const IntS1D& Array, const UnsignedS Count)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	if (!msgAverage(Count, "UTL_MATH::Average", NO_SITES))
	{
        return IntS1D(0);
	}    
    	
	int asize = (Array.GetSize() + Count - 1)/Count;
	IntS1D result (asize, -1);	 

	// Obtain pointers to the raw data:
	const int *array_from, *array_to;
	int *result_from, *result_to;

	if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
		{
			average(array_from, array_to, Count, result_from);		
		}
	return result;	
    }

//
// Single site average every N elements routine
//
void average_n_iss (UTL_MT_StackS& stack)
    // This function computes average for a single site array.
    {
    const int *array_from, *array_to;
    int       *result_from, *result_to;
    UnsignedS  Count;

    // Pop pointers to the arguments from the stack:
	Count = stack.PopUnsignedS();

    if (stack.PopConstInt (array_from, array_to) &&
		stack.PopInt (result_from, result_to) )
        {		
			average(array_from, array_to, Count, result_from);		
        }
    }

IntM1D UTL_MATH::Average (const IntM1D& Array, const UnsignedS Count)
    {
    UTL_TRACE_BIFS_MSITE(); 

	if (!msgAverage(Count, "UTL_MATH::Average", NO_SITES))
	{
		return IntM1D(0);
	}
	
	UnsignedM MCount(Count);
	int asize = (Array.GetSize() + Count - 1)/Count;
	IntM1D result (asize, -1);

	// Create argument stack and push array of arrays and result array
	UTL_MT_Stack stack;
	stack.Push (MCount);
	stack.Push (Array);	
	stack.Push (result);
	UTL_MT_Execute (average_n_iss, stack);
	return result;
	
}

//----------------------------------------------------------------------
//--------   Unsigned   ------------------------------------------------
//----------------------------------------------------------------------

UnsignedS1D UTL_MATH::Average (const UnsignedS1D& Array, const UnsignedS Count)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	if (!msgAverage(Count, "UTL_MATH::Average", NO_SITES))
	{
        return UnsignedS1D(0);
	}

	int asize = (Array.GetSize() + Count - 1)/Count;	
	UnsignedS1D result (asize, 0);

	// Obtain pointers to the raw data:
	const unsigned *array_from, *array_to;
	unsigned int *result_from, *result_to;

	if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
		{
			average(array_from, array_to, Count, result_from);		
		}
	return result;		
	}

//
// Single site average every N elements routine
//
void average_n_uss (UTL_MT_StackS& stack)
    // This function computes average for a single site array.
    {
    const unsigned *array_from, *array_to;
    unsigned       *result_from, *result_to;    
    UnsignedS  Count;

    // Pop pointers to the arguments from the stack:
	Count = stack.PopUnsignedS();

    if (stack.PopConstUnsigned (array_from, array_to) &&
		stack.PopUnsigned (result_from, result_to) )
        {		
			average(array_from, array_to, Count, result_from);		
        }
    }

UnsignedM1D UTL_MATH::Average (const UnsignedM1D& Array, const UnsignedS Count)
    {
    UTL_TRACE_BIFS_MSITE(); 
	if (!msgAverage(Count, "UTL_MATH::Average",NO_SITES))
	{
		return UnsignedM1D(0);
	}
	
	UnsignedM MCount(Count);
	int asize = (Array.GetSize() + Count - 1)/Count;
	UnsignedM1D result (asize, 0);

	// Create argument stack and push array of arrays and result array
	UTL_MT_Stack stack;
	stack.Push (MCount);
	stack.Push (Array);	
	stack.Push (result);
	UTL_MT_Execute (average_n_uss, stack);
	return result;
    }

//------------------------------------------------------------------------------
//--------   Float      --------------------------------------------------------
//------------------------------------------------------------------------------

FloatS1D UTL_MATH::Average (const FloatS1D& Array, const UnsignedS Count)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

	if (!msgAverage(Count, "UTL_MATH::Average", NO_SITES))
	{
        return FloatS1D(0);
	}

	int asize = (Array.GetSize() + Count - 1)/Count;	
	FloatS1D result (asize, -1.0);

	// Obtain pointers to the raw data:
	const double *array_from, *array_to;
	double *result_from, *result_to;

	if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
		{
			average(array_from, array_to, Count, result_from);		
		}
	return result;		    
    }

//
// Single site average every N elements routine
//
void average_n_fss (UTL_MT_StackS& stack)
    {
    const double *array_from, *array_to;
    double       *result_from, *result_to;
    UnsignedS  Count;
    
    // Pop pointers to the arguments from the stack:
	Count = stack.PopUnsignedS();

    if (stack.PopConstFloat (array_from, array_to) &&
		stack.PopFloat (result_from, result_to) )
        {		
			average(array_from, array_to, Count, result_from);		
        }    
    }

FloatM1D UTL_MATH::Average (const FloatM1D& Array, const UnsignedS Count)
    {
    UTL_TRACE_BIFS_MSITE();    

	if (!msgAverage(Count, "UTL_MATH::Average", NO_SITES))
	{
		return FloatM1D(0);
	}
	
	UnsignedM MCount(Count);
	int asize = (Array.GetSize() + Count - 1)/Count;
	FloatM1D result (asize, -1.0);

	// Create argument stack and push array of arrays and result array
	UTL_MT_Stack stack;
	stack.Push (MCount);
	stack.Push (Array);	
	stack.Push (result);
	UTL_MT_Execute (average_n_fss, stack);
	return result;

    }




//######################################################################
//###########    RunningAverage   ######################################
//######################################################################
// Calculates average of {[0,N-1], [1, N], ..., [ArSize-1, 1, N-2]} values in the array.
// Parameters:
// array_from  - pointer to begining of array 
// array_to  - pointer to end of array
// N - scalar which describes the number of samples to take
// result - pointer to the  begining of the result array

template <class T>
void running_average(const T *array_from, const T *array_to,  unsigned int N, T *result)
{
    const T *array_init, *array_ptr;
    double dresult = 0.0;
    unsigned int index = 0;

	array_init = array_from;
	for (; array_from != array_to; array_from++)
		{
		array_ptr = array_from;
		// Go through the array values and average 'N' values
		for (index = 0, dresult = 0.0; index < N;  index ++)
			{
			if (array_ptr >= array_to)
				array_ptr = array_init;
			
			dresult += (double)*array_ptr++;
			}
		
		*result++ = (T)(dresult/(double)index);
		}	
}

//----------------------------------------------------------------------
//--------   Integer    ------------------------------------------------
//----------------------------------------------------------------------

IntS1D UTL_MATH::RunningAverage (const IntS1D& Array, const UnsignedS Count)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    IntS1D result (Array.GetSize(), -1);

	if (!msgAverage(Count, "UTL_MATH::RunningAverage", NO_SITES))
	{
		return result;
	}

	// Obtain pointers to the raw data:
	const int *array_from, *array_to;
	int *result_from, *result_to;

	if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
		{
			running_average(array_from, array_to, Count, result_from);		
		}
	return result;	
    }

//
// Single site running average routine
//
void running_average_iss (UTL_MT_StackS& stack)
    {
    const int *array_from, *array_to;
    int       *result_from, *result_to;
    UnsignedS  Count;

    // Pop pointers to the arguments from the stack:
	Count = stack.PopUnsignedS();

    if (stack.PopConstInt (array_from, array_to) &&
		stack.PopInt (result_from, result_to) )
        {		
			running_average(array_from, array_to, Count, result_from);		
        }
    }


IntM1D UTL_MATH::RunningAverage (const IntM1D& Array, const UnsignedS Count)
    {
    UTL_TRACE_BIFS_MSITE(); 
    IntM1D result (Array.GetSize(), -1);

	if (!msgAverage(Count, "UTL_MATH::RunningAverage", NO_SITES))
	{
		return result;
	}
	
	UnsignedM MCount(Count);

	// Create argument stack and push array of arrays and result array
	UTL_MT_Stack stack;
	stack.Push (MCount);
	stack.Push (Array);	
	stack.Push (result);
	UTL_MT_Execute (running_average_iss, stack);
	return result;
    }

//----------------------------------------------------------------------
//--------   Unsigned   ------------------------------------------------
//----------------------------------------------------------------------

UnsignedS1D UTL_MATH::RunningAverage (const UnsignedS1D& Array, const UnsignedS Count)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    UnsignedS1D result (Array.GetSize(), 0);

	if (!msgAverage(Count, "UTL_MATH::RunningAverage", NO_SITES))
	{
        return UnsignedS1D(0);
	}	

	// Obtain pointers to the raw data:
	const unsigned *array_from, *array_to;
	unsigned int *result_from, *result_to;

	if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
		{
			running_average(array_from, array_to, Count, result_from);		
		}
	return result;		
    }


//
// Single site running average routine
//
void running_average_uss (UTL_MT_StackS& stack)
    {    
    const unsigned *array_from, *array_to;
    unsigned       *result_from, *result_to;    
    UnsignedS  Count;

    // Pop pointers to the arguments from the stack:
	Count = stack.PopUnsignedS();

    if (stack.PopConstUnsigned (array_from, array_to) &&
		stack.PopUnsigned (result_from, result_to) )
        {		
			running_average(array_from, array_to, Count, result_from);		
        }
    }


UnsignedM1D UTL_MATH::RunningAverage (const UnsignedM1D& Array, const UnsignedS Count)
    {
    UTL_TRACE_BIFS_MSITE(); 
    UnsignedM1D result (Array.GetSize(), 0);

	if (!msgAverage(Count, "UTL_MATH::RunningAverage",NO_SITES))
	{
		return UnsignedM1D(0);
	}
	
	UnsignedM MCount(Count);	

	// Create argument stack and push array of arrays and result array
	UTL_MT_Stack stack;
	stack.Push (MCount);
	stack.Push (Array);	
	stack.Push (result);
	UTL_MT_Execute (running_average_uss, stack);
	return result;
    }

//----------------------------------------------------------------------
//--------   Float      ------------------------------------------------
//----------------------------------------------------------------------

FloatS1D UTL_MATH::RunningAverage (const FloatS1D& Array, const UnsignedS Count)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    FloatS1D result (Array.GetSize(), -1.0);

	if (!msgAverage(Count, "UTL_MATH::RunningAverage", NO_SITES))
	{
        return result;
	}	

	// Obtain pointers to the raw data:
	const double *array_from, *array_to;
	double *result_from, *result_to;

	if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
		{
			running_average(array_from, array_to, Count, result_from);		
		}
	return result;		    

    }

//
// Single site running average routine
//
void running_average_fss (UTL_MT_StackS& stack)
    {    
    const double *array_from, *array_to;
    double       *result_from, *result_to;
    UnsignedS  Count;
    
    // Pop pointers to the arguments from the stack:
	Count = stack.PopUnsignedS();

    if (stack.PopConstFloat (array_from, array_to) &&
		stack.PopFloat (result_from, result_to) )
        {		
			running_average(array_from, array_to, Count, result_from);		
        }    
    }


FloatM1D UTL_MATH::RunningAverage (const FloatM1D& Array, const UnsignedS Count)
    {
    UTL_TRACE_BIFS_MSITE(); 
    FloatM1D result (Array.GetSize(), -1.0);

	if (!msgAverage(Count, "UTL_MATH::Average", NO_SITES))
	{
		return result;
	}
	
	UnsignedM MCount(Count);

	// Create argument stack and push array of arrays and result array
	UTL_MT_Stack stack;
	stack.Push (MCount);
	stack.Push (Array);	
	stack.Push (result);
	UTL_MT_Execute (running_average_fss, stack);
	return result;
    }



//######################################################################
//###########    Sum       #############################################
//######################################################################

// Calculates sum of values in the array.
// Parameters:
// d_result - reference to the result 
// array_from  - pointer to begining of array 
// array_to  - pointer to end of array


template <class T>
void sum(double& d_result, const T *array_from, const T *array_to)
{
	for (d_result = 0; array_from != array_to;)
		{
		d_result += (double)(*array_from++);
		}	
}

//
// Shows an error message in case of Sum out of range
//
static void msgSum( double d_result, const StringS& fName, SITE site)
{	
	UTL_ErrorValueList values;
	values.push_back( UTL_ErrorValueInfo("Sum", FloatS(d_result)));
	values.push_back (UTL_ErrorValueInfo("Min constraint", FloatS(INT_MIN)));
	values.push_back (UTL_ErrorValueInfo("Max constraint", FloatS(INT_MAX)));
	UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, fName + " function - "
					"Sum out of range", UTL_VOID,
					site, values, __FILE__, __LINE__);
}


//----------------------------------------------------------------------
//--------   Integer    ------------------------------------------------
//----------------------------------------------------------------------

IntS UTL_MATH::Sum (const IntS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();     
    
    double d_result = 0;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		sum(d_result, array_from, array_to);
        d_result += (d_result >= 0.0 ? 0.5 : -0.5);  /* round off */

		if ((d_result  > INT_MAX) || (d_result < INT_MIN))		
			{
			msgSum(d_result, "UTL_MATH::Sum", NO_SITES);
			return (d_result > 0.0 ? INT_MAX : INT_MIN);
			}        
		}    

    return (int)d_result;
    }

IntS UTL_MATH::Sum (const IntS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    double d_result = 0;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        sum(d_result, array_from, array_to);
		d_result += (d_result >= 0.0 ? 0.5 : -0.5);  /* round off */

		if ((d_result  > INT_MAX) || (d_result < INT_MIN))		
			{
				msgSum(d_result, "UTL_MATH::Sum", NO_SITES);
				return (d_result > 0.0 ? INT_MAX : INT_MIN);
			}        
        }    

    return (int)d_result;
    }

#ifdef ENABLE_3D
IntS UTL_MATH::Sum (const IntS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
		double d_result = 0;

		// Obtain pointers to the raw data:
		const int *array_from, *array_to;
		if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
			{
			sum(d_result, array_from, array_to);
			d_result += (d_result >= 0.0 ? 0.5 : -0.5);  /* round off */

			if ((d_result  > INT_MAX) || (d_result < INT_MIN))		
				{
					msgSum(d_result, "UTL_MATH::Sum", NO_SITES);
					return (d_result > 0.0 ? INT_MAX : INT_MIN);
				}        
			}    

		return (int)d_result;
    }
#endif

//
// Single site sum routine
//
void sum_iss (UTL_MT_StackS& stack)
    {
    // Pop pointers to the arguments from the stack:
    const int *array_from, *array_to;
    int       *result_from, *result_to;
    double result = 0;

    if (stack.PopConstInt (array_from, array_to) &&
		stack.PopInt (result_from, result_to) )
        {       
            sum(result, array_from, array_to);
			result += (result >= 0.0 ? 0.5 : -0.5);  /* round off */
            
			if ((result  > INT_MAX) || (result < INT_MIN))		
			{
				msgSum(result, "UTL_MATH::Sum", NO_SITES);				
                *result_from = (result > 0.0 ? INT_MAX : INT_MIN);
            }
            else
                *result_from = (int)result;
            
        }    
    }

IntM UTL_MATH::Sum (const IntM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sum_iss, stack);
    return result;
    }

IntM UTL_MATH::Sum (const IntM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sum_iss, stack);
    return result;
    }

#ifdef ENABLE_3D
IntM UTL_MATH::Sum (const IntM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sum_iss, stack);
    return result;
    }
#endif

//----------------------------------------------------------------------
//--------   Unsigned   ------------------------------------------------
//----------------------------------------------------------------------

UnsignedS UTL_MATH::Sum (const UnsignedS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
        
    double result = 0;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        sum(result, array_from, array_to);
		result += 0.5;  /* round off */

        if (result  > UINT_MAX)
			{
				msgSum(result, "UTL_MATH::Sum", NO_SITES);
				return (UINT_MAX);
			}        
        }    
    return (unsigned)result;
    }

UnsignedS UTL_MATH::Sum (const UnsignedS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    double result = 0;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        sum(result, array_from, array_to);
		result += 0.5;  /* round off */

        if (result  > UINT_MAX)
			{
				msgSum(result, "UTL_MATH::Sum", NO_SITES);
				return (UINT_MAX);
			}        
        }    
    return (unsigned)result;
    }

#ifdef ENABLE_3D
UnsignedS UTL_MATH::Sum (const UnsignedS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    unsigned result = 0;
        
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        sum(result, array_from, array_to);
		result += 0.5;  /* round off */

        if (result  > UINT_MAX)
			{
				msgSum(result, "UTL_MATH::Sum", NO_SITES);
				return (UINT_MAX);
			}        
        }    
    return result;
    }
#endif

//
// Single site sum routine
//
void sum_uss (UTL_MT_StackS& stack)
    // This function computes sum for a single site array.
    {
    // Pop pointers to the arguments from the stack:
    const unsigned *array_from, *array_to;
    unsigned       *result_from, *result_to;
    double result = 0;

    if (stack.PopConstUnsigned (array_from, array_to) &&
		stack.PopUnsigned (result_from, result_to) )
        {       
            sum(result, array_from, array_to);
			result += 0.5;  /* round off */
            
			if (result  > UINT_MAX)
			{
				msgSum(result, "UTL_MATH::Sum", NO_SITES);				
				*result_from = UINT_MAX;
                }
            else
                *result_from = (unsigned)result;            
        }    
    }

UnsignedM UTL_MATH::Sum (const UnsignedM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sum_uss, stack);
    return result;
    }

UnsignedM UTL_MATH::Sum (const UnsignedM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sum_uss, stack);
    return result;
    }

#ifdef ENABLE_3D
UnsignedM UTL_MATH::Sum (const UnsignedM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sum_uss, stack);
    return result;
    }
#endif

//----------------------------------------------------------------------
//--------   Float      ------------------------------------------------
//----------------------------------------------------------------------

FloatS UTL_MATH::Sum (const FloatS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    double d_result = 0.0;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        sum(d_result, array_from, array_to);		             
        }    
    return d_result;
        
    }

FloatS UTL_MATH::Sum (const FloatS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    double d_result = 0.0;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        sum(d_result, array_from, array_to);		             
        }    
    return d_result;
    }

#ifdef ENABLE_3D
FloatS UTL_MATH::Sum (const FloatS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    double d_result = 0.0;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        sum(d_result, array_from, array_to);		             
        }    
    return d_result;
    }
#endif

//
// Single site sum routine
//
void sum_fss (UTL_MT_StackS& stack)
    // This function computes sum for a single site array.
    {
    // Pop pointers to the arguments from the stack:
    const double *array_from, *array_to;
    double       *result_from, *result_to;
    double   rslt_val = 0;
  
    if (stack.PopConstFloat (array_from, array_to) &&        
        stack.PopFloat (result_from, result_to))
        {
            // Go through the array values and find the sum
            sum(rslt_val, array_from, array_to);

            *result_from = rslt_val;
        }        
    }


FloatM UTL_MATH::Sum (const FloatM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sum_fss, stack);
    return result;
    }

FloatM UTL_MATH::Sum (const FloatM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sum_fss, stack);
    return result;
    }

#ifdef ENABLE_3D
FloatM UTL_MATH::Sum (const FloatM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sum_fss, stack);
    return result;
    }
#endif




//######################################################################
//###########    SumOfSquares   ########################################
//######################################################################

// Calculates sum of squares of values in the array.
// Parameters:
// d_result - reference to the result 
// array_from  - pointer to begining of array 
// array_to  - pointer to end of array


template <class T>
void sum_of_squares(double& result, const T *array_from, const T *array_to)
{
	double  val;
	for (result = 0; array_from != array_to;)
    {
		val = *array_from++;
		result += (val * val);
	}	
}

//----------------------------------------------------------------------
//--------   Integer    ------------------------------------------------
//----------------------------------------------------------------------

IntS UTL_MATH::SumOfSquares (const IntS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    double result = 0;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
         sum_of_squares(result, array_from, array_to);
		 result += (result >= 0.0 ? 0.5 : -0.5);  /* round off */

        if ((result  > INT_MAX) || (result < INT_MIN))
            {
            msgSum(result, "UTL_MATH::Sum", NO_SITES);
			return (result > 0.0 ? INT_MAX : INT_MIN);            
            }
        }
    return (int)result;
    }

IntS UTL_MATH::SumOfSquares (const IntS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    double result = 0;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
         sum_of_squares(result, array_from, array_to);
		 result += (result >= 0.0 ? 0.5 : -0.5);  /* round off */

        if ((result  > INT_MAX) || (result < INT_MIN))
            {
            msgSum(result, "UTL_MATH::Sum", NO_SITES);
			return (result > 0.0 ? INT_MAX : INT_MIN);            
            }
        }
    return (int)result;
	 }

#ifdef ENABLE_3D
IntS UTL_MATH::SumOfSquares (const IntS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    double result = 0;
        
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
         sum_of_squares(result, array_from, array_to);
		 result += (result >= 0.0 ? 0.5 : -0.5);  /* round off */

        if ((result  > INT_MAX) || (result < INT_MIN))
            {
            msgSum(result, "UTL_MATH::Sum", NO_SITES);
			return (result > 0.0 ? INT_MAX : INT_MIN);            
            }
        }
    return (int)result;
	}
#endif

//
// Single site sumofsquares routine
//
void sumofsquares_iss (UTL_MT_StackS& stack)
    // This function computes sumofsquares for a single site array.
    {
    // Pop pointers to the arguments from the stack:
    const int *array_from, *array_to;
    int       *result_from, *result_to;
    double   result = 0;

    if (stack.PopConstInt (array_from, array_to) &&
		stack.PopInt (result_from, result_to) )
        {       
            sum_of_squares(result, array_from, array_to);
			result += (result >= 0.0 ? 0.5 : -0.5);  /* round off */
            
			if ((result  > INT_MAX) || (result < INT_MIN))		
			{
				msgSum(result, "UTL_MATH::Sum", NO_SITES);				
                *result_from = (result > 0.0 ? INT_MAX : INT_MIN);
            }
            else
                *result_from = (int)result;
            
        }
    
    }


IntM UTL_MATH::SumOfSquares (const IntM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sumofsquares_iss, stack);
    return result;
    }

IntM UTL_MATH::SumOfSquares (const IntM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sumofsquares_iss, stack);
    return result;
    }

#ifdef ENABLE_3D
IntM UTL_MATH::SumOfSquares (const IntM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sumofsquares_iss, stack);
    return result;
    }
#endif

//----------------------------------------------------------------------
//--------   Unsigned   ------------------------------------------------
//----------------------------------------------------------------------

UnsignedS UTL_MATH::SumOfSquares (const UnsignedS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    double result = 0;

	// Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        sum_of_squares(result, array_from, array_to);
		result += 0.5;  /* round off */

        if (result  > UINT_MAX)
			{
				msgSum(result, "UTL_MATH::Sum", NO_SITES);
				return (UINT_MAX);
			}        
        }    
    return (unsigned)result;        

    }

UnsignedS UTL_MATH::SumOfSquares (const UnsignedS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    double result = 0;

	// Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        sum_of_squares(result, array_from, array_to);
		result += 0.5;  /* round off */

        if (result  > UINT_MAX)
			{
				msgSum(result, "UTL_MATH::Sum", NO_SITES);
				return (UINT_MAX);
			}        
        }    
    return (unsigned)result;        
    }

#ifdef ENABLE_3D
UnsignedS UTL_MATH::SumOfSquares (const UnsignedS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    unsigned result = 0;

	// Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        sum_of_squares(result, array_from, array_to);
		result += 0.5;  /* round off */

        if (result  > UINT_MAX)
			{
				msgSum(result, "UTL_MATH::Sum", NO_SITES);
				return (UINT_MAX);
			}        
        }    
    return (unsigned)result;        
    }
#endif

//
// Single site sumofsquares routine
//
void sumofsquares_uss (UTL_MT_StackS& stack)
    // This function computes sumofsquares for a single site array.
    {
    // Pop pointers to the arguments from the stack:
    const unsigned *array_from, *array_to;
    unsigned       *result_from, *result_to;
    double   result = 0;

	if (stack.PopConstUnsigned (array_from, array_to) &&
		stack.PopUnsigned (result_from, result_to) )
		{       
			sum_of_squares(result, array_from, array_to);
			result += 0.5;  /* round off */

			if (result  > UINT_MAX)
			{
				msgSum(result, "UTL_MATH::Sum", NO_SITES);				
				*result_from = UINT_MAX;
				}
			else
				*result_from = (unsigned)result;
		}     
    }

UnsignedM UTL_MATH::SumOfSquares (const UnsignedM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sumofsquares_uss, stack);
    return result;
    }

UnsignedM UTL_MATH::SumOfSquares (const UnsignedM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sumofsquares_uss, stack);
    return result;
    }

#ifdef ENABLE_3D
UnsignedM UTL_MATH::SumOfSquares (const UnsignedM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sumofsquares_uss, stack);
    return result;
    }
#endif

//----------------------------------------------------------------------
//--------   Float      ------------------------------------------------
//----------------------------------------------------------------------

FloatS UTL_MATH::SumOfSquares (const FloatS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
	double d_result = 0.0;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        sum_of_squares(d_result, array_from, array_to);		             
        }    
    return d_result;

    }

FloatS UTL_MATH::SumOfSquares (const FloatS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
	double d_result = 0.0;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        sum_of_squares(d_result, array_from, array_to);		             
        }    
    return d_result;
    }

#ifdef ENABLE_3D
FloatS UTL_MATH::SumOfSquares (const FloatS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
	double d_result = 0.0;
        
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
        sum_of_squares(d_result, array_from, array_to);		             
        }    
    return d_result;

    }
#endif

//
// Single site sumofsquares routine
//
void sumofsquares_fss (UTL_MT_StackS& stack)
    // This function computes sumofsquares for a single site array.
    {
    // Pop pointers to the arguments from the stack:
    const double *array_from, *array_to;
    double       *result_from, *result_to;
    double   rslt_val = 0.0;

    if (stack.PopConstFloat (array_from, array_to) &&        
        stack.PopFloat (result_from, result_to) )
            {
			sum_of_squares(rslt_val, array_from, array_to);			
			
            *result_from = rslt_val;            
            }        
    }


FloatM UTL_MATH::SumOfSquares (const FloatM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1.0);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sumofsquares_fss, stack);
    return result;
    }

FloatM UTL_MATH::SumOfSquares (const FloatM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1.0);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sumofsquares_fss, stack);
    return result;
    }

#ifdef ENABLE_3D
FloatM UTL_MATH::SumOfSquares (const FloatM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1.0);
    
    // Create argument stack and push array of arrays and result array
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (sumofsquares_fss, stack);
    return result;
    }
#endif




//######################################################################
//###########    RMS       #############################################
//######################################################################

// Calculates the root mean ssquare of the elements of array.
// Parameters:
// d_result - reference to the result 
// array_from  - pointer to begining of array 
// array_to  - pointer to end of array


template <class T>
T rms( const T *array_from, const T *array_to, double round)
{
	int array_size = array_to - array_from;

	T result = 0;
	T val = 0, rslt_val = 0;

	// Go through the array values and compute the sum of squares
	for (; array_from != array_to; )
		{
		val = *array_from++;
		rslt_val += (val * val);
		}

	result = (T)((sqrt (rslt_val/(double)array_size) + round));
	return result;
}

//----------------------------------------------------------------------
//--------   Integer    ------------------------------------------------
//----------------------------------------------------------------------

IntS UTL_MATH::RMS (const IntS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    IntS result = 0;
           
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		 result = rms(array_from, array_to, 0.5);
        }

    return result;
    }

IntS UTL_MATH::RMS (const IntS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    IntS result = 0;
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		 result = rms(array_from, array_to, 0.5);
        }

    return result;
    }


#ifdef ENABLE_3D
IntS UTL_MATH::RMS (const IntS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    IntS result = 0;
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		 result = rms(array_from, array_to);
        }

    return result;
    }

#endif

//
// Single site RMS routine
//
void RMS_iss (UTL_MT_StackS& stack)
    // This function computes RMS for a single site array.
    {
    const int *array_from, *array_to;
    int       *result_from, *result_to;
    
    if (stack.PopConstInt (array_from, array_to) &&        
        stack.PopInt (result_from, result_to))
		{
		*result_from = rms(array_from, array_to, 0.5);
		}
        
    }

IntM UTL_MATH::RMS (const IntM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (RMS_iss, stack);
    return result;
    }

IntM UTL_MATH::RMS (const IntM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);    
    UTL_MT_Execute (RMS_iss, stack);
    return result;
    }

#ifdef ENABLE_3D
IntM UTL_MATH::RMS (const IntM3D& Array)
     {
     UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (RMS_iss, stack);
    return result;
    }
#endif

//----------------------------------------------------------------------
//--------   Unsigned   ------------------------------------------------
//----------------------------------------------------------------------

UnsignedS UTL_MATH::RMS (const UnsignedS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    UnsignedS result = 0;
           
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		 result = rms(array_from, array_to, 0.5);
        }

    return result;
    }

UnsignedS UTL_MATH::RMS (const UnsignedS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    UnsignedS result = 0;
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		 result = rms(array_from, array_to, 0.5);
        }
    return result;
    }

#ifdef ENABLE_3D
UnsignedS UTL_MATH::RMS (const UnsignedS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    UnsignedS result = 0;
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		 result = rms(array_from, array_to);
        }
    return result;
    }
#endif

//
// Single site RMS routine
//
void RMS_uss (UTL_MT_StackS& stack)
    {
    const unsigned *array_from, *array_to;
    unsigned       *result_from, *result_to;
    
    if (stack.PopConstUnsigned (array_from, array_to) &&        
        stack.PopUnsigned (result_from, result_to))
		{
		*result_from = rms(array_from, array_to, 0.5);
		}
        
    }

UnsignedM UTL_MATH::RMS (const UnsignedM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);    
    UTL_MT_Execute (RMS_uss, stack);
    return result;
    }

UnsignedM UTL_MATH::RMS (const UnsignedM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (RMS_uss, stack);
    return result;
    }

#ifdef ENABLE_3D
UnsignedM UTL_MATH::RMS (const UnsignedM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (RMS_uss, stack);
    return result;
    }
#endif

//----------------------------------------------------------------------
//--------   Float      ------------------------------------------------
//----------------------------------------------------------------------

FloatS UTL_MATH::RMS (const FloatS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    FloatS result = 0;

    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		 result = rms(array_from, array_to, 0);         
        }

    return result;        
    }

FloatS UTL_MATH::RMS (const FloatS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    FloatS result = 0;
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		 result = rms(array_from, array_to, 0);         
        }

    return result;
    }

#ifdef ENABLE_3D
FloatS UTL_MATH::RMS (const FloatS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    FloatS result = 0;
    // Obtain pointers to the raw data:
    const double *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		 result = rms(array_from, array_to);         
        }

    return result;
    }
#endif

//
// Single site RMS routine
//
void RMS_fss (UTL_MT_StackS& stack)
    {
    const double *array_from, *array_to;
    double       *result_from, *result_to;
    
    if (stack.PopConstFloat (array_from, array_to)&&        
        stack.PopFloat (result_from, result_to))
		{		
		*result_from = rms(array_from, array_to, 0);
		}
        
    }
FloatM UTL_MATH::RMS (const FloatM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (RMS_fss, stack);
    return result;
    }

FloatM UTL_MATH::RMS (const FloatM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (RMS_fss, stack);
    return result;
    }

#ifdef ENABLE_3D
FloatM UTL_MATH::RMS (const FloatM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (RMS_fss, stack);
    return result;
    }
#endif




//######################################################################
//###########    Sigma     #############################################
//######################################################################

// Computes the standard deviation of the array
// Parameters:
// d_result - reference to the result 
// array_from  - pointer to begining of array 
// array_to  - pointer to end of array


template <class T>
T sigma( const T *array_from, const T *array_to, double round)
{
	double  val, sum = 0.0, sq_diff_sum = 0.0;

	double asize = array_to - array_from;

	const T  *array_ptr;
	for (array_ptr = array_from; array_ptr != array_to; )
		sum += (double)*array_ptr++;

	double mean = sum/asize;

	for (; array_from != array_to; )
		{
		val = (double)*array_from++;
		double diff = val - mean;
		sq_diff_sum += diff * diff;
		}
	double variance = sq_diff_sum/(asize-1);
	T result = (T)(sqrt (variance) + round);
	return result;
}
 
//----------------------------------------------------------------------
//--------   Integer    ------------------------------------------------
//----------------------------------------------------------------------


IntS UTL_MATH::Sigma (const IntS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    IntS result = 0;            
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		result = sigma( array_from, array_to, 0.5);               
        }
    return result;
    }

IntS UTL_MATH::Sigma (const IntS2D& Array)
     {
     UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    IntS result = 0;
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		result = sigma( array_from, array_to, 0.5);               
        }
    return result;
    }

#ifdef ENABLE_3D
IntS UTL_MATH::Sigma (const IntS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    IntS result = 0;
    // Obtain pointers to the raw data:
    const int *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		result = sigma( array_from, array_to);
        }
    return result;
    }
#endif

//
// Single site SIGMA routine
//
void Sigma_iss (UTL_MT_StackS& stack)
    // This function computes Sigma for a single site array.
    {
    const int *array_from, *array_to;
    int       *result_from, *result_to;
    
    if (stack.PopConstInt (array_from, array_to) &&        
        stack.PopInt (result_from, result_to))
		{            
		*result_from = sigma( array_from, array_to, 0.5);
		}        
    }

IntM UTL_MATH::Sigma (const IntM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (Sigma_iss, stack);
    return result;
    }

IntM UTL_MATH::Sigma (const IntM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (Sigma_iss, stack);
    return result;
    }

#ifdef ENABLE_3D
IntM UTL_MATH::Sigma (const IntM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    IntM result(-1);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (Sigma_iss, stack);
    return result;
    }
#endif

//----------------------------------------------------------------------
//--------   Unsigned   ------------------------------------------------
//----------------------------------------------------------------------

UnsignedS UTL_MATH::Sigma (const UnsignedS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    UnsignedS result = 0;
    
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		result = sigma( array_from, array_to, 0.5);               
        }
    return result;        
    }

UnsignedS UTL_MATH::Sigma (const UnsignedS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    UnsignedS result = 0;
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		result = sigma( array_from, array_to, 0.5);            
        }
    return result;        
    }

#ifdef ENABLE_3D
UnsignedS UTL_MATH::Sigma (const UnsignedS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    UnsignedS result = 0;
    // Obtain pointers to the raw data:
    const unsigned *array_from, *array_to;
    if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
        {
		result = sigma( array_from, array_to);               
        }
    return result;        
    }
#endif

//
// Single site SIGMA routine
//
void Sigma_uss (UTL_MT_StackS& stack)
    // This function computes Sigma for a single site array.
    {
    const unsigned *array_from, *array_to;
    unsigned       *result_from, *result_to;
    
    if (stack.PopConstUnsigned (array_from, array_to) &&        
        stack.PopUnsigned (result_from, result_to))
		{            
		*result_from = sigma( array_from, array_to, 0.5);
		}            
    }

UnsignedM UTL_MATH::Sigma (const UnsignedM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (Sigma_uss, stack);
    return result;
    }

UnsignedM UTL_MATH::Sigma (const UnsignedM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (Sigma_uss, stack);
    return result;
    }

#ifdef ENABLE_3D
UnsignedM UTL_MATH::Sigma (const UnsignedM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    UnsignedM result(0);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (Sigma_uss, stack);
    return result;
    }
#endif

//----------------------------------------------------------------------
//--------   Float      ------------------------------------------------
//----------------------------------------------------------------------

FloatS UTL_MATH::Sigma (const FloatS1D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    FloatS result = 0;
	// Obtain pointers to the raw data:
	const double *array_from, *array_to;
	if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
		{
		result = sigma( array_from, array_to, 0);
		}
	return result;

    }

FloatS UTL_MATH::Sigma (const FloatS2D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    FloatS result = 0;
	// Obtain pointers to the raw data:
	const double *array_from, *array_to;
	if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
		{
		result = sigma( array_from, array_to, 0);
		}
    return result;
    }

#ifdef ENABLE_3D
FloatS UTL_MATH::Sigma (const FloatS3D& Array)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 
    
    FloatS result = 0;
	// Obtain pointers to the raw data:
	const double *array_from, *array_to;
	if (UTL_SV_Helpers::GetPointers(Array, array_from, array_to))
		{
		result = sigma( array_from, array_to, 0);
		}
	return result;
    }
#endif

//
// Single site SIGMA routine
//
void Sigma_fss (UTL_MT_StackS& stack)
    // This function computes Sigma for a single site array.
    {
    const double *array_from, *array_to;
    double       *result_from, *result_to;
    
    if (stack.PopConstFloat (array_from, array_to) &&        
        stack.PopFloat (result_from, result_to))
		{            
		*result_from = sigma( array_from, array_to, 0);
		}        
    }

FloatM UTL_MATH::Sigma (const FloatM1D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (Sigma_fss, stack);
    return result;
    }

FloatM UTL_MATH::Sigma (const FloatM2D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (Sigma_fss, stack);
    return result;
    }

#ifdef ENABLE_3D
FloatM UTL_MATH::Sigma (const FloatM3D& Array)
    {
    UTL_TRACE_BIFS_MSITE(); 
    
    FloatM result(-1);
    
    UTL_MT_Stack stack;
    stack.Push (Array);
    stack.Push (result);
    UTL_MT_Execute (Sigma_fss, stack);
    return result;
    }
#endif


