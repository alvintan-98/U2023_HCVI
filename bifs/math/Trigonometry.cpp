// ****************************** Unison ***************************************
// Trigonometry.cpp
// Source for trig bif functions
// ****************************** Unison ***************************************

#include "Unison.h"
#include <MtStack.h>
#include "list"
#include "bitset"
#include "VarSites.h"
#include "stdint.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include <math.h>

#define RAD_TO_DEG ( 180.0 / M_PI )
#define DEG_TO_RAD ( M_PI / 180.0 )

//######################################################################
//###########    Cosine     ############################################
//######################################################################

FloatS UTL_MATH::Cos (const FloatS& Angle)     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
	return cos(Angle);
}

static void Cos(const double* angle_from, const double* angle_to, double* result_from)
{
	while (angle_from != angle_to)
		*result_from++ = cos(*angle_from++);
}

FloatS1D UTL_MATH::Cos (const FloatS1D& Angle)  // 1 Dimension array
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
	
	FloatS1D result (Angle.GetSize());
	//result.SetOffset (Angle.GetOffset());
	result = -1.0;
	
	// Obtain pointers to the raw data:
	const double *angle_from, *angle_to;
	double       *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Angle, angle_from, angle_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
        ::Cos(angle_from, angle_to, result_from);
	}
	return result;
}


FloatS2D UTL_MATH::Cos (const FloatS2D& Angle)  // 2 Dimension array
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
	
	FloatS2D result (Angle.GetSize(2), Angle.GetSize(1));
	//     result.SetOffset (1, Angle.GetOffset(1));
	//     result.SetOffset (2, Angle.GetOffset(2));
	
	// Obtain pointers to the raw data:
	const double *angle_from, *angle_to;
	double       *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Angle, angle_from, angle_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
        ::Cos(angle_from, angle_to, result_from);
	}
	return result;
}


#ifdef ENABLE_3D
FloatS3D UTL_MATH::Cos (const FloatS3D& Angle)  // 3 Dimension array
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
	
	FloatS2D result (Angle.GetSize(3), Angle.GetSize(2), Angle.GetSize(1));
	//     result.SetOffset (1, Angle.GetOffset(1));
	//     result.SetOffset (2, Angle.GetOffset(2));
	//     result.SetOffset (3, Angle.GetOffset(3));
	
	// Obtain pointers to the raw data:
	const double *angle_from, *angle_to;
	double       *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Angle, angle_from, angle_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		// Go through the angle values and compute the cosines:
        ::Cos(angle_from, angle_to, result_from);
	}
	return result;
}
#endif

// ==================== Multisite

FloatM UTL_MATH::Cos (const FloatM& Angle)    // Multisite Scalar
{
	UTL_TRACE_BIFS_MSITE();      
	
	FloatM result;
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		result[*si1] = cos(Angle[*si1]);
	}
	return result;
}

//
// Single site cos routine
//
void cos_ss (UTL_MT_StackS& stack)
// This function computes cosine for a single site array.
{
	// Pop pointers to the arguments from the stack:
	const double *angle_from, *angle_to;
	double       *result_from, *result_to;
	stack.PopConstFloat (angle_from, angle_to); 
	stack.PopFloat (result_from, result_to); 
	
	::Cos(angle_from, angle_to, result_from);
}

FloatM1D UTL_MATH::Cos (const FloatM1D& Angle)  // 1 Dimension multisite array
{
	UTL_TRACE_BIFS_MSITE();      
	
	FloatM1D result (Angle.GetSize());
	//result.SetOffset (Angle.GetOffset());
	
	UTL_MT_Stack stack;
	stack.Push (Angle);
	stack.Push (result);
	UTL_MT_Execute (cos_ss, stack);
	return result;
}


FloatM2D UTL_MATH::Cos (const FloatM2D& Angle)  // 2 Dimension multisite array
{
	UTL_TRACE_BIFS_MSITE();      
	
	FloatM2D result (Angle.GetSize(2), Angle.GetSize(1));
	//     result.SetOffset (1, Angle.GetOffset(1));
	//     result.SetOffset (2, Angle.GetOffset(2));
	
	UTL_MT_Stack stack;
	stack.Push (Angle);
	stack.Push (result);
	UTL_MT_Execute (cos_ss, stack);
	
	return result;
}


#ifdef ENABLE_3D
FloatM3D UTL_MATH::Cos (const FloatM3D& Angle)  // 3 Dimension multisite array
{
	UTL_TRACE_BIFS_MSITE();      
	
	FloatM2D result (Angle.GetSize(3), Angle.GetSize(2), Angle.GetSize(1));
	//     result.SetOffset (1, Angle.GetOffset(1));
	//     result.SetOffset (2, Angle.GetOffset(2));
	//     result.SetOffset (3, Angle.GetOffset(3));
	
	UTL_MT_Stack stack;
	stack.Push (Angle);
	stack.Push (result);
	UTL_MT_Execute (cos_ss, stack);
	
	return result;
}
#endif

/** @copydoc Cos() */
double UTL_MATH::Cos (double Angle)
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
	return cos(Angle);
}

/*
* Shows an error message in case of bad value for ACos and Asin
*/
static void errorMsgAcosAsin(FloatS value,const StringS& fName, IntS index = -1, SITE site = NO_SITES)
{
	UTL_ErrorValueList  value_list;
	value_list.push_back (UTL_ErrorValueInfo("Value", value));
    if (index == -1)
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, 
						fName + " function - "
						"Value is out of range -1 : +1", 
						 UTL_VOID, site, value_list, __FILE__, __LINE__);
    else
    {
		value_list.push_back (UTL_ErrorValueInfo("Array Index", index));
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, 
					fName + " function - "
					"Value in Array Index is out of range -1 : +1", 
					 UTL_VOID, site, value_list, __FILE__, __LINE__);
	}
}

