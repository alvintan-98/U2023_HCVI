// ****************************** Unison ***************************************
// ConvCont.cpp
// Source for data conversion functions - continue implemetation of other 
// conversation functions
// ****************************** Unison ***************************************

#include <MtStack.h>
#include "vector"
#include "UnisonErrors.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include "internal/Conv.h"

using namespace UTL;

static void msgMagRatio(double val,SITE site)
{
	if (val < 0)
	{
		UTL_ErrorValueList values;
		FloatS Ratio(val);
        values.push_back( UTL_ErrorValueInfo("Magnitude Ratio", Ratio) );
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "UTL_CONV::MagRatioTodB function - "
        "A negative value is passed", UTL_VOID,
        site, values, __FILE__, __LINE__);
	}
}


static void msgPowerRatio(double val,SITE site)
{
	if (val < 0)
	{
		UTL_ErrorValueList values;
		FloatS Ratio(val);
        values.push_back( UTL_ErrorValueInfo("Power Ratio", Ratio) );
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "UTL_CONV::PowerRatioTodB function - "
        "A negative value is passed", UTL_VOID,
        site, values, __FILE__, __LINE__);
	}
}


static void msgMagRatiodBc(double val,SITE site)
{
	
	if (val < 0)
	{
		UTL_ErrorValueList values;
		FloatS Ratio(val);
        values.push_back( UTL_ErrorValueInfo("Ratio or MaxRatio", Ratio) );
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "UTL_CONV::MagRatioTodBc function - "
        "A negative value is passed", UTL_VOID,
        site, values, __FILE__, __LINE__);
	}
}


static bool checkParamMsgdBcMax(double val,SITE site)
{
	
	if (val <= 0)
	{
		UTL_ErrorValueList values;
		FloatS Ratio(val);
        values.push_back( UTL_ErrorValueInfo("MaxRatio", Ratio) );
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "UTL_CONV::MagRatioTodBc function - "
        "A negative or zero value is passed for MaxRatio", UTL_VOID,
        site, values, __FILE__, __LINE__);
        return false;
	}
	return true;
}


static void mag_ratio_to_dB_m (UTL_MT_StackS& stack)
{
	const double *input_from, *input_to;
	double *result_from, *result_to;

	stack.PopConstFloat (input_from, input_to);
	stack.PopFloat (result_from, result_to);

	const double * err =  LTXC::Math::MagRatioTodB(input_from,input_to,result_from);
	if (err != NULL)
		msgMagRatio(*err,stack.GetSite());
}


static void dB_to_mag_ratio_m (UTL_MT_StackS& stack)
{
	const double *input_from, *input_to;
	double *result_from, *result_to;

	stack.PopConstFloat (input_from, input_to);
	stack.PopFloat (result_from, result_to);

	LTXC::Math::dBToMagRatio(input_from,input_to,result_from);
}


static void mag_ratio_to_dBc_m (UTL_MT_StackS& stack)
{
	const double *input_from, *input_to;
	double *result_from, *result_to;
	stack.PopConstFloat (input_from, input_to);
	stack.PopFloat (result_from, result_to);
    double maxRatio = stack.PopFloatS();
	if (!checkParamMsgdBcMax(maxRatio,stack.GetSite()))
       return;
	const double * err =  LTXC::Math::MagRatioTodBc(input_from,input_to,maxRatio,result_from);
	if (err != NULL)
		msgMagRatiodBc(*err,stack.GetSite());
}


static void power_ratio_to_dB_m (UTL_MT_StackS& stack)
{
	const double *input_from, *input_to;
	double *result_from, *result_to;

	stack.PopConstFloat (input_from, input_to);
	stack.PopFloat (result_from, result_to);

	const double * err =  LTXC::Math::PowerRatioTodB(input_from,input_to,result_from);
	if (err != NULL)
		msgPowerRatio(*err,stack.GetSite());
}

static void dB_to_power_ratio_m (UTL_MT_StackS& stack)
{
	const double *input_from, *input_to;
	double *result_from, *result_to;

	stack.PopConstFloat (input_from, input_to);
	stack.PopFloat (result_from, result_to);

	LTXC::Math::dBToPowerRatio(input_from,input_to,result_from);
}

//-------------------------------------
//  MagRatioTodB
//-------------------------------------

FloatS UTL_CONV::MagRatioTodB (const FloatS& Ratio)
{
	UTL_TRACE_BIFS_SSITE();
    double input = Ratio;
    double result = 0;
	const double * err =  LTXC::Math::MagRatioTodB(&input,&input+1,&result);
	if (err != NULL)
		msgMagRatio(*err,NO_SITES);
	return result; 
}


FloatS1D UTL_CONV::MagRatioTodB (const FloatS1D& Ratio)
{
	UTL_TRACE_BIFS_SSITE();

	FloatS1D result(Ratio.GetSize()/* - Ratio.GetOffset() */);
	
    const double *input_from, *input_to;
    double       *result_from, *result_to;

    if (UTL_SV_Helpers::GetPointers(Ratio, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        {	
        	const double * err =  LTXC::Math::MagRatioTodB(input_from,input_to,result_from);
        	if (err != NULL)
       			msgMagRatio(*err,NO_SITES);
        }
    }   
	return result;
}

FloatS2D UTL_CONV::MagRatioTodB (const FloatS2D& Ratio)
{
	UTL_TRACE_BIFS_SSITE();

	int asize = Ratio.GetSize(1)/* - Ratio.GetOffset(1) */;
	int asize2 = Ratio.GetSize(2)/* - Ratio.GetOffset(2) */;
	FloatS2D result(asize2, asize);
	
    // Obtain pointers to the raw data:
    const double *input_from, *input_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Ratio, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        {
        	const double * err =  LTXC::Math::MagRatioTodB(input_from,input_to,result_from);
        	if (err != NULL)
       			msgMagRatio(*err,NO_SITES);
        }
    }
	return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_CONV::MagRatioTodB (const FloatS3D& Ratio)
{
	UTL_TRACE_BIFS_SSITE();

	int asize = Ratio.GetSize(1)/* - Ratio.GetOffset(1) */;
	int asize2 = Ratio.GetSize(2)/* - Ratio.GetOffset(2) */;
	int asize3 = Ratio.GetSize(3)/* - Ratio.GetOffset(3) */;
	FloatS3D result(asize3, asize2, asize);
    // Obtain pointers to the raw data:
    const double *input_from, *input_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Ratio, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        {
        	const double * err =  LTXC::Math::MagRatioTodB(input_from,input_to,result_from);
        	if (err != NULL)
       			msgMagRatio(*err,NO_SITES);
        }
    }
	return result;
}
#endif


