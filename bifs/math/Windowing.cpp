// ****************************** Unison ***************************************
// Windowing.cpp
// Source for wave form generation math functions
// ****************************** Unison ***************************************

#include "Unison.h"
#include <MtStack.h>         // This picks up Unison.h
#include "vector"
#include "UnisonErrors.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include <math.h>
#include "internal/Math.h"
#include <complex>

using namespace std;


// Checks the parameter NumberOfSamples. If it is less than 1, returns false 
// and prints error message
static bool checkWindowParam(const UnsignedS& NumberOfSamples, SITE site, const std::string& strSource)
{
	if (NumberOfSamples < 1)
	{
		const string strErr = strSource + " function - NumberOfSamples is less than 1.";
		UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("NumberOfSamples", NumberOfSamples) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, strErr.c_str(),
		UTL_VOID, site, values, __FILE__, __LINE__);
		return false;
	}
	return true;
}

// calculates the BartlettWindow function for NumberOfSamples points
// for single-site
FloatS1D UTL_MATH::BartlettWindow(const UnsignedS& NumberOfSamples)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

	if (!checkWindowParam(NumberOfSamples, NO_SITES, string("UTL_MATH::BartlettWindow")))
	{
		return FloatS1D();
	}

	FloatS1D result(NumberOfSamples);

	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		LTXC::Math::Windowing(LTXC::Math::BARTLETT, result_from, NumberOfSamples);
	}
	return result;
}

// calculates the BlackmanWindow function for NumberOfSamples points
// for single-site
FloatS1D UTL_MATH::BlackmanWindow(const UnsignedS& NumberOfSamples)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

	if (!checkWindowParam(NumberOfSamples, NO_SITES, string("UTL_MATH::BlackmanWindow")))
	{
		return FloatS1D();
	}

	FloatS1D result(NumberOfSamples);

	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		LTXC::Math::Windowing(LTXC::Math::BLACKMAN, result_from, NumberOfSamples);
	}
	return result;
}

// calculates the BlackmanHarrisWindow function for NumberOfSamples points
// for single-site
FloatS1D UTL_MATH::BlackmanHarrisWindow(const UnsignedS& NumberOfSamples)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

	if (!checkWindowParam(NumberOfSamples, NO_SITES, string("UTL_MATH::BlackmanHarrisWindow")))
	{
		return FloatS1D();
	}

	FloatS1D result(NumberOfSamples);

	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		LTXC::Math::Windowing(LTXC::Math::BLACKMANHARRIS, result_from, NumberOfSamples);
	}
	return result;
}

// calculates the HammingWindow function for NumberOfSamples points
// for single-site
FloatS1D UTL_MATH::HammingWindow(const UnsignedS& NumberOfSamples)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

	if (!checkWindowParam(NumberOfSamples, NO_SITES, string("UTL_MATH::HammingWindow")))
	{
		return FloatS1D();
	}

	FloatS1D result(NumberOfSamples);

	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		LTXC::Math::Windowing(LTXC::Math::HAMMING, result_from, NumberOfSamples);
	}
	return result;
}

// calculates the HanningWindow function for NumberOfSamples points
// for single-site
FloatS1D UTL_MATH::HannWindow(const UnsignedS& NumberOfSamples)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

	if (!checkWindowParam(NumberOfSamples, NO_SITES, string("UTL_MATH::HannWindow")))
	{
		return FloatS1D();
	}

	FloatS1D result(NumberOfSamples);

	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		LTXC::Math::Windowing(LTXC::Math::HANNING, result_from, NumberOfSamples);
	}
	return result;
}

// calculates the Blackman3TermWindow function for NumberOfSamples points
// for single-site
FloatS1D UTL_MATH::Blackman3TermWindow(const UnsignedS& NumberOfSamples)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

	if (!checkWindowParam(NumberOfSamples, NO_SITES, string("UTL_MATH::Blackman3TermWindow")))
	{
		return FloatS1D();
	}

	FloatS1D result(NumberOfSamples);

	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		LTXC::Math::Windowing(LTXC::Math::BLACKMAN3TERM, result_from, NumberOfSamples);
	}
	return result;
}


// calculates the RosenfeldWindow function for NumberOfSamples points
// for single-site
FloatS1D UTL_MATH::RosenfeldWindow(const UnsignedS& NumberOfSamples)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

	if (!checkWindowParam(NumberOfSamples, NO_SITES, string("UTL_MATH::RosenfeldWindow")))
	{
		return FloatS1D();
	}

	FloatS1D result(NumberOfSamples);

	double *result_from, *result_to;
	if (UTL_SV_Helpers::GetPointers(result, result_from, result_to))
	{
		LTXC::Math::Windowing(LTXC::Math::ROSENFELD, result_from, NumberOfSamples);
	}
	return result;
}