static void Acos(const double* cosine_from, const double* cosine_to, double* result_from, int* index)
{
	int i = 0;
	while (cosine_from != cosine_to)
	{
		if (*cosine_from < -1.0 || *cosine_from > 1.0)
		{   
			//in an error value, program is not broken 
			*result_from++ = acos (0.0);
			cosine_from++;
			if (*index == -1) // enable fix only first error index
				*index = i;
        }
		else
			*result_from++ = acos (*cosine_from++);
        i++;
	}
}


//######################################################################
//###########    Arc Cosine     ########################################
//######################################################################


FloatS UTL_MATH::ACos (const FloatS& Cosine)     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
	if (Cosine < -1.0 || Cosine > 1.0)
	{
		errorMsgAcosAsin(Cosine, "UTL_MATH::ACos");
		return acos(0.0);
	}
	return acos(Cosine);
}



FloatS1D UTL_MATH::ACos (const FloatS1D& Cosine)  // 1 Dimension array
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
	
	FloatS1D result (Cosine.GetSize(), -1.0);
	//result.SetOffset (Cosine.GetOffset());
	
	// Obtain pointers to the raw data:
	const double *cosine_from, *cosine_to;
	double       *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(Cosine, cosine_from, cosine_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		int index = -1;
		::Acos(cosine_from, cosine_to, result_from, &index);
		if (index != -1)
			errorMsgAcosAsin(*(cosine_from+index), "UTL_MATH::ACos", index);
	}
	return result;
}


FloatS2D UTL_MATH::ACos (const FloatS2D& Cosine)  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Cosine.GetSize(2), Cosine.GetSize(1));
//     result.SetOffset (1, Cosine.GetOffset(1));
//     result.SetOffset (2, Cosine.GetOffset(2));
    
    // Obtain pointers to the raw data:
    const double *cosine_from, *cosine_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Cosine, cosine_from, cosine_to) &&
        UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		int index = -1;
		::Acos(cosine_from, cosine_to, result_from, &index);
		if (index != -1)
			errorMsgAcosAsin(*(cosine_from+index), "UTL_MATH::ACos", index);
	}
    return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_MATH::ACos (const FloatS3D& Cosine)  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Cosine.GetSize(3), Cosine.GetSize(2), Cosine.GetSize(1));
//     result.SetOffset (1, Cosine.GetOffset(1));
//     result.SetOffset (2, Cosine.GetOffset(2));
//     result.SetOffset (3, Cosine.GetOffset(3));
    
    // Obtain pointers to the raw data:
    const double *cosine_from, *cosine_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Cosine, cosine_from, cosine_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		int index = -1;
		::Acos(cosine_from, cosine_to, result_from, &index);
		if (index != -1)
			errorMsgAcosAsin(*(cosine_from+index), "UTL_MATH::ACos", index);
	}
    return result;
}
#endif

// ==================== Multisite

FloatM UTL_MATH::ACos (const FloatM& Cosine)    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    FloatM result;  
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (Cosine[*si1] < -1.0 || Cosine[*si1] > 1.0)
		{
			errorMsgAcosAsin(Cosine[*si1],"UTL_MATH::ACos",-1,*si1);
			result[*si1] = acos(0.0);
		}
		else
			result[*si1] = acos(Cosine[*si1]);
	}
    return result;
}
    
//
// Single site acos routine
//
void acos_ss (UTL_MT_StackS& stack)
// This function computes arc cosine for a single site array.
{
    // Pop pointers to the arguments from the stack:
    const double *cos_from, *cos_to;
    double       *result_from, *result_to;
    stack.PopConstFloat (cos_from, cos_to); 
    stack.PopFloat (result_from, result_to); 
	IntS &Index = stack.PopIntS();
    int index = Index;
	::Acos(cos_from, cos_to, result_from, &index);
    Index = index;
}


FloatM1D UTL_MATH::ACos (const FloatM1D& Cosine)  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result (Cosine.GetSize());
    //result.SetOffset (Cosine.GetOffset());
    IntM Index(-1);
    UTL_MT_Stack stack;
    stack.Push (Cosine);
    stack.Push (result);
    stack.Push (Index);
    UTL_MT_Execute (acos_ss, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (Index[*si1] != -1)
		{
			const double *cosine_from, *cosine_to;
			UTL_SV_Helpers::GetPointers(Cosine[*si1], cosine_from, cosine_to);
			errorMsgAcosAsin(*(cosine_from+Index[*si1]),"UTL_MATH::ACos",Index[*si1],*si1);
		}
	}
    return result;
}


FloatM2D UTL_MATH::ACos (const FloatM2D& Cosine)  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Cosine.GetSize(2), Cosine.GetSize(1));
//     result.SetOffset (1, Cosine.GetOffset(1));
//     result.SetOffset (2, Cosine.GetOffset(2));
    
    IntM Index(-1);
    UTL_MT_Stack stack;
    stack.Push (Cosine);
    stack.Push (result);
    stack.Push (Index);
    UTL_MT_Execute (acos_ss, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (Index[*si1] != -1)
		{
			const double *cosine_from, *cosine_to;
			UTL_SV_Helpers::GetPointers(Cosine[*si1], cosine_from, cosine_to);
			errorMsgAcosAsin(*(cosine_from+Index[*si1]),"UTL_MATH::ACos",Index[*si1],*si1);
		}
	}
    return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_MATH::Acos (const FloatM3D& Cosine)  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Cosine.GetSize(3), Cosine.GetSize(2), Cosine.GetSize(1));
//     result.SetOffset (1, Cosine.GetOffset(1));
//     result.SetOffset (2, Cosine.GetOffset(2));
//     result.SetOffset (3, Cosine.GetOffset(3));
    
    IntM Index(-1);
    UTL_MT_Stack stack;
    stack.Push (Cosine);
    stack.Push (result);
    stack.Push (Index);
    UTL_MT_Execute (acos_ss, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
	{
		if (Index[*si1] != -1)
		{
			const double *cosine_from, *cosine_to;
			UTL_SV_Helpers::GetPointers(Cosine[*si1], cosine_from, cosine_to);
			errorMsgAcosAsin(*(cosine_from+Index[*si1]),"UTL_MATH::ACos",Index[*si1],*si1);
        }
    }
    return result;
}
#endif