FloatM UTL_CONV::MagRatioTodB (const FloatM& Ratio)
{
	UTL_TRACE_BIFS_MSITE();

	const FloatM1D input(1,Ratio);
	FloatM1D result(1, 0.0);

	UTL_MT_Stack stack;
	stack.Push(input);
	stack.Push(result);
	UTL_MT_Execute (mag_ratio_to_dB_m, stack);

	return result[0];
}


FloatM1D UTL_CONV::MagRatioTodB (const FloatM1D& Ratio)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM1D result(Ratio.GetSize(), 0.0);

	UTL_MT_Stack stack;
	stack.Push(Ratio);
	stack.Push(result);
	UTL_MT_Execute (mag_ratio_to_dB_m, stack);

	return result;
}

FloatM2D UTL_CONV::MagRatioTodB (const FloatM2D& Ratio)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM2D result (Ratio.GetSize(2),
			         Ratio.GetSize(1), 0.0);

	UTL_MT_Stack stack;
	stack.Push(Ratio);
	stack.Push(result);
	UTL_MT_Execute(mag_ratio_to_dB_m, stack);

	return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_CONV::MagRatioTodB(const FloatM3D& Ratio)
{
	UTL_TRACE_BIFS_MSITE();
	
	FloatM3D result(
			Ratio.GetSize(3), 
			Ratio.GetSize(2),
			Ratio.GetSize(1), 0.0);

	UTL_MT_Stack stack;
	stack.Push(Ratio);
	stack.Push(result);
	UTL_MT_Execute(mag_ratio_to_dB_m, stack);
	
	return result;
}
#endif

double UTL_CONV::MagRatioTodB(double Ratio)
{
	UTL_TRACE_BIFS_SSITE();
    double input = Ratio;
    double result = 0;
	const double * err =  LTXC::Math::MagRatioTodB(&input,&input+1,&result);
	if (err != NULL)
		msgMagRatio(*err,NO_SITES);
	return result;
}

//-------------------------------------
//  dBToMagRatio
//-------------------------------------


FloatS UTL_CONV::dBToMagRatio (const FloatS& dB)
{
	UTL_TRACE_BIFS_SSITE();
    double input = dB;
    double result;
	LTXC::Math::dBToMagRatio(&input,&input+1,&result);
	return result; 
}


FloatS1D UTL_CONV::dBToMagRatio (const FloatS1D& dB)
{
	UTL_TRACE_BIFS_SSITE();

	FloatS1D result(dB.GetSize()/* - dB.GetOffset() */);
	
    const double *input_from, *input_to;
    double       *result_from, *result_to;

    if (UTL_SV_Helpers::GetPointers(dB, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        	LTXC::Math::dBToMagRatio(input_from,input_to,result_from);
    }   
	return result;
}

FloatS2D UTL_CONV::dBToMagRatio (const FloatS2D& dB)
{
	UTL_TRACE_BIFS_SSITE();

	int asize = dB.GetSize(1)/* - dB.GetOffset(1) */;
	int asize2 = dB.GetSize(2)/* - dB.GetOffset(2) */;
	FloatS2D result(asize2, asize);
	
    // Obtain pointers to the raw data:
    const double *input_from, *input_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(dB, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        	LTXC::Math::dBToMagRatio(input_from,input_to,result_from);
    }
	return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_CONV::dBToMagRatio (const FloatS3D& dB)
{
	UTL_TRACE_BIFS_SSITE();

	int asize = dB.GetSize(1)/* - dB.GetOffset(1) */;
	int asize2 = dB.GetSize(2)/* - dB.GetOffset(2) */;
	int asize3 = dB.GetSize(3)/* - dB.GetOffset(3) */;
	FloatS3D result(asize3, asize2, asize);
    // Obtain pointers to the raw data:
    const double *input_from, *input_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(dB, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        	LTXC::Math::dBToMagRatio(input_from,input_to,result_from);
    }
	return result;
}
#endif


FloatM UTL_CONV::dBToMagRatio (const FloatM& dB)
{
	UTL_TRACE_BIFS_MSITE();
	
	const FloatM1D input(1,dB);
	FloatM1D result(1, 0.0);

	UTL_MT_Stack stack;
	stack.Push(input);
	stack.Push(result);
	UTL_MT_Execute (dB_to_mag_ratio_m, stack);

	return result[0];
}


FloatM1D UTL_CONV::dBToMagRatio (const FloatM1D& dB)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM1D result(dB.GetSize(), 0.0);

	UTL_MT_Stack stack;
	stack.Push(dB);
	stack.Push(result);
	UTL_MT_Execute (dB_to_mag_ratio_m, stack);

	return result;
}

FloatM2D UTL_CONV::dBToMagRatio (const FloatM2D& dB)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM2D result (dB.GetSize(2), 
			         dB.GetSize(1), 0.0);

	UTL_MT_Stack stack;
	stack.Push(dB);
	stack.Push(result);
	UTL_MT_Execute(dB_to_mag_ratio_m, stack);

	return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_CONV::dBToMagRatio(const FloatM3D& dB)
{
	UTL_TRACE_BIFS_MSITE();
	
	FloatM3D result(dB.GetSize(3),
			dB.GetSize(2),
			dB.GetSize(1), 0.0);

	UTL_MT_Stack stack;
	stack.Push(dB);
	stack.Push(result);
	UTL_MT_Execute(dB_to_mag_ratio_m, stack);
	
	return result;
}
#endif

double UTL_CONV::dBToMagRatio(double dB)
{
	UTL_TRACE_BIFS_SSITE();
    double input = dB;
    double result;
	LTXC::Math::dBToMagRatio(&input,&input+1,&result);
	return result;
}

//-------------------------------------
//  MagRatioTodBc
//-------------------------------------


FloatS UTL_CONV::MagRatioTodBc (const FloatS& Ratio)
{
	UTL_TRACE_BIFS_SSITE();
    double input = Ratio;
    double result = 0;
	if (checkParamMsgdBcMax(input,NO_SITES))
	   LTXC::Math::MagRatioTodBc(&input,&input+1,input,&result);
	return result; 
}


FloatS1D UTL_CONV::MagRatioTodBc (const FloatS1D& Ratio)
{
	UTL_TRACE_BIFS_SSITE();

	FloatS1D result(Ratio.GetSize()/* - Ratio.GetOffset() */);
	
    const double *input_from, *input_to;
    double       *result_from, *result_to;

    if (UTL_SV_Helpers::GetPointers(Ratio, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        {	
        	FloatS maxRatio = UTL_MATH::Max(Ratio);
        	if (checkParamMsgdBcMax(maxRatio,NO_SITES))
        	{	
        		const double * err =  LTXC::Math::MagRatioTodBc(input_from,input_to,maxRatio,result_from);
        		if (err != NULL)
        			msgMagRatiodBc(*err,NO_SITES);
        	}	
        }
    }   
	return result;
}

FloatS2D UTL_CONV::MagRatioTodBc (const FloatS2D& Ratio)
{
	UTL_TRACE_BIFS_SSITE();

	int asize = Ratio.GetSize(1)/* - Ratio.GetOffset(1) */;
	int asize2 = Ratio.GetSize(2)/* - Ratio.GetOffset(2) */;
	FloatS2D result(asize2, asize);
	
    // Obtain pointers to the raw data:
    const double *input_from, *input_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Ratio, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        {
        	FloatS maxRatio = UTL_MATH::Max(Ratio);
        	if (checkParamMsgdBcMax(maxRatio,NO_SITES))
        	{	
        		const double * err =  LTXC::Math::MagRatioTodBc(input_from,input_to,maxRatio,result_from);
        		if (err != NULL)
        			msgMagRatiodBc(*err,NO_SITES);
        	}	
        }
    }
	return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_CONV::MagRatioTodBc (const FloatS3D& Ratio)
{
	UTL_TRACE_BIFS_SSITE();

	int asize = Ratio.GetSize(1)/* - Ratio.GetOffset(1) */;
	int asize2 = Ratio.GetSize(2)/* - Ratio.GetOffset(2) */;
	int asize3 = Ratio.GetSize(3)/* - Ratio.GetOffset(3) */;
	FloatS3D result(asize3, asize2, asize);
    // Obtain pointers to the raw data:
    const double *input_from, *input_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Ratio, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        {
        	FloatS maxRatio = UTL_MATH::Max(Ratio);
        	if (checkParamMsgdBcMax(maxRatio,NO_SITES))
        	{	
        		const double * err =  LTXC::Math::MagRatioTodBc(input_from,input_to,maxRatio,result_from);
        		if (err != NULL)
        			msgMagRatiodBc(*err,NO_SITES);
        	}	
        }
    }
	return result;
}

#endif

FloatM UTL_CONV::MagRatioTodBc (const FloatM& Ratio)
{
	UTL_TRACE_BIFS_MSITE();
	
	const FloatM1D input(1, Ratio);
	FloatM1D result(1, 0.0);

	UTL_MT_Stack stack;
	FloatM maxRatio = Ratio;
	stack.Push(input);
	stack.Push(result);
	stack.Push(maxRatio); 
	UTL_MT_Execute (mag_ratio_to_dBc_m, stack);

	return result[0];

}


FloatM1D UTL_CONV::MagRatioTodBc (const FloatM1D& Ratio)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM1D result(Ratio.GetSize(), 0.0);
	//result.SetOffset(Ratio.GetOffset());

	UTL_MT_Stack stack;
	FloatM maxRatio = UTL_MATH::Max(Ratio);
	stack.Push(Ratio);
	stack.Push(result);
	stack.Push(maxRatio);
	UTL_MT_Execute (mag_ratio_to_dBc_m, stack);

	return result;
}