double UTL_MATH::ACos (double Cosine)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
	if (Cosine < -1.0 || Cosine > 1.0)
	{
		errorMsgAcosAsin(Cosine, "UTL_MATH::ACos");
		return acos(0.0);
	}
	return acos(Cosine);
}

//######################################################################
//###########      Sine     ############################################
//######################################################################

FloatS UTL_MATH::Sin (const FloatS& Angle)     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    return sin(Angle);
}

static void Sin(const double* angle_from, const double* angle_to, double* result_from)
{
	while (angle_from != angle_to)
		*result_from++ = sin (*angle_from++);

}

FloatS1D UTL_MATH::Sin (const FloatS1D& Angle)  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result (Angle.GetSize());
    //result.SetOffset (Angle.GetOffset());
    
    const double *angle_from, *angle_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Angle, angle_from, angle_to) &&
        UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		::Sin(angle_from, angle_to, result_from);
	}
    return result;
}

FloatS2D UTL_MATH::Sin (const FloatS2D& Angle)  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Angle.GetSize(2), Angle.GetSize(1));
//     result.SetOffset (1, Angle.GetOffset(1));
//     result.SetOffset (2, Angle.GetOffset(2));
    
    const double *angle_from, *angle_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Angle, angle_from, angle_to) &&
        UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		::Sin(angle_from, angle_to, result_from);
	}
    return result;
}


#ifdef ENABLE_3D
FloatS3D UTL_MATH::Sin (const FloatS3D& Angle)  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Angle.GetSize(3), Angle.GetSize(2), Angle.GetSize(1));
//     result.SetOffset (1, Angle.GetOffset(1));
//     result.SetOffset (2, Angle.GetOffset(2));
//     result.SetOffset (3, Angle.GetOffset(3));
    
    double *angle_from, *angle_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Angle, angle_from, angle_to) &&
        UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		::Sin(angle_from, angle_to, result_from);
	}
    return result;
}
#endif

// ==================== Multisite

FloatM UTL_MATH::Sin (const FloatM& Angle)    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
        result[*si1] = sin(Angle[*si1]);
	}
	return result;
}

//
// Single site sin routine
//
void sin_ss (UTL_MT_StackS& stack)
// This function computes sine for a single site array.
{
    // Pop pointers to the arguments from the stack:
    const double *angle_from, *angle_to;
    double       *result_from, *result_to;
    stack.PopConstFloat (angle_from, angle_to); 
    stack.PopFloat (result_from, result_to); 

    ::Sin(angle_from, angle_to, result_from);
}

FloatM1D UTL_MATH::Sin (const FloatM1D& Angle)  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result (Angle.GetSize());
    //result.SetOffset (Angle.GetOffset());
    
    UTL_MT_Stack stack;
    stack.Push (Angle);
    stack.Push (result);
    UTL_MT_Execute (sin_ss, stack);
    
    return result;
}


FloatM2D UTL_MATH::Sin (const FloatM2D& Angle)  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Angle.GetSize(2), Angle.GetSize(1));
//     result.SetOffset (1, Angle.GetOffset(1));
//     result.SetOffset (2, Angle.GetOffset(2));
    
    UTL_MT_Stack stack;
    stack.Push (Angle);
    stack.Push (result);
    UTL_MT_Execute (sin_ss, stack);
    
    return result;
}


#ifdef ENABLE_3D
FloatM3D UTL_MATH::Sin (const FloatM3D& Angle)  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Angle.GetSize(3), Angle.GetSize(2), Angle.GetSize(1));
//     result.SetOffset (1, Angle.GetOffset(1));
//     result.SetOffset (2, Angle.GetOffset(2));
//     result.SetOffset (3, Angle.GetOffset(3));
    
    UTL_MT_Stack stack;
    stack.Push (Angle);
    stack.Push (result);
    UTL_MT_Execute (sin_ss, stack);
    
    return result;
}
#endif

double UTL_MATH::Sin (double Angle)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    return sin(Angle);
}

//######################################################################
//###########    Arc Sine       ########################################
//######################################################################

static void Asin(const double* sine_from, const double* sine_to, double* result_from, int* index)
{
	int i = 0;
	while (sine_from != sine_to)
	{
		if (*sine_from < -1.0 || *sine_from > 1.0)
		{   
			//in an error value, program is not broken 
			*result_from++ = asin (0.0);
			sine_from++;
			if (*index == -1) // enable fix only first error index
				*index = i;
        }
		else
			*result_from++ = asin (*sine_from++);
        i++;
	}
}

FloatS UTL_MATH::ASin (const FloatS& Sine)     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
	if (Sine < -1.0 || Sine > 1.0)
	{
		errorMsgAcosAsin(Sine, "UTL_MATH::ASin");
		return asin(0.0);
	}
	return asin(Sine);
}


FloatS1D UTL_MATH::ASin (const FloatS1D& Sine)  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result (Sine.GetSize(), -1.0);
    //result.SetOffset (Sine.GetOffset());
    
    // Obtain pointers to the raw data:
    const double *sine_from, *sine_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Sine, sine_from, sine_to) &&
        UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		int index = -1;
		::Asin(sine_from, sine_to, result_from, &index);
		if (index != -1)
			errorMsgAcosAsin(*(sine_from+index), "UTL_MATH::ASin", index);
	}
    return result;
}


FloatS2D UTL_MATH::ASin (const FloatS2D& Sine)  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Sine.GetSize(2), Sine.GetSize(1));
//     result.SetOffset (1, Sine.GetOffset(1));
//     result.SetOffset (2, Sine.GetOffset(2));
    
    const double *sine_from, *sine_to;
    double       *result_from, *result_to;
    
    if (UTL_SV_Helpers::GetPointers(Sine, sine_from, sine_to) &&
        UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		int index = -1;
		::Asin(sine_from, sine_to, result_from, &index);
		if (index != -1)
			errorMsgAcosAsin(*(sine_from+index), "UTL_MATH::ASin", index);
	}
    return result;
}


#ifdef ENABLE_3D
FloatS3D UTL_MATH::ASin (const FloatS3D& Sine)  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Sine.GetSize(3), Sine.GetSize(2), Sine.GetSize(1));
//     result.SetOffset (1, Sine.GetOffset(1));
//     result.SetOffset (2, Sine.GetOffset(2));
//     result.SetOffset (3, Sine.GetOffset(3));
    
    // Obtain pointers to the raw data:
    const double *sine_from, *sine_to;
    double       *result_from, *result_to;

    if (UTL_SV_Helpers::GetPointers(Sine, sine_from, sine_to) &&
        UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		int index = -1;
		::Asin(sine_from, sine_to, result_from, &index);
		if (index != -1)
			errorMsgAcosAsin(*(sine_from+index), "UTL_MATH::ASin", index);
	}
    return result;
}
#endif

// ==================== Multisite

FloatM UTL_MATH::ASin (const FloatM& Sine)    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (Sine[*si1] < -1.0 || Sine[*si1] > 1.0)
		{
			errorMsgAcosAsin(Sine[*si1],"UTL_MATH::ASin",-1,*si1);
			result[*si1] = asin(0.0);
		}
		else
			result[*si1] = asin(Sine[*si1]);
	}
    return result;
}
//
// Single site asin routine
//
void asin_ss (UTL_MT_StackS& stack)
// This function computes arc sine for a single site array.
{
    // Pop pointers to the arguments from the stack:
    const double *sine_from, *sine_to;
    double       *result_from, *result_to;
    stack.PopConstFloat (sine_from, sine_to); 
    stack.PopFloat (result_from, result_to); 
	IntS &Index = stack.PopIntS();
    int index = Index;
	::Asin(sine_from, sine_to, result_from, &index);
    Index = index;
}

FloatM1D UTL_MATH::ASin (const FloatM1D& Sine)  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result (Sine.GetSize());
 //   result.SetOffset (Sine.GetOffset());
    IntM Index(-1);
    UTL_MT_Stack stack;
    stack.Push (Sine);
    stack.Push (result);
    stack.Push (Index);
    UTL_MT_Execute (asin_ss, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (Index[*si1] != -1)
		{
			const double *sine_from, *sine_to;
			UTL_SV_Helpers::GetPointers(Sine[*si1], sine_from, sine_to);
			errorMsgAcosAsin(*(sine_from+Index[*si1]),"UTL_MATH::ASin",Index[*si1],*si1);
		}
	}

    return result;
}


FloatM2D UTL_MATH::ASin (const FloatM2D& Sine)  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Sine.GetSize(2), Sine.GetSize(1));
//     result.SetOffset (1, Sine.GetOffset(1));
//     result.SetOffset (2, Sine.GetOffset(2));
    
    IntM Index(-1);
    UTL_MT_Stack stack;
    stack.Push (Sine);
    stack.Push (result);
    stack.Push (Index);
    UTL_MT_Execute (asin_ss, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (Index[*si1] != -1)
		{
			const double *sine_from, *sine_to;
			UTL_SV_Helpers::GetPointers(Sine[*si1], sine_from, sine_to);
			errorMsgAcosAsin(*(sine_from+Index[*si1]),"UTL_MATH::ASin",Index[*si1],*si1);
		}
	}

    return result;
}


#ifdef ENABLE_3D
FloatM3D UTL_MATH::Asin (const FloatM3D& Sine)  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Sine.GetSize(3), Sine.GetSize(2), Sine.GetSize(1));
//     result.SetOffset (1, Sine.GetOffset(1));
//     result.SetOffset (2, Sine.GetOffset(2));
//     result.SetOffset (3, Sine.GetOffset(3));
    
    IntM Index(-1);
    UTL_MT_Stack stack;
    stack.Push (Sine);
    stack.Push (result);
    stack.Push (Index);
    UTL_MT_Execute (asin_ss, stack);
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
	{
		if (Index[*si1] != -1)
		{
			const double *sine_from, *sine_to;
			UTL_SV_Helpers::GetPointers(Sine[*si1], sine_from, sine_to);
			errorMsgAcosAsin(*(sine_from+Index[*si1]),"UTL_MATH::ASin",Index[*si1],*si1);
		}
	}

    return result;
}
#endif

double UTL_MATH::ASin (double Sine)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
	if (Sine < -1.0 || Sine > 1.0)
	{
		errorMsgAcosAsin(Sine, "UTL_MATH::ASin");
		return asin(0.0);
	}
	return asin(Sine);
}


//######################################################################
//###########    Tangent     ###########################################
//######################################################################

FloatS UTL_MATH::Tan (const FloatS& Angle)     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    return tan(Angle);
}

static void Tan(const double* angle_from, const double* angle_to, double* result_from)
{
	while (angle_from != angle_to)
		*result_from++ = tan (*angle_from++);
}

FloatS1D UTL_MATH::Tan (const FloatS1D& Angle)  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result (Angle.GetSize());
    //result.SetOffset (Angle.GetOffset());
    
    // Obtain pointers to the raw data:
    const double *angle_from, *angle_to;
    double       *result_from, *result_to;

    if (UTL_SV_Helpers::GetPointers(Angle, angle_from, angle_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		::Tan(angle_from, angle_to, result_from);
	}
    return result;
}


FloatS2D UTL_MATH::Tan (const FloatS2D& Angle)  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Angle.GetSize(2), Angle.GetSize(1));
//     result.SetOffset (1, Angle.GetOffset(1));
//     result.SetOffset (2, Angle.GetOffset(2));
    
    // Obtain pointers to the raw data:
    const double *angle_from, *angle_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Angle, angle_from, angle_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		::Tan(angle_from, angle_to, result_from);
	}
    return result;
}