FloatM2D UTL_CONV::MagRatioTodBc (const FloatM2D& Ratio)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM2D result (Ratio.GetSize(2),
			         Ratio.GetSize(1), 0.0);

	UTL_MT_Stack stack;
	FloatM maxRatio = UTL_MATH::Max(Ratio);
	stack.Push(Ratio);
	stack.Push(result);
	stack.Push(maxRatio);
	UTL_MT_Execute(mag_ratio_to_dBc_m, stack);

	return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_CONV::MagRatioTodBc(const FloatM3D& Ratio)
{
	UTL_TRACE_BIFS_MSITE();
	
	FloatM3D result(Ratio.GetSize(3),
			Ratio.GetSize(2),
			Ratio.GetSize(1), 0.0);

	UTL_MT_Stack stack;
	FloatM maxRatio = UTL_MATH::Max(Ratio);
	stack.Push(Ratio);
	stack.Push(result);
	stack.Push(maxRatio);
	UTL_MT_Execute(mag_ratio_to_dBc_m, stack);
	
	return result;
}
#endif

double UTL_CONV::MagRatioTodBc(double Ratio)
{
	UTL_TRACE_BIFS_SSITE();
    double input = Ratio;
    double result = 0;
	if (checkParamMsgdBcMax(input,NO_SITES))
	   LTXC::Math::MagRatioTodBc(&input,&input+1,input,&result);
	return result;
}

//-------------------------------------
//  PowerRatioTodB
//-------------------------------------

FloatS UTL_CONV::PowerRatioTodB (const FloatS& Ratio)
{
	UTL_TRACE_BIFS_SSITE();
    double input = Ratio;
    double result = 0;
	const double * err =  LTXC::Math::PowerRatioTodB(&input,&input+1,&result);
	if (err != NULL)
		msgPowerRatio(*err,NO_SITES);
	return result; 
}


FloatS1D UTL_CONV::PowerRatioTodB (const FloatS1D& Ratio)
{
	UTL_TRACE_BIFS_SSITE();

	FloatS1D result(Ratio.GetSize()/* - Ratio.GetOffset() */);
	
    const double *input_from, *input_to;
    double       *result_from, *result_to;

    if (UTL_SV_Helpers::GetPointers(Ratio, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        {	
        	const double * err =  LTXC::Math::PowerRatioTodB(input_from,input_to,result_from);
        	if (err != NULL)
       			msgPowerRatio(*err,NO_SITES);
        }
    }   
	return result;
}

FloatS2D UTL_CONV::PowerRatioTodB (const FloatS2D& Ratio)
{
	UTL_TRACE_BIFS_SSITE();

	int asize = Ratio.GetSize(1)/* - Ratio.GetOffset(1) */;
	int asize2 = Ratio.GetSize(2)/* - Ratio.GetOffset(2) */;
	FloatS2D result(asize2, asize);
	
    // Obtain pointers to the raw data:
    const double *input_from, *input_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Ratio, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        {
        	const double * err =  LTXC::Math::PowerRatioTodB(input_from,input_to,result_from);
        	if (err != NULL)
       			msgPowerRatio(*err,NO_SITES);
        }
    }
	return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_CONV::PowerRatioTodB (const FloatS3D& Ratio)
{
	UTL_TRACE_BIFS_SSITE();

	int asize = Ratio.GetSize(1)/* - Ratio.GetOffset(1) */;
	int asize2 = Ratio.GetSize(2)/* - Ratio.GetOffset(2) */;
	int asize3 = Ratio.GetSize(3)/* - Ratio.GetOffset(3) */;
	FloatS3D result(asize3, asize2, asize);
    // Obtain pointers to the raw data:
    const double *input_from, *input_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(Ratio, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        {
        	const double * err =  LTXC::Math::PowerRatioTodB(input_from,input_to,result_from);
        	if (err != NULL)
       			msgPowerRatio(*err,NO_SITES);
        }
    }
	return result;
}
#endif


FloatM UTL_CONV::PowerRatioTodB (const FloatM& Ratio)
{
	UTL_TRACE_BIFS_MSITE();

	const FloatM1D input(1,Ratio);
	FloatM1D result(1, 0.0);

	UTL_MT_Stack stack;
	stack.Push(input);
	stack.Push(result);
	UTL_MT_Execute (power_ratio_to_dB_m, stack);

	return result[0];
}


FloatM1D UTL_CONV::PowerRatioTodB (const FloatM1D& Ratio)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM1D result(Ratio.GetSize(), 0.0);

	UTL_MT_Stack stack;
	stack.Push(Ratio);
	stack.Push(result);
	UTL_MT_Execute (power_ratio_to_dB_m, stack);

	return result;
}