#ifdef ENABLE_3D
FloatS3D UTL_MATH::Tan (const FloatS3D& Angle)  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Angle.GetSize(3), Angle.GetSize(2), Angle.GetSize(1));
//     result.SetOffset (1, Angle.GetOffset(1));
//     result.SetOffset (2, Angle.GetOffset(2));
//     result.SetOffset (3, Angle.GetOffset(3));
    
    // Obtain pointers to the raw data:
    const double *angle_from, *angle_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Angle, angle_from, angle_to) &&
        UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		::Tan(angle_from, angle_to, result_from);
	}
    return result;
}
#endif

// ==================== Multisite

FloatM UTL_MATH::Tan (const FloatM& Angle)    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
        result[*si1] = tan(Angle[*si1]);
	}
	return result;
}

//
// Single site tan routine
//
void tan_ss (UTL_MT_StackS& stack)
// This function computes tangent for a single site array.
{
    const double *angle_from, *angle_to;
    double       *result_from, *result_to;
    stack.PopConstFloat (angle_from, angle_to); 
    stack.PopFloat (result_from, result_to); 

    ::Tan(angle_from, angle_to, result_from);
}

FloatM1D UTL_MATH::Tan (const FloatM1D& Angle)  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result (Angle.GetSize());
    //result.SetOffset (Angle.GetOffset());
    
    UTL_MT_Stack stack;
    stack.Push (Angle);
    stack.Push (result);
    UTL_MT_Execute (tan_ss, stack);
    
    return result;
}


FloatM2D UTL_MATH::Tan (const FloatM2D& Angle)  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Angle.GetSize(2), Angle.GetSize(1));
//     result.SetOffset (1, Angle.GetOffset(1));
//     result.SetOffset (2, Angle.GetOffset(2));
    
    UTL_MT_Stack stack;
    stack.Push (Angle);
    stack.Push (result);
    UTL_MT_Execute (tan_ss, stack);
    
    return result;
}


#ifdef ENABLE_3D
FloatM3D UTL_MATH::Tan (const FloatM3D& Angle)  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Angle.GetSize(3), Angle.GetSize(2), Angle.GetSize(1));
//     result.SetOffset (1, Angle.GetOffset(1));
//     result.SetOffset (2, Angle.GetOffset(2));
//     result.SetOffset (3, Angle.GetOffset(3));
    
    UTL_MT_Stack stack;
    stack.Push (Angle);
    stack.Push (result);
    UTL_MT_Execute (tan_ss, stack);
    
    return result;
}
#endif

double UTL_MATH::Tan (double Angle)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    return tan(Angle);
}

//######################################################################
//###########    Arc Tangent     #######################################
//######################################################################

FloatS UTL_MATH::ATan (const FloatS& Tangent)     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    return atan(Tangent);
}

static void ATan(const double* tangent_from, const double* tangent_to, double* result_from)
{
	while (tangent_from != tangent_to)
	{
		*result_from++ = atan (*tangent_from++);
	}
}

FloatS1D UTL_MATH::ATan (const FloatS1D& Tangent)  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result (Tangent.GetSize());
    //result.SetOffset (Tangent.GetOffset());
    
    // Obtain pointers to the raw data:
    const double *tangent_from, *tangent_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Tangent, tangent_from, tangent_to) &&
        UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		::ATan(tangent_from, tangent_to, result_from);
	}
    return result;
}


FloatS2D UTL_MATH::ATan (const FloatS2D& Tangent)  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Tangent.GetSize(2), Tangent.GetSize(1));
//     result.SetOffset (1, Tangent.GetOffset(1));
//     result.SetOffset (2, Tangent.GetOffset(2));
    
    // Obtain pointers to the raw data:
    const double *tangent_from, *tangent_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Tangent, tangent_from, tangent_to) && 
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		::ATan(tangent_from, tangent_to, result_from);
	}
    return result;
}


#ifdef ENABLE_3D
FloatS3D UTL_MATH::ATan (const FloatS3D& Tangent)  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Tangent.GetSize(3), Tangent.GetSize(2), Tangent.GetSize(1));
//     result.SetOffset (1, Tangent.GetOffset(1));
//     result.SetOffset (2, Tangent.GetOffset(2));
//     result.SetOffset (3, Tangent.GetOffset(3));
    
    // Obtain pointers to the raw data:
    const double *tangent_from, *tangent_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Tangent, tangent_from, tangent_to) &&
        UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		::ATan(tangent_from, tangent_to, result_from);
	}
    return result;
}
#endif

// ==================== Multisite

FloatM UTL_MATH::ATan (const FloatM& Tangent)    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
        result[*si1] = atan(Tangent[*si1]);
	}
    return result;
}
    
//
// Single site atan routine
//
void atan_ss (UTL_MT_StackS& stack)
// This function computes arc tangent for a single site array.
{
    // Pop pointers to the arguments from the stack:
    const double *tan_from, *tan_to;
    double       *result_from, *result_to;
    stack.PopConstFloat (tan_from, tan_to); 
    stack.PopFloat (result_from, result_to); 

    ::ATan(tan_from, tan_to, result_from);
}

FloatM1D UTL_MATH::ATan (const FloatM1D& Tangent)  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result (Tangent.GetSize());
    //result.SetOffset (Tangent.GetOffset());
    
    UTL_MT_Stack stack;
    stack.Push (Tangent);
    stack.Push (result);
    UTL_MT_Execute (atan_ss, stack);
    
    return result;
}


FloatM2D UTL_MATH::ATan (const FloatM2D& Tangent)  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Tangent.GetSize(2), Tangent.GetSize(1));
//     result.SetOffset (1, Tangent.GetOffset(1));
//     result.SetOffset (2, Tangent.GetOffset(2));
    
    UTL_MT_Stack stack;
    stack.Push (Tangent);
    stack.Push (result);
    UTL_MT_Execute (atan_ss, stack);
    
    return result;
}


#ifdef ENABLE_3D
FloatM3D UTL_MATH::Atan (const FloatM3D& Tangent)  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Tangent.GetSize(3), Tangent.GetSize(2), Tangent.GetSize(1));
//     result.SetOffset (1, Tangent.GetOffset(1));
//     result.SetOffset (2, Tangent.GetOffset(2));
//     result.SetOffset (3, Tangent.GetOffset(3));
    
    UTL_MT_Stack stack;
    stack.Push (Tangent);
    stack.Push (result);
    UTL_MT_Execute (atan_ss, stack);
    
    return result;
}
#endif

double UTL_MATH::ATan (double Tangent)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    return atan(Tangent);
}

//######################################################################
//###########    Arc Tangent2   ########################################
//######################################################################

FloatS UTL_MATH::ATan2 (const FloatS& Y, const FloatS& X)      // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
	return atan2(Y, X);
}

static void ATan2(const double* y_from, const double* y_to, const double *x_from, double* result_from)
{
	while (y_from != y_to)
	{
		*result_from++ = atan2 (*y_from++, *x_from++);
	}
}

FloatS1D UTL_MATH::ATan2 (const FloatS1D& Y, const FloatS1D& X)  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result (Y.GetSize());
    //result.SetOffset (Y.GetOffset());
    
    // Make sure the two input arrays are the same size
    if (X.GetSize() != Y.GetSize())
	{
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("Y size", FloatS(Y.GetSize())));
        value_list.push_back (UTL_ErrorValueInfo("X size", FloatS(X.GetSize())));
        
        // Report the error:
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Input array sizes unequal", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
	}
    else
	{
        const double *x_from, *x_to;
        const double *y_from, *y_to;
        double       *result_from, *result_to;
        
        if (UTL_SV_Helpers::GetPointers(X, x_from, x_to) && 
			UTL_SV_Helpers::GetPointers(Y, y_from, y_to) &&
            UTL_SV_Helpers::GetPointers(result, result_from, result_to))
		{
			::ATan2(y_from, y_to, x_from, result_from);
		}
	}
    return result;
}


FloatS2D UTL_MATH::ATan2 (const FloatS2D& Y, const FloatS2D& X)  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Y.GetSize(2), Y.GetSize(1));
//     result.SetOffset (1, Y.GetOffset(1));
//     result.SetOffset (2, Y.GetOffset(2));
    
    // Make sure the two input arrays are the same size
    if ((X.GetSize(1) != Y.GetSize(1)) || (X.GetSize(2) != Y.GetSize(2)))
	{
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("Y size[1]", FloatS(Y.GetSize(1))));
        value_list.push_back (UTL_ErrorValueInfo("X size[1]", FloatS(X.GetSize(1))));
        value_list.push_back (UTL_ErrorValueInfo("Y size[2]", FloatS(Y.GetSize(2))));
        value_list.push_back (UTL_ErrorValueInfo("X size[2]", FloatS(X.GetSize(2))));
        
        // Report the error:
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Input array sizes unequal", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
	}
    else
	{
        const double *x_from, *x_to;
        const double *y_from, *y_to;
        double       *result_from, *result_to;
        if (UTL_SV_Helpers::GetPointers(X, x_from, x_to) &&
            UTL_SV_Helpers::GetPointers(Y, y_from, y_to) &&
            UTL_SV_Helpers::GetPointers(result, result_from, result_to))
		{
			::ATan2(y_from, y_to, x_from, result_from);
		}
	}
    return result;
} 


#ifdef ENABLE_3D
FloatS3D UTL_MATH::ATan2 (const FloatS3D& Y, const FloatS3D& X)  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Y.GetSize(3), Y.GetSize(2), Y.GetSize(1));
//     result.SetOffset (1, Y.GetOffset(1));
//     result.SetOffset (2, Y.GetOffset(2));
//     result.SetOffset (3, Y.GetOffset(3));
    
    // Make sure the two input arrays are the same size
    if ((X.GetSize(1) != Y.GetSize(1)) ||
        (X.GetSize(2) != Y.GetSize(2)) ||
        (X.GetSize(3) != Y.GetSize(3)))
	{
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("Y size[1]", FloatS(Y.GetSize(1))));
        value_list.push_back (UTL_ErrorValueInfo("X size[1]", FloatS(X.GetSize(1))));
        value_list.push_back (UTL_ErrorValueInfo("Y size[2]", FloatS(Y.GetSize(2))));
        value_list.push_back (UTL_ErrorValueInfo("X size[2]", FloatS(X.GetSize(2))));
        value_list.push_back (UTL_ErrorValueInfo("Y size[3]", FloatS(Y.GetSize(3))));
        value_list.push_back (UTL_ErrorValueInfo("X size[3]", FloatS(X.GetSize(3))));
        
        // Report the error:
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Input array sizes unequal", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
	}
    else
	{
        const double *x_from, *x_to;
        const double *y_from, *y_to;
        double       *result_from, *result_to;
        
        if (UTL_SV_Helpers::GetPointers(Sine, x_from, x_to) &&
            UTL_SV_Helpers::GetPointers(result, y_from, y_to) &&
            UTL_SV_Helpers::GetPointers(result, result_from, result_to))
		{
			::ATan2(y_from, y_to, x_from, result_from);
		}
	}
    return result;
}
#endif

// ==================== Multisite

FloatM UTL_MATH::ATan2 (const FloatM& Y, const FloatM& X)    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
        result[*si1] = atan2(Y[*si1], X[*si1]);
	}
    return result;
}
    
//
// Single site acos routine
//
void atan2_ss (UTL_MT_StackS& stack)
// This function computes arc tangent2 for single site arrays.
{
    // Pop pointers to the arguments from the stack:
    const double *y_from, *y_to;
    const double *x_from, *x_to;
    double       *result_from, *result_to;
    stack.PopConstFloat (y_from, y_to); 
    stack.PopConstFloat (x_from, x_to); 
    stack.PopFloat (result_from, result_to); 

    ::ATan2(y_from, y_to, x_from, result_from);
}
                          