FloatM2D UTL_CONV::PowerRatioTodB (const FloatM2D& Ratio)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM2D result (Ratio.GetSize(2),
		         	 Ratio.GetSize(1), 0.0);

	UTL_MT_Stack stack;
	stack.Push(Ratio);
	stack.Push(result);
	UTL_MT_Execute(power_ratio_to_dB_m, stack);

	return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_CONV::PowerRatioTodB(const FloatM3D& Ratio)
{
	UTL_TRACE_BIFS_MSITE();
	
	FloatM3D result(
			Ratio.GetSize(3),
			Ratio.GetSize(2),
			Ratio.GetSize(1), 0.0);

	UTL_MT_Stack stack;
	stack.Push(Ratio);
	stack.Push(result);
	UTL_MT_Execute(power_ratio_to_dB_m, stack);
	
	return result;
}
#endif

double UTL_CONV::PowerRatioTodB(double Ratio)
{
	UTL_TRACE_BIFS_SSITE();
    double input = Ratio;
    double result = 0;
	const double * err =  LTXC::Math::PowerRatioTodB(&input,&input+1,&result);
	if (err != NULL)
		msgPowerRatio(*err,NO_SITES);
	return result;
}

//-------------------------------------
//  dBToPowerRatio
//-------------------------------------

FloatS UTL_CONV::dBToPowerRatio (const FloatS& dB)
{
	UTL_TRACE_BIFS_SSITE();
    double input = dB;
    double result;
	LTXC::Math::dBToPowerRatio(&input,&input+1,&result);
	return result; 
}


FloatS1D UTL_CONV::dBToPowerRatio (const FloatS1D& dB)
{
	UTL_TRACE_BIFS_SSITE();

	FloatS1D result(dB.GetSize()/* - dB.GetOffset() */);
	
    const double *input_from, *input_to;
    double       *result_from, *result_to;

    if (UTL_SV_Helpers::GetPointers(dB, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        	LTXC::Math::dBToPowerRatio(input_from,input_to,result_from);
    }   
	return result;
}

FloatS2D UTL_CONV::dBToPowerRatio (const FloatS2D& dB)
{
	UTL_TRACE_BIFS_SSITE();

	int asize = dB.GetSize(1)/* - dB.GetOffset(1) */;
	int asize2 = dB.GetSize(2)/* - dB.GetOffset(2) */;
	FloatS2D result(asize2, asize);
	
    // Obtain pointers to the raw data:
    const double *input_from, *input_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(dB, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        	LTXC::Math::dBToPowerRatio(input_from,input_to,result_from);
    }
	return result;
}

#ifdef ENABLE_3D
FloatS3D UTL_CONV::dBToPowerRatio (const FloatS3D& dB)
{
	UTL_TRACE_BIFS_SSITE();

	int asize = dB.GetSize(1)/* - dB.GetOffset(1) */;
	int asize2 = dB.GetSize(2)/* - dB.GetOffset(2) */;
	int asize3 = dB.GetSize(3)/* - dB.GetOffset(3) */;
	FloatS3D result(asize3, asize2, asize);
    // Obtain pointers to the raw data:
    const double *input_from, *input_to;
    double       *result_from, *result_to;
    if (UTL_SV_Helpers::GetPointers(dB, input_from, input_to))
    {
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
        	LTXC::Math::dBToPowerRatio(input_from,input_to,result_from);
    }
	return result;
}
#endif


FloatM UTL_CONV::dBToPowerRatio (const FloatM& dB)
{
	UTL_TRACE_BIFS_MSITE();
	
	const FloatM1D input(1,dB);
	FloatM1D result(1, 0.0);

	UTL_MT_Stack stack;
	stack.Push(input);
	stack.Push(result);
	UTL_MT_Execute (dB_to_power_ratio_m, stack);

	return result[0];
}


FloatM1D UTL_CONV::dBToPowerRatio (const FloatM1D& dB)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM1D result(dB.GetSize(), 0.0);

	UTL_MT_Stack stack;
	stack.Push(dB);
	stack.Push(result);
	UTL_MT_Execute (dB_to_power_ratio_m, stack);

	return result;
}

FloatM2D UTL_CONV::dBToPowerRatio (const FloatM2D& dB)
{
	UTL_TRACE_BIFS_MSITE();

	FloatM2D result (dB.GetSize(2),
			         dB.GetSize(1), 0.0);

	UTL_MT_Stack stack;
	stack.Push(dB);
	stack.Push(result);
	UTL_MT_Execute(dB_to_power_ratio_m, stack);

	return result;
}

#ifdef ENABLE_3D
FloatM3D UTL_CONV::dBToPowerRatio(const FloatM3D& dB)
{
	UTL_TRACE_BIFS_MSITE();
	
	FloatM3D result(
			dB.GetSize(3),
			dB.GetSize(2),
			dB.GetSize(1), 0.0);

	UTL_MT_Stack stack;
	stack.Push(dB);
	stack.Push(result);
	UTL_MT_Execute(dB_to_power_ratio_m, stack);
	
	return result;
}
#endif

double UTL_CONV::dBToPowerRatio(double dB)
{
	UTL_TRACE_BIFS_SSITE();
    double input = dB;
    double result;
	LTXC::Math::dBToPowerRatio(&input,&input+1,&result);
	return result;
}