FloatM1D UTL_MATH::ATan2 (const FloatM1D& Y, const FloatM1D& X)  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result (Y.GetSize(), -1.0);
    //result.SetOffset (Y.GetOffset());
    
    // Make sure the two input arrays are the same size
    if (X.GetSize() != Y.GetSize())
	{
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("Y size", FloatS(Y.GetSize())));
        value_list.push_back (UTL_ErrorValueInfo("X size", FloatS(X.GetSize())));
        
        // Report the error:
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Input array sizes unequal", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
	}
    else
	{
        UTL_MT_Stack stack;
        stack.Push (Y);
        stack.Push (X);
        stack.Push (result);
        UTL_MT_Execute (atan2_ss, stack);
	}
    return result;
}


FloatM2D UTL_MATH::ATan2 (const FloatM2D& Y, const FloatM2D& X)  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Y.GetSize(2), Y.GetSize(1), -1.0);
//     result.SetOffset (1, Y.GetOffset(1));
//     result.SetOffset (2, Y.GetOffset(2));
    
    // Make sure the two input arrays are the same size
    if ((X.GetSize(1) != Y.GetSize(1)) || (X.GetSize(2) != Y.GetSize(2)))
	{
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("Y size[1]", FloatS(Y.GetSize(1))));
        value_list.push_back (UTL_ErrorValueInfo("X size[1]", FloatS(X.GetSize(1))));
        value_list.push_back (UTL_ErrorValueInfo("Y size[2]", FloatS(Y.GetSize(2))));
        value_list.push_back (UTL_ErrorValueInfo("X size[2]", FloatS(X.GetSize(2))));
        
        // Report the error:
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Input array sizes unequal", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
	}
	else
	{
        UTL_MT_Stack stack;
        stack.Push (Y);
        stack.Push (X);
        stack.Push (result);
        UTL_MT_Execute (atan2_ss, stack);
	}
    return result;
}


#ifdef ENABLE_3D
FloatM3D UTL_MATH::ATan2 (const FloatM3D& Y, const FloatM3D& X)  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Y.GetSize(3), Y.GetSize(2), Y.GetSize(1));
//     result.SetOffset (1, Y.GetOffset(1));
//     result.SetOffset (2, Y.GetOffset(2));
//     result.SetOffset (3, Y.GetOffset(3));
    
    // Make sure the two input arrays are the same size
    if ((X.GetSize(1) != Y.GetSize(1)) ||
        (X.GetSize(2) != Y.GetSize(2)) ||
        (X.GetSize(3) != Y.GetSize(3)))
	{
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("Y size[1]", FloatS(Y.GetSize(1))));
        value_list.push_back (UTL_ErrorValueInfo("X size[1]", FloatS(X.GetSize(1))));
        value_list.push_back (UTL_ErrorValueInfo("Y size[2]", FloatS(Y.GetSize(2))));
        value_list.push_back (UTL_ErrorValueInfo("X size[2]", FloatS(X.GetSize(2))));
        value_list.push_back (UTL_ErrorValueInfo("Y size[3]", FloatS(Y.GetSize(3))));
        value_list.push_back (UTL_ErrorValueInfo("X size[3]", FloatS(X.GetSize(3))));
        
        // Report the error:
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Input array sizes unequal", 
                         UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);
	}
    else
	{
        UTL_MT_Stack stack;
        stack.Push (Y);
        stack.Push (X);
        stack.Push (result);
        UTL_MT_Execute (atan2_ss, stack);
	}
    return result;
}
#endif


//######################################################################
//###########    Degrees    ############################################
//######################################################################

FloatS UTL_MATH::Deg (const FloatS& Radians)     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    return (Radians * RAD_TO_DEG);
}

static void Deg(const double* radians_from, const double* radians_to, double* result_from)
{
	while (radians_from != radians_to)
		*result_from++ = (*radians_from++ * RAD_TO_DEG);
}

FloatS1D UTL_MATH::Deg (const FloatS1D& Radians)  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result (Radians.GetSize());
    //result.SetOffset (Radians.GetOffset());
    
    // Obtain pointers to the raw data:
    const double *radians_from, *radians_to;
    double *result_from, *result_to;

    if (UTL_SV_Helpers::GetPointers(Radians, radians_from, radians_to) &&
        UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		::Deg(radians_from, radians_to, result_from);
	}
    return result;
}


FloatS2D UTL_MATH::Deg (const FloatS2D& Radians)  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Radians.GetSize(2), Radians.GetSize(1));
//     result.SetOffset (1, Radians.GetOffset(1));
//     result.SetOffset (2, Radians.GetOffset(2));
    
    // Obtain pointers to the raw data:
    const double *radians_from, *radians_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Radians, radians_from, radians_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		::Deg(radians_from, radians_to, result_from);
	}
    return result;
}


#ifdef ENABLE_3D
FloatS3D UTL_MATH::Deg (const FloatS3D& Radians)  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Radians.GetSize(3), Radians.GetSize(2), Radians.GetSize(1));
//     result.SetOffset (1, Radians.GetOffset(1));
//     result.SetOffset (2, Radians.GetOffset(2));
//     result.SetOffset (3, Radians.GetOffset(3));
    
    // Obtain pointers to the raw data:
    const double *radians_from, *radians_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Radians, radians_from, radians_to) &&
		UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		::Deg(radians_from, radians_to, result_from);
	}
	return result;
}
#endif

// ==================== Multisite

FloatM UTL_MATH::Deg (const FloatM& Radians)    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
        result[*si1] = (Radians[*si1] * RAD_TO_DEG);
	}
    return result;
}

//
// Single site deg routine
//
void deg_ss (UTL_MT_StackS& stack)
// This function computes degrees for a single site array.
{
    // Pop pointers to the arguments from the stack:
    const double *radians_from, *radians_to;
    double       *result_from, *result_to;
    stack.PopConstFloat (radians_from, radians_to); 
    stack.PopFloat (result_from, result_to); 

    ::Deg(radians_from, radians_to, result_from);
}

FloatM1D UTL_MATH::Deg (const FloatM1D& Radians)  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result (Radians.GetSize());
    //result.SetOffset (Radians.GetOffset());
    
    UTL_MT_Stack stack;
    stack.Push (Radians);
    stack.Push (result);
    UTL_MT_Execute (deg_ss, stack);
    
    return result;
}


FloatM2D UTL_MATH::Deg (const FloatM2D& Radians)  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Radians.GetSize(2), Radians.GetSize(1));
//     result.SetOffset (1, Radians.GetOffset(1));
//     result.SetOffset (2, Radians.GetOffset(2));
    
    UTL_MT_Stack stack;
    stack.Push (Radians);
    stack.Push (result);
    UTL_MT_Execute (deg_ss, stack);
    
    return result;
}


#ifdef ENABLE_3D
FloatM3D UTL_MATH::Deg (const FloatM3D& Radians)  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Radians.GetSize(3), Radians.GetSize(2), Radians.GetSize(1));
//     result.SetOffset (1, Radians.GetOffset(1));
//     result.SetOffset (2, Radians.GetOffset(2));
//     result.SetOffset (3, Radians.GetOffset(3));
    
    UTL_MT_Stack stack;
    stack.Push (Radians);
    stack.Push (result);
    UTL_MT_Execute (deg_ss, stack);
    
    return result;
}
#endif

double UTL_MATH::Deg (double Radians)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    return (Radians * RAD_TO_DEG);
}

//######################################################################
//###########    Radians    ############################################
//######################################################################

FloatS UTL_MATH::Rad (const FloatS& Degrees)     // Scalar
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    return (Degrees * DEG_TO_RAD);
}

static void Rad(const double* degrees_from, const double* degrees_to, double* result_from)
{
	while (degrees_from != degrees_to)
		*result_from++ = (*degrees_from++ * DEG_TO_RAD);
}

FloatS1D UTL_MATH::Rad (const FloatS1D& Degrees)  // 1 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS1D result (Degrees.GetSize());
    //result.SetOffset (Degrees.GetOffset());
    
    // Obtain pointers to the raw data:
    const double *degrees_from, *degrees_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Degrees, degrees_from, degrees_to) &&
        UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		::Rad(degrees_from, degrees_to, result_from);
	}
    return result;
}


FloatS2D UTL_MATH::Rad (const FloatS2D& Degrees)  // 2 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Degrees.GetSize(2), Degrees.GetSize(1));
//     result.SetOffset (1, Degrees.GetOffset(1));
//     result.SetOffset (2, Degrees.GetOffset(2));
    
    // Obtain pointers to the raw data:
    const double *degrees_from, *degrees_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Degrees, degrees_from, degrees_to) &&
        UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
        ::Rad(degrees_from, degrees_to, result_from);
	}
    return result;
}


#ifdef ENABLE_3D
FloatS3D UTL_MATH::Rad (const FloatS3D& Degrees)  // 3 Dimension array
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();      
    
    FloatS2D result (Degrees.GetSize(3), Degrees.GetSize(2), Degrees.GetSize(1));
//     result.SetOffset (1, Degrees.GetOffset(1));
//     result.SetOffset (2, Degrees.GetOffset(2));
//     result.SetOffset (3, Degrees.GetOffset(3));
    
    // Obtain pointers to the raw data:
    const double *degrees_from, *degrees_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Degrees, degrees_from, degrees_to) && 
        UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		::Rad(degrees_from, degrees_to, result_from);
	}
    return result;
}
#endif

// ==================== Multisite

FloatM UTL_MATH::Rad (const FloatM& Degrees)    // Multisite Scalar
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM result;  
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
        result[*si1] = (Degrees[*si1] * DEG_TO_RAD);
	}
    return result;
}

//
// Single site rad routine
//
void rad_ss (UTL_MT_StackS& stack)
// This function computes radrees for a single site array.
{
    const double *degrees_from, *degrees_to;
    double       *result_from, *result_to;
    stack.PopConstFloat (degrees_from, degrees_to); 
    stack.PopFloat (result_from, result_to); 

    ::Rad(degrees_from, degrees_to, result_from);
}

FloatM1D UTL_MATH::Rad (const FloatM1D& Degrees)  // 1 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM1D result (Degrees.GetSize());
    //result.SetOffset (Degrees.GetOffset());
    
    UTL_MT_Stack stack;
    stack.Push (Degrees);
    stack.Push (result);
    UTL_MT_Execute (rad_ss, stack);
    
    return result;
}


FloatM2D UTL_MATH::Rad (const FloatM2D& Degrees)  // 2 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Degrees.GetSize(2), Degrees.GetSize(1));
//     result.SetOffset (1, Degrees.GetOffset(1));
//     result.SetOffset (2, Degrees.GetOffset(2));
    
    UTL_MT_Stack stack;
    stack.Push (Degrees);
    stack.Push (result);
    UTL_MT_Execute (rad_ss, stack);
    
    return result;
}


#ifdef ENABLE_3D
FloatM3D UTL_MATH::Rad (const FloatM3D& Degrees)  // 3 Dimension multisite array
{
    UTL_TRACE_BIFS_MSITE();      
    
    FloatM2D result (Degrees.GetSize(3), Degrees.GetSize(2), Degrees.GetSize(1));
//     result.SetOffset (1, Degrees.GetOffset(1));
//     result.SetOffset (2, Degrees.GetOffset(2));
//     result.SetOffset (3, Degrees.GetOffset(3));
    
    UTL_MT_Stack stack;
    stack.Push (Degrees);
    stack.Push (result);
    UTL_MT_Execute (rad_ss, stack);
    
    return result;
}
#endif

double UTL_MATH::Rad (double Degrees)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    return (Degrees * DEG_TO_RAD);
}