bool static checkMaskBitsParams(unsigned int inArrSize,const UnsignedS& Mask,UnsignedS& MaskLen,
	const UnsignedS& Incr1, const UnsignedS& Start2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_ErrorValueList values;
    bool ret = true;
    
	if (MaskLen == 0)
    	MaskLen = 32;

	unsigned int bits = MaskLen*Incr1*Len;
	unsigned int lastIndex1 = bits/32;
	if (bits > 0 && bits%32 == 0)
		lastIndex1--;
	if (inArrSize == 0)
	{	
	    values.push_back( UTL_ErrorValueInfo("Input Array size", IntS(inArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    "UTL_CONV::MaskBits function - "
	    "Input Array size cannot be zero size", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
    if (MaskLen > 32)
    {	
	    values.push_back( UTL_ErrorValueInfo("MaskLen", MaskLen) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    "UTL_CONV::MaskBits function - "
	    "MaskLen cannot be more than 32", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
    }    
    if (Incr1 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr1", Incr1) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    "UTL_CONV::MaskBits function - "
	    "Incr1 must be greater of 0", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
    }    
    if (Len == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Len", Len) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    "UTL_CONV::MaskBits function - "
	    "Len must be greater of 0", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
    }    
	if (inArrSize <= lastIndex1)
	{	
		values.clear();
	    values.push_back( UTL_ErrorValueInfo("InArray size", UnsignedS(inArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex1)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    "UTL_CONV::MaskBits function - "
	    "The size of InArray is less or equal than calculated last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	return ret;
}



static unsigned int getArraySize (const UnsignedS& Mask, const UnsignedS& MaskLen,
		const UnsignedS& Start2,const UnsignedS& Incr2,const UnsignedS& Len)
{
	unsigned int arraySize = 0;
    if (Incr2 > 0)
    	arraySize = (Len-1)*Incr2 + Start2 + 1;
    else
    {	
    	unsigned int j = 1;
    	unsigned int nbit = 0;
    	for (unsigned int i = 0; i < MaskLen; i++, j <<=  1)
    	{
    		if (Mask & j) 
    			++nbit; 
    	}
    	unsigned int reqBits = Len * nbit;
    	if (reqBits > 32)
    	{
    		arraySize = reqBits/32;
    	}
    	++arraySize;
    	if (arraySize < Len)
    		arraySize = Len;
    }	
    return arraySize;

}


void UTL_CONV::MaskBits(const UnsignedS1D& InArray, const UnsignedS& Mask, const UnsignedS& MaskLen,
		const UnsignedS& Incr1, UnsignedS1DRef OutArray, const UnsignedS& Start2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_SSITE();
	unsigned int inputArraySize = InArray.GetSize()/* - InArray.GetOffset() */;
    UnsignedS MaskLen2(MaskLen);
    if (!checkMaskBitsParams(inputArraySize,Mask,MaskLen2,Incr1,Start2,Incr2,Len))
    {
        return;
    }
    int resultArraySize = getArraySize(Mask,MaskLen,Start2,Incr2,Len);
    if ( resultArraySize > OutArray.GetSize() )
        OutArray.Resize(resultArraySize,0,SV_CONTENT_LOSE);
    else
        OutArray = 0;

    const unsigned int *inputFrom, *inputTo;
    unsigned int       *outFrom, *outTo;
    if ( UTL_SV_Helpers::GetPointers(InArray, inputFrom, inputTo) && 
   	   UTL_SV_Helpers::GetPointers(OutArray, outFrom, outTo) )
   	{
    	LTXC::Math::MaskBits(inputFrom,outFrom,Mask,MaskLen2,Incr1,Start2,Incr2,Len);
   	}
}



static void mask_bits_m(UTL_MT_StackS &stack)
{
    const unsigned int *inputFrom, *inputTo;
	stack.PopConstUnsigned(inputFrom, inputTo);
    const UnsignedS Mask = stack.PopConstUnsignedS();
    UnsignedS MaskLen2 = stack.PopUnsignedS();
    const UnsignedS Incr1 = stack.PopConstUnsignedS();
    unsigned int  *outFrom, *outTo;
	stack.PopUnsigned(outFrom, outTo);
    const UnsignedS Start2 = stack.PopConstUnsignedS();
    const UnsignedS Incr2 = stack.PopConstUnsignedS();
    const UnsignedS Len = stack.PopConstUnsignedS();
	// Call the actual algorithm up_sample_s to do the real work.
	LTXC::Math::MaskBits(inputFrom,outFrom,Mask,MaskLen2,Incr1,Start2,Incr2,Len);
}

void UTL_CONV::MaskBits(const UnsignedM1D& InArray, const UnsignedS& Mask, const UnsignedS& MaskLen,
		const UnsignedS& Incr1, UnsignedM1DRef OutArray, const UnsignedS& Start2, const UnsignedS& Incr2, const UnsignedS& Len)
{
	UTL_TRACE_BIFS_MSITE();
	unsigned int inputArraySize = InArray.GetSize()/* - InArray.GetOffset() */;
    UnsignedS MaskLen2(MaskLen);
    if (!checkMaskBitsParams(inputArraySize,Mask,MaskLen2,Incr1,Start2,Incr2,Len))
    {
        return;
    }

    int resultArraySize = getArraySize(Mask,MaskLen,Start2,Incr2,Len);
    if ( resultArraySize > OutArray.GetSize() )
        OutArray.Resize(resultArraySize,0,SV_CONTENT_LOSE);
    else
        OutArray = 0;
    
    UTL_MT_Stack stack;
    stack.Push (InArray);
    stack.Push (Mask);
    stack.Push (MaskLen2);
    stack.Push (Incr1);
    stack.Push (OutArray);
    stack.Push (Start2);
    stack.Push (Incr2);
    stack.Push (Len);
	UTL_MT_Execute (mask_bits_m, stack);
}


//-------------------------------------
//  gather_1d
//-------------------------------------

template <class T> static bool checkGather1DParam(const T& Index,int columns,SITE site)
{
	bool ret = true;
	if (Index >= columns)
	{
		UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Index", Index) );
		values.push_back( UTL_ErrorValueInfo("Columns", IntS(columns)) );
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "UTL_CONV::Gather1D function - "
        "Index is greater or equal to the number of columns.", UTL_VOID,
        site, values, __FILE__, __LINE__);
		ret = false;
	}
	return ret;
}


/*
 * \brief gathers template class items from each row of 2 dim array on 'column' position  
 * \param dataBegin pointer to beginning of input array
 * \param dataEnd pointer to end of input array
 * \param resultBegin pointer to begin of retured array
 * \param columns number of columns in 2 dimensional array
*/
template <class T> void gather1D(const T* dataBegin, const T* dataEnd, T* resultBegin, int columns)
{
	for (; dataBegin < dataEnd; dataBegin += columns, ++resultBegin)
	{
		*resultBegin = *dataBegin;
	}
}


static void gather_1d_m_i (UTL_MT_StackS& stack)
{
	const int *input_from, *input_to;
    stack.PopConstInt(input_from, input_to);

	int *result_from, *result_to;
	stack.PopInt(result_from, result_to);

	const UnsignedS Index = stack.PopConstUnsignedS ();
	const IntS columns = stack.PopConstIntS ();

	gather1D(input_from + Index, input_to, result_from, columns);
}

static void gather_1d_m_ui (UTL_MT_StackS& stack)
{
	const unsigned int *input_from, *input_to;
    stack.PopConstUnsigned(input_from, input_to);

	unsigned int *result_from, *result_to;
	stack.PopUnsigned(result_from, result_to);

	const UnsignedS Index = stack.PopConstUnsignedS ();
	const IntS columns = stack.PopConstIntS ();

	gather1D(input_from + Index, input_to, result_from, columns);
}

static void gather_1d_m_fl (UTL_MT_StackS& stack)
{
	const double *input_from, *input_to;
    stack.PopConstFloat(input_from, input_to);

	double *result_from, *result_to;
	stack.PopFloat(result_from, result_to);

	const UnsignedS Index = stack.PopConstUnsignedS ();
	const IntS columns = stack.PopConstIntS ();

	gather1D(input_from + Index, input_to, result_from, columns);
}

static void gather_1d_m_b (UTL_MT_StackS& stack)
{
	const bool *input_from, *input_to;
    stack.PopConstBool(input_from, input_to);

	bool *result_from, *result_to;
	stack.PopBool(result_from, result_to);

	const UnsignedS Index = stack.PopConstUnsignedS ();
	const IntS columns = stack.PopConstIntS ();

	gather1D(input_from + Index, input_to, result_from, columns);
}

static void gather_1d_m_s (UTL_MT_StackS& stack)
{
    const StringS2D Array2D = stack.PopConstStringS2D();
	StringS1D result = stack.PopStringS1D();
	const UnsignedS Index = stack.PopConstUnsignedS ();
	const IntS columns = stack.PopConstIntS ();

	const StringS *input_from, *input_to;
    if (UTL_SV_Helpers::GetPointers(Array2D, input_from, input_to))
    {
		StringS *result_from, *result_to;
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
		{
			gather1D(input_from+Index, input_to, result_from, columns);
		}
    }   
}

IntS1D UTL_CONV::Gather1D(const IntS2D& Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_SSITE();

	int columns = Array2D.GetSize(1);
	IntS1D result(Array2D.GetSize(2));

	if (!checkGather1DParam(Index,columns,NO_SITES))
	{
		return IntS1D();
	}
    const int *input_from, *input_to;
    if (UTL_SV_Helpers::GetPointers(Array2D, input_from, input_to))
    {
		int       *result_from, *result_to;
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
		{
			gather1D(input_from + Index, input_to, result_from, columns);
		}
    }   
	return result;
}

UnsignedS1D UTL_CONV::Gather1D(const UnsignedS2D& Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_SSITE();

	int columns = Array2D.GetSize(1);
	UnsignedS1D result(Array2D.GetSize(2));

	if (!checkGather1DParam(Index,columns,NO_SITES))
	{
		return UnsignedS1D();
	}
    const unsigned int *input_from, *input_to;
    if (UTL_SV_Helpers::GetPointers(Array2D, input_from, input_to))
    {
		unsigned int *result_from, *result_to;
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
		{
			gather1D(input_from + Index, input_to, result_from, columns);
		}
    }   
	return result;
}

FloatS1D UTL_CONV::Gather1D(const FloatS2D& Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_SSITE();

	int columns = Array2D.GetSize(1);
	FloatS1D result(Array2D.GetSize(2));

	if (!checkGather1DParam(Index,columns,NO_SITES))
	{
		return FloatS1D();
	}
    const double *input_from, *input_to;
    if (UTL_SV_Helpers::GetPointers(Array2D, input_from, input_to))
    {
		double *result_from, *result_to;
        if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
		{
			gather1D(input_from + Index, input_to, result_from, columns);
		}
    }   
	return result;
}

BoolS1D UTL_CONV::Gather1D(const BoolS2D& Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_SSITE();

	int columns = Array2D.GetSize(1);
	if (!checkGather1DParam(Index,columns,NO_SITES))
	{
		return BoolS1D();
	}
	
	BoolS1D result(Array2D.GetSize(2));
    bool *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
    {
		const bool *input_from, *input_to;
		if (UTL_SV_Helpers::GetPointers(Array2D, input_from, input_to))
		{
			gather1D(input_from+Index, input_to, result_from, columns);
		}
    }   
	return result;
}

StringS1D UTL_CONV::Gather1D(const StringS2D& Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_SSITE();

	int columns = Array2D.GetSize(1);
	if (!checkGather1DParam(Index,columns,NO_SITES))
	{
		return StringS1D();
	}
	
	StringS1D result(Array2D.GetSize(2));
    StringS *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
    {
		const StringS *input_from, *input_to;
		if (UTL_SV_Helpers::GetPointers(Array2D, input_from, input_to))
		{
			gather1D(input_from+Index, input_to, result_from, columns);
		}
    }   
	return result;
}

IntM1D UTL_CONV::Gather1D(const IntM2D& Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_MSITE();
	const IntS columns = Array2D.GetSize(1);
	if (!checkGather1DParam(Index,columns,NO_SITES))
	{
		return IntM1D();
	}
	IntM1D result (Array2D.GetSize(2));

	UTL_MT_Stack stack;
	stack.Push(Array2D);
	stack.Push(result);
	stack.Push(Index);
	stack.Push(columns);
	UTL_MT_Execute(gather_1d_m_i, stack);

	return result;
}

UnsignedM1D UTL_CONV::Gather1D(const UnsignedM2D& Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_MSITE();
	const IntS columns = Array2D.GetSize(1);
	if (!checkGather1DParam(Index,columns,NO_SITES))
	{
		return UnsignedM1D();
	}
	UnsignedM1D result (Array2D.GetSize(2));

	UTL_MT_Stack stack;
	stack.Push(Array2D);
	stack.Push(result);
	stack.Push(Index);
	stack.Push(columns);
	UTL_MT_Execute(gather_1d_m_ui, stack);

	return result;
}

FloatM1D UTL_CONV::Gather1D(const FloatM2D& Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_MSITE();
	const IntS columns = Array2D.GetSize(1);
	if (!checkGather1DParam(Index,columns,NO_SITES))
	{
		return FloatM1D();
	}
	FloatM1D result (Array2D.GetSize(2));

	UTL_MT_Stack stack;
	stack.Push(Array2D);
	stack.Push(result);
	stack.Push(Index);
	stack.Push(columns);
	UTL_MT_Execute(gather_1d_m_fl, stack);

	return result;
}

BoolM1D UTL_CONV::Gather1D(const BoolM2D& Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_MSITE();
	const IntS columns = Array2D.GetSize(1);
	if (!checkGather1DParam(Index,columns,NO_SITES))
	{
		return BoolM1D();
	}
	BoolM1D result (Array2D.GetSize(2));

	UTL_MT_Stack stack;
	stack.Push(Array2D);
	stack.Push(result);
	stack.Push(Index);
	stack.Push(columns);
	UTL_MT_Execute(gather_1d_m_b, stack);

	return result;
}

StringM1D UTL_CONV::Gather1D(const StringM2D& Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_MSITE();
	const IntS columns = Array2D.GetSize(1);
	if (!checkGather1DParam(Index,columns,NO_SITES))
	{
		return StringM1D();
	}
	StringM1D result (Array2D.GetSize(2));

	UTL_MT_Stack stack;
	stack.Push(Array2D);
	stack.Push(result);
	stack.Push(Index);
	stack.Push(columns);
	UTL_MT_Execute(gather_1d_m_s, stack);

	return result;
}

//-------------------------------------
//  Scatter1D
//-------------------------------------

static bool msgScatter1D(unsigned int index, int array1dSize, 
						 int array2d1Size, int array2d2Size, SITE site)
{	
	bool ret = true;

	UTL_ErrorValueList  value_list;
	if (index >= (unsigned)array2d1Size)
	{
		IntS Index(index);
		value_list.push_back (UTL_ErrorValueInfo("Index", Index));
		value_list.push_back (UTL_ErrorValueInfo("Array2D first dim", IntS(array2d1Size)));
		ret = false;
		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, 
						 "UTL_CONV::Scatter1D function - "
						 "Index is out of bounds", 
						  UTL_VOID, site, value_list, __FILE__, __LINE__);	
	}

	if(array1dSize != array2d2Size ) {

		value_list.clear();
		value_list.push_back (UTL_ErrorValueInfo("Array1D dim", IntS(array1dSize)));
		value_list.push_back (UTL_ErrorValueInfo("Array2D second dim", IntS(array2d2Size)));

		UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, 
						 "UTL_CONV::Scatter1D function - "
						 "Array1D dim is not equal to the Array2D second dim\n", 
						  UTL_VOID, site, value_list, __FILE__, __LINE__);	
		ret = false;

	}

	return ret;
}

/**
* \brief scatters elements of the one-dimensional array into 
*  the two-dimensional array at a specified index for the
*  second dimension
* \param data2Begin pointer to beginning of two-dimensional 
*        input array
* \param data2End pointer to the end of two-dimensional input
*        array
* \param data1Begin pointer to beginning of one-dimensional 
*        input array
* \param columns second dimension of two-dimensional array

* \param index is an integer specifying the index to scatter
*        elements into
*         
*/

template <class T> void scatterAtIndex(T* data2Begin, T* data2End, const T* data1Begin, int columns)
{		
  for ( ; data2Begin < data2End; data2Begin += columns, ++data1Begin)
  {	
	  *data2Begin = *data1Begin;
  }	  
}

void UTL_CONV::Scatter1D(const IntS1D& Array1D, IntS2DRef Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_SSITE();

    int array1dSize = Array1D.GetSize();

	int array2d1Size = Array2D.GetSize(1);
	int array2d2Size = Array2D.GetSize(2);

	if (!msgScatter1D(Index, array1dSize, array2d1Size, array2d2Size, NO_SITES)){
		return;
	}

	const int *value_a1_from, *value_a1_to;
	int *value_a2_from, *value_a2_to;
    
    if ((UTL_SV_Helpers::GetPointers(Array1D, value_a1_from, value_a1_to)) &&
        (UTL_SV_Helpers::GetPointers(Array2D, value_a2_from, value_a2_to))){
        
		scatterAtIndex( value_a2_from+Index, value_a2_to, value_a1_from, array2d1Size );
	}
}

void UTL_CONV::Scatter1D(const UnsignedS1D& Array1D, UnsignedS2DRef Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_SSITE();

    int array1dSize = Array1D.GetSize();

	int array2d1Size = Array2D.GetSize(1);
	int array2d2Size = Array2D.GetSize(2);

	if (!msgScatter1D(Index, array1dSize, array2d1Size, array2d2Size, NO_SITES)){
		return;
	}

	const unsigned *value_a1_from, *value_a1_to;
	unsigned *value_a2_from, *value_a2_to;
    
    if ((UTL_SV_Helpers::GetPointers(Array1D, value_a1_from, value_a1_to)) &&
        (UTL_SV_Helpers::GetPointers(Array2D, value_a2_from, value_a2_to))){
        
		scatterAtIndex( value_a2_from+Index, value_a2_to, value_a1_from, array2d1Size );
	}
}

void UTL_CONV::Scatter1D(const FloatS1D& Array1D, FloatS2DRef Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_SSITE();

    int array1dSize = Array1D.GetSize();

	int array2d1Size = Array2D.GetSize(1);
	int array2d2Size = Array2D.GetSize(2);

	if (!msgScatter1D(Index, array1dSize, array2d1Size, array2d2Size, NO_SITES)){
		return;
	}

	const double *value_a1_from, *value_a1_to;
	double *value_a2_from, *value_a2_to;
    
    if ((UTL_SV_Helpers::GetPointers(Array1D, value_a1_from, value_a1_to)) &&
        (UTL_SV_Helpers::GetPointers(Array2D, value_a2_from, value_a2_to))){
        
		scatterAtIndex( value_a2_from+Index, value_a2_to, value_a1_from, array2d1Size );
	}
}

void UTL_CONV::Scatter1D(const BoolS1D& Array1D, BoolS2DRef Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_SSITE();

    int array1dSize = Array1D.GetSize();

	int array2d1Size = Array2D.GetSize(1);
	int array2d2Size = Array2D.GetSize(2);

	if (!msgScatter1D(Index, array1dSize, array2d1Size, array2d2Size, NO_SITES)){
		return;
	}

	const bool *value_a1_from, *value_a1_to;
	bool *value_a2_from, *value_a2_to;
    
    if ((UTL_SV_Helpers::GetPointers(Array1D, value_a1_from, value_a1_to)) &&
        (UTL_SV_Helpers::GetPointers(Array2D, value_a2_from, value_a2_to))){
        
		scatterAtIndex( value_a2_from+Index, value_a2_to, value_a1_from, array2d1Size );
	}
}

void UTL_CONV::Scatter1D(const StringS1D& Array1D, StringS2DRef Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_SSITE();

    int array1dSize = Array1D.GetSize();

	int array2d1Size = Array2D.GetSize(1);
	int array2d2Size = Array2D.GetSize(2);

	if (!msgScatter1D(Index, array1dSize, array2d1Size, array2d2Size, NO_SITES)){
		return;
	}

	const StringS *value_a1_from, *value_a1_to;
	StringS *value_a2_from, *value_a2_to;
    
    if ((UTL_SV_Helpers::GetPointers(Array1D, value_a1_from, value_a1_to)) &&
        (UTL_SV_Helpers::GetPointers(Array2D, value_a2_from, value_a2_to))){

        scatterAtIndex( value_a2_from+Index, value_a2_to, value_a1_from, array2d1Size );		
	}
}

static void scatterAtIndex_int (UTL_MT_StackS& stack)
{
	const int *value_a1_from, *value_a1_to;
	int *value_a2_from, *value_a2_to;	
    int array2d1Size;

	stack.PopConstInt (value_a1_from, value_a1_to);
	stack.PopInt (value_a2_from, value_a2_to);
	const unsigned int ind = stack.PopConstUnsignedS ();
	array2d1Size = stack.PopIntS();

	scatterAtIndex( value_a2_from + ind, value_a2_to, value_a1_from, array2d1Size );	
}

static void scatterAtIndex_unsigned (UTL_MT_StackS& stack)
{
	const unsigned *value_a1_from, *value_a1_to;
	unsigned *value_a2_from, *value_a2_to;	
    int array2d1Size;

	stack.PopConstUnsigned (value_a1_from, value_a1_to);
	stack.PopUnsigned (value_a2_from, value_a2_to);
	const unsigned int ind = stack.PopConstUnsignedS ();
	array2d1Size = stack.PopIntS();

	scatterAtIndex( value_a2_from + ind, value_a2_to, value_a1_from, array2d1Size );	
}

static void scatterAtIndex_float (UTL_MT_StackS& stack)
{
	const double *value_a1_from, *value_a1_to;
	double *value_a2_from, *value_a2_to;	
    int array2d1Size;

	stack.PopConstFloat (value_a1_from, value_a1_to);
	stack.PopFloat (value_a2_from, value_a2_to);
	const unsigned int ind = stack.PopConstUnsignedS ();
	array2d1Size = stack.PopIntS();

	scatterAtIndex( value_a2_from + ind, value_a2_to, value_a1_from, array2d1Size );	
}

static void scatterAtIndex_bool (UTL_MT_StackS& stack)
{
	const bool *value_a1_from, *value_a1_to;
	bool *value_a2_from, *value_a2_to;	
    int array2d1Size;

	stack.PopConstBool (value_a1_from, value_a1_to);
	stack.PopBool (value_a2_from, value_a2_to);
	const unsigned int ind = stack.PopConstUnsignedS ();
	array2d1Size = stack.PopIntS();

	scatterAtIndex( value_a2_from + ind, value_a2_to, value_a1_from, array2d1Size );	
}

static void scatterAtIndex_string (UTL_MT_StackS& stack)
{
	const StringS *value_a1_from, *value_a1_to;
	StringS *value_a2_from, *value_a2_to;	    

	const StringS1D &Array1D = stack.PopConstStringS1D();
	StringS2D &Array2D = stack.PopStringS2D();
	const unsigned int ind = stack.PopConstUnsignedS ();
	int array2d1Size = stack.PopIntS();

	if ((UTL_SV_Helpers::GetPointers(Array1D, value_a1_from, value_a1_to)) &&
        (UTL_SV_Helpers::GetPointers(Array2D, value_a2_from, value_a2_to))){

		scatterAtIndex( value_a2_from + ind, value_a2_to, value_a1_from, array2d1Size );
	}
}



void UTL_CONV::Scatter1D(const IntM1D& Array1D, IntM2DRef Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_MSITE();

    int array1dSize = Array1D.GetSize();
	int array2d1Size = Array2D.GetSize(1);
	int array2d2Size = Array2D.GetSize(2);
	

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (!msgScatter1D(Index, array1dSize, array2d1Size, array2d2Size, *si1)){
			return;
		}			
	}

	IntM dim1(array2d1Size);

	UTL_MT_Stack stack;
	stack.Push (Array1D);
	stack.Push (Array2D);
	stack.Push (Index);
	stack.Push (dim1);
	UTL_MT_Execute (scatterAtIndex_int, stack);        	
}

void UTL_CONV::Scatter1D(const UnsignedM1D& Array1D, UnsignedM2DRef Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_MSITE();

    int array1dSize = Array1D.GetSize();
	int array2d1Size = Array2D.GetSize(1);
	int array2d2Size = Array2D.GetSize(2);
	

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (!msgScatter1D(Index, array1dSize, array2d1Size, array2d2Size, *si1)){
			return;
		}			
	}

	IntM dim1(array2d1Size);

	UTL_MT_Stack stack;
	stack.Push (Array1D);
	stack.Push (Array2D);
	stack.Push (Index);
	stack.Push (dim1);
	UTL_MT_Execute (scatterAtIndex_unsigned, stack);        	
}

void UTL_CONV::Scatter1D(const FloatM1D& Array1D, FloatM2DRef Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_MSITE();

    int array1dSize = Array1D.GetSize();
	int array2d1Size = Array2D.GetSize(1);
	int array2d2Size = Array2D.GetSize(2);
	

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (!msgScatter1D(Index, array1dSize, array2d1Size, array2d2Size, *si1)){
			return;
		}			
	}

	IntM dim1(array2d1Size);

	UTL_MT_Stack stack;
	stack.Push (Array1D);
	stack.Push (Array2D);
	stack.Push (Index);
	stack.Push (dim1);
	UTL_MT_Execute (scatterAtIndex_float, stack);        	
}

void UTL_CONV::Scatter1D(const BoolM1D& Array1D, BoolM2DRef Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_MSITE();

    int array1dSize = Array1D.GetSize();
	int array2d1Size = Array2D.GetSize(1);
	int array2d2Size = Array2D.GetSize(2);
	

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (!msgScatter1D(Index, array1dSize, array2d1Size, array2d2Size, *si1)){
			return;
		}			
	}

	IntM dim1(array2d1Size);

	UTL_MT_Stack stack;
	stack.Push (Array1D);
	stack.Push (Array2D);
	stack.Push (Index);
	stack.Push (dim1);
	UTL_MT_Execute (scatterAtIndex_bool, stack);        	
}

void UTL_CONV::Scatter1D(const StringM1D& Array1D, StringM2DRef Array2D, const UnsignedS& Index)
{
	UTL_TRACE_BIFS_MSITE();

    int array1dSize = Array1D.GetSize();
	int array2d1Size = Array2D.GetSize(1);
	int array2d2Size = Array2D.GetSize(2);
	

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	{
		if (!msgScatter1D(Index, array1dSize, array2d1Size, array2d2Size, *si1)){
			return;
		}			
	}

	IntM dim1(array2d1Size);

	UTL_MT_Stack stack;
	stack.Push (Array1D);
	stack.Push (Array2D);
	stack.Push (Index);
	stack.Push (dim1);
	UTL_MT_Execute (scatterAtIndex_string, stack);        	
}


