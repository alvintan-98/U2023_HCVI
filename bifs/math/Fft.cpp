#include "Unison.h"
#include <MtStack.h>
#include "UTL_TracerExtensions.h"
#include "Profiler/ProfilerTimer.hxx"
#include "cosmos/math/Math.h"
#include "vector"
#include "UnisonErrors.h"

static bool checkComplexInputParams(unsigned int arrSize, string report) // SPR_165231
{
	if (arrSize < 2)
    {
        UTL_ErrorValueList values;
        report = "UTL_MATH::" + report + " function - InputArray size must be not less than 2";
        values.push_back( UTL_ErrorValueInfo("InputArray",(UnsignedS)arrSize));
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, report.c_str(), UTL_VOID, NO_SITES, values, __FILE__, __LINE__);
        return false;
    }
    return true;
}

//-----------------------------------------------------------------------------
//
// Performs an FFT or an inverse FFT (depending on the function specified).
// 
//-----------------------------------------------------------------------------

template <class T>
static void DoAlgorithm(const FloatS1D &array, FloatS1D &result, void (*function)(const T *, T *, unsigned int))
{
	// Get the pointers to the raw data.

	const T *arrayBegin, *arrayEnd;
	T *resultBegin, *resultEnd;

	if (UTL_SV_Helpers::GetPointers(result, (double *&)resultBegin, (double *&)resultEnd) &&
		UTL_SV_Helpers::GetPointers(array, (const double *&)arrayBegin, (const double *&)arrayEnd))
	{
		// Call the actual algorithm to do the real work.

		unsigned int size = arrayEnd - arrayBegin;
		(function)(arrayBegin, resultBegin, size);
	}
}


//-----------------------------------------------------------------------------
//
// Performs a multi-site FFT or inverse complex FFT (depending on the
// function specified).
// 
//-----------------------------------------------------------------------------

static void DoMultiSite(const FloatM1D &array, FloatM1D &result, void (*function)(UTL_MT_StackS &))
{
	// Create an argument stack, and push the input and return parameters.

	UTL_MT_Stack stack;
	stack.Push(array);
	stack.Push(result);
	UTL_MT_Execute(function, stack);
}


//-----------------------------------------------------------------------------
//
// Single site complex FFT routine.
//
//-----------------------------------------------------------------------------

template <class T>
static void DoOneSite(UTL_MT_StackS &stack, void (*function)(const T *, T *, unsigned int))
{
	// Pop the arguments off the stack.

	const T *arrayBegin, *arrayEnd;
	T *resultBegin, *resultEnd;

	if (stack.PopConstFloat((const double *&)arrayBegin, (const double *&)arrayEnd) &&
		stack.PopFloat((double *&)resultBegin, (double *&)resultEnd))
	{
		// Call the actual algorithm to do the real work.

		unsigned int size = arrayEnd - arrayBegin;
		(function)(arrayBegin, resultBegin, size);
	}
}


//-----------------------------------------------------------------------------
//
// Single site complex FFT routine.
//
//-----------------------------------------------------------------------------

static void SingleSiteComplexFft(UTL_MT_StackS &stack)
{
	DoOneSite(stack, (void (*)(const std::complex<double> *, std::complex<double> *, unsigned int))LTXC::Cosmos::Math::ScaledFft);
}


//-----------------------------------------------------------------------------
//
// Single site inverse complex FFT routine.
//
//-----------------------------------------------------------------------------

static void SingleSiteInverseComplexFft(UTL_MT_StackS &stack)
{
	DoOneSite(stack, (void (*)(const std::complex<double> *, std::complex<double> *, unsigned int))LTXC::Cosmos::Math::InverseFft);
}


//-----------------------------------------------------------------------------
//
// Single site ComplexPower FFT routine.
//
//-----------------------------------------------------------------------------

static void SingleSiteFftComplexPower(UTL_MT_StackS &stack)
{
	DoOneSite(stack, (void (*)(const double *, double *, unsigned int))LTXC::Cosmos::Math::FftComplexPower);
}

//-----------------------------------------------------------------------------
//
// Single site real FFT routine.
//
//-----------------------------------------------------------------------------

static void SingleSiteRealFft(UTL_MT_StackS &stack)
{
	DoOneSite(stack, (void (*)(const double *, double *, unsigned int))LTXC::Cosmos::Math::ScaledFft);
}


//-----------------------------------------------------------------------------
//
// Single site real inverse FFT routine.
//
//-----------------------------------------------------------------------------

static void SingleSiteInverseRealFft(UTL_MT_StackS &stack)
{
	DoOneSite(stack, (void (*)(const double *, double *, unsigned int))LTXC::Cosmos::Math::InverseFft);
}


//-----------------------------------------------------------------------------
//
// Single site magnitude FFT routine.
//
//-----------------------------------------------------------------------------

static void SingleSiteFftMagnitude(UTL_MT_StackS &stack)
{
	DoOneSite(stack, LTXC::Cosmos::Math::FftMagnitude);
}


//-----------------------------------------------------------------------------
//
// Single site power FFT routine.
//
//-----------------------------------------------------------------------------

static void SingleSiteFftPower(UTL_MT_StackS &stack)
{
	DoOneSite(stack, (void (*)(const double *, double *, unsigned int))LTXC::Cosmos::Math::FftPower);
}


//-----------------------------------------------------------------------------
//
// Complex FFT BIF.
// 
//-----------------------------------------------------------------------------

FloatS1D UTL::UTL_MATH::ComplexFFT(const FloatS1D &array)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	unsigned int arrSize = array.GetSize();
	if (!checkComplexInputParams(arrSize, "ComplexFFT")) // SPR_165231
	        return FloatS1D(0);
	FloatS1D result(arrSize);
	DoAlgorithm(array, result, (void (*)(const std::complex<double> *, std::complex<double> *, unsigned int))LTXC::Cosmos::Math::ScaledFft);
	return result;
}


//-----------------------------------------------------------------------------
//
// Multi-site complex FFT BIF.
// 
//-----------------------------------------------------------------------------

FloatM1D UTL::UTL_MATH::ComplexFFT(const FloatM1D &array)
{
	UTL_TRACE_BIFS_MSITE(); 

	unsigned int arrSize = array.GetSize();
	if (!checkComplexInputParams(arrSize, "ComplexFFT")) // SPR_165231
	        return FloatS1D(0);
	FloatM1D result(arrSize);
	DoMultiSite(array, result, SingleSiteComplexFft);
	return result;
}


//-----------------------------------------------------------------------------
//
// Inverse complex FFT BIF.
// 
//-----------------------------------------------------------------------------

FloatS1D UTL::UTL_MATH::InverseComplexFFT(const FloatS1D &array)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	unsigned int arrSize = array.GetSize();
	if (!checkComplexInputParams(arrSize, "InverseComplexFFT")) // SPR_165231
	        return FloatS1D(0);
	FloatS1D result(arrSize);
	DoAlgorithm(array, result, (void (*)(const std::complex<double> *, std::complex<double> *, unsigned int))LTXC::Cosmos::Math::InverseFft);
	return result;
}


//-----------------------------------------------------------------------------
//
// Multi-site inverse complex FFT BIF.
// 
//-----------------------------------------------------------------------------

FloatM1D UTL::UTL_MATH::InverseComplexFFT(const FloatM1D &array)
{
	UTL_TRACE_BIFS_MSITE(); 

	unsigned int arrSize = array.GetSize();
	if (!checkComplexInputParams(arrSize, "InverseComplexFFT")) // SPR_165231
	        return FloatS1D(0);
	FloatM1D result(arrSize);
	DoMultiSite(array, result, SingleSiteInverseComplexFft);
	return result;
}


//-----------------------------------------------------------------------------
//
// Real FFT BIF.
// 
//-----------------------------------------------------------------------------

FloatS1D UTL::UTL_MATH::FFT(const FloatS1D &array)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	FloatS1D result(array.GetSize());
	DoAlgorithm(array, result, (void (*)(const double *, double *, unsigned int))LTXC::Cosmos::Math::ScaledFft);
	return result;
}


//-----------------------------------------------------------------------------
//
// Multi-site real FFT BIF.
// 
//-----------------------------------------------------------------------------

FloatM1D UTL::UTL_MATH::FFT(const FloatM1D &array)
{
	UTL_TRACE_BIFS_MSITE(); 

	FloatM1D result(array.GetSize());
	DoMultiSite(array, result, SingleSiteRealFft);
	return result;
}


//-----------------------------------------------------------------------------
//
// Real inverse FFT BIF.
// 
//-----------------------------------------------------------------------------

FloatS1D UTL::UTL_MATH::InverseFFT(const FloatS1D &array)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	FloatS1D result(array.GetSize());
	DoAlgorithm(array, result, (void (*)(const double *, double *, unsigned int))LTXC::Cosmos::Math::InverseFft);
	return result;
}


//-----------------------------------------------------------------------------
//
// Multi-site real inverse FFT BIF.
// 
//-----------------------------------------------------------------------------

FloatM1D UTL::UTL_MATH::InverseFFT(const FloatM1D &array)
{
	UTL_TRACE_BIFS_MSITE(); 

	FloatM1D result(array.GetSize());
	DoMultiSite(array, result, SingleSiteInverseRealFft);
	return result;
}


//-----------------------------------------------------------------------------
//
// Magnitude FFT BIF.
// 
//-----------------------------------------------------------------------------

FloatS1D UTL::UTL_MATH::MagFFT(const FloatS1D &array)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	FloatS1D result(array.GetSize()/2 + 1);
	DoAlgorithm(array, result, LTXC::Cosmos::Math::FftMagnitude);
	return result;
}


//-----------------------------------------------------------------------------
//
// Multi-site magnitude FFT BIF.
// 
//-----------------------------------------------------------------------------

FloatM1D UTL::UTL_MATH::MagFFT(const FloatM1D &array)
{
	UTL_TRACE_BIFS_MSITE(); 

	FloatM1D result(array.GetSize()/2 + 1);
	DoMultiSite(array, result, SingleSiteFftMagnitude);
	return result;
}


//-----------------------------------------------------------------------------
//
// Power FFT BIF.
// 
//-----------------------------------------------------------------------------

FloatS1D UTL::UTL_MATH::PowerFFT(const FloatS1D &array)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	FloatS1D result(array.GetSize()/2 + 1);
	DoAlgorithm(array, result, (void (*)(const double *, double *, unsigned int))LTXC::Cosmos::Math::FftPower);
	return result;
}

//-----------------------------------------------------------------------------
//
// ComplexPower FFT BIF.
// 
//-----------------------------------------------------------------------------

FloatS1D UTL::UTL_MATH::ComplexPowerFFT(const FloatS1D &array)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	unsigned int arrSize = array.GetSize();
	if (!checkComplexInputParams(arrSize, "ComplexPowerFFT")) // SPR_165231
	        return FloatS1D(0);
	FloatS1D result(arrSize/2);
	DoAlgorithm(array, result, (void (*)(const double *, double *, unsigned int))LTXC::Cosmos::Math::FftComplexPower);
	return result;
}

//-----------------------------------------------------------------------------
//
// Multi-site power FFT BIF.
// 
//-----------------------------------------------------------------------------

FloatM1D UTL::UTL_MATH::PowerFFT(const FloatM1D &array)
{
	UTL_TRACE_BIFS_MSITE(); 

	FloatM1D result(array.GetSize()/2 + 1);
	DoMultiSite(array, result, SingleSiteFftPower);
	return result;
}


//-----------------------------------------------------------------------------
//
// Multi-site ComplexPower FFT BIF.
// 
//-----------------------------------------------------------------------------

FloatM1D UTL::UTL_MATH::ComplexPowerFFT(const FloatM1D &array)
{
	UTL_TRACE_BIFS_MSITE(); 

	unsigned int arrSize = array.GetSize();
	if (!checkComplexInputParams(arrSize, "ComplexPowerFFT")) // SPR_165231
	        return FloatS1D(0);
	FloatM1D result(arrSize/2);
	DoMultiSite(array, result, SingleSiteFftComplexPower);
	return result;
}


//-----------------------------------------------------------------------------
//
// DFT harmonics BIF. SignalFrequency and SamplingFrequency are UnsignedS/M type
// 
//-----------------------------------------------------------------------------

FloatS1D UTL::UTL_MATH::DFTHarmonics(const FloatS1D &Array, const UnsignedS &SignalFrequency, const UnsignedS &SamplingFrequency, const UnsignedS &NumHarmonics)
{
	return UTL::UTL_MATH::DFTHarmonics(Array, (FloatS&)SignalFrequency, (FloatS&)SamplingFrequency, NumHarmonics);
}

FloatS1D UTL::UTL_MATH::DFTHarmonics(const FloatS1D &Array, const UnsignedS &SignalFrequency, const UnsignedS &SamplingFrequency, const UnsignedS &NumHarmonics,
									 FloatSRef SignalRms,FloatSRef NonHarmonicRms, FloatSRef DcVoltage)
{
	return UTL::UTL_MATH::DFTHarmonics(Array, (FloatS&)SignalFrequency, (FloatS&)SamplingFrequency, NumHarmonics, SignalRms, NonHarmonicRms, DcVoltage);
}

FloatM1D UTL::UTL_MATH::DFTHarmonics(const FloatM1D &Array, const UnsignedM &SignalFrequency, const UnsignedM &SamplingFrequency, const UnsignedS &NumHarmonics)
{
	FloatM SignalFrequencyFl (SignalFrequency);
	FloatM SamplingFrequencyFl (SamplingFrequency);
	return UTL::UTL_MATH::DFTHarmonics(Array, SignalFrequencyFl, SamplingFrequencyFl, NumHarmonics);
}

FloatM1D UTL::UTL_MATH::DFTHarmonics(const FloatM1D &Array, const UnsignedM &SignalFrequency, const UnsignedM &SamplingFrequency, const UnsignedS &NumHarmonics,
									 FloatMRef SignalRms, FloatMRef NonHarmonicRms, FloatMRef DcVoltage)
{
	FloatM SignalFrequencyFl (SignalFrequency);
	FloatM SamplingFrequencyFl (SamplingFrequency);
	return UTL::UTL_MATH::DFTHarmonics(Array, SignalFrequencyFl, SamplingFrequencyFl, NumHarmonics, SignalRms, NonHarmonicRms, DcVoltage);
}


//-----------------------------------------------------------------------------
//
// DFT harmonics BIF.
// 
//-----------------------------------------------------------------------------

FloatS1D UTL::UTL_MATH::DFTHarmonics(const FloatS1D &Array, const FloatS &SignalFrequency, const FloatS &SamplingFrequency, const IntS &NumHarmonics)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	if (NumHarmonics < 0)
	{
		UTL_ErrorValueList values;

		values.push_back(UTL_ErrorValueInfo("NumHarmonics", NumHarmonics));
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"NumHarmonics must not be negative",
						UTL_VOID, NO_SITES, values, __FILE__, __LINE__);

		return FloatS1D(0);
	}

	UnsignedS numHarmonics = NumHarmonics;
	return UTL::UTL_MATH::DFTHarmonics(Array, SignalFrequency, SamplingFrequency, numHarmonics);
}


//-----------------------------------------------------------------------------
//
// DFT harmonics BIF.
// 
//-----------------------------------------------------------------------------

FloatS1D UTL::UTL_MATH::DFTHarmonics(const FloatS1D &Array, const FloatS &SignalFrequency, const FloatS &SamplingFrequency, const UnsignedS &NumHarmonics)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	FloatS1D result(3+NumHarmonics*3);
	const double *arrayBegin, *arrayEnd;
	double *resultBegin, *resultEnd;

	if (UTL_SV_Helpers::GetPointers(result, (double *&)resultBegin, (double *&)resultEnd) &&
		UTL_SV_Helpers::GetPointers(Array, (const double *&)arrayBegin, (const double *&)arrayEnd))
	{
		unsigned int size = arrayEnd - arrayBegin;
		double cycles = size * (double)SignalFrequency / (double)SamplingFrequency;
		unsigned int bin = (unsigned int)(cycles+0.5);

		LTXC::Cosmos::Math::DftHarmonics(arrayBegin, size, bin, NumHarmonics, resultBegin[0], resultBegin[1], resultBegin[2], resultBegin+3);
	}

	return result;
}


//-----------------------------------------------------------------------------
//
// DFT harmonics BIF.
// 
//-----------------------------------------------------------------------------

FloatS1D UTL::UTL_MATH::DFTHarmonics(const FloatS1D &Array, const FloatS &SignalFrequency, const FloatS &SamplingFrequency, const IntS &NumHarmonics,
									 FloatSRef SignalRms, FloatSRef NonHarmonicRms, FloatSRef DcVoltage)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	if (NumHarmonics < 0)
	{
		UTL_ErrorValueList values;

		values.push_back(UTL_ErrorValueInfo("NumHarmonics", NumHarmonics));
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"NumHarmonics must not be negative",
						UTL_VOID, NO_SITES, values, __FILE__, __LINE__);

		return FloatS1D(0);
	}

	UnsignedS numHarmonics = NumHarmonics;
	return UTL::UTL_MATH::DFTHarmonics(Array, SignalFrequency, SamplingFrequency, numHarmonics, SignalRms, NonHarmonicRms, DcVoltage);
}


//-----------------------------------------------------------------------------
//
// DFT harmonics BIF.
// 
//-----------------------------------------------------------------------------

FloatS1D UTL::UTL_MATH::DFTHarmonics(const FloatS1D &Array, const FloatS &SignalFrequency, const FloatS &SamplingFrequency, const UnsignedS &NumHarmonics,
									 FloatSRef SignalRms, FloatSRef NonHarmonicRms, FloatSRef DcVoltage)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	FloatS1D result(NumHarmonics*3);
	const double *arrayBegin, *arrayEnd;
	double *resultBegin, *resultEnd;

	if ((UTL_SV_Helpers::GetPointers(Array, (const double *&)arrayBegin, (const double *&)arrayEnd) &&
		(NumHarmonics == 0)) || (UTL_SV_Helpers::GetPointers(result, (double *&)resultBegin, (double *&)resultEnd)))
	{
		unsigned int size = arrayEnd - arrayBegin;
		double cycles = size * (double)SignalFrequency / (double)SamplingFrequency;
		unsigned int bin = (unsigned int)(cycles+0.5);

		double signalRms, nonHarmonicRms, dcVoltage;
		LTXC::Cosmos::Math::DftHarmonics(arrayBegin, size, bin, NumHarmonics, signalRms, nonHarmonicRms, dcVoltage, resultBegin);

		SignalRms      = signalRms;
		NonHarmonicRms = nonHarmonicRms;
		DcVoltage      = dcVoltage;
	}

	return result;
}


//-----------------------------------------------------------------------------
//
// Multi-site DFT harmonics BIF.
// 
//-----------------------------------------------------------------------------

FloatM1D UTL::UTL_MATH::DFTHarmonics(const FloatM1D &Array, const FloatM &SignalFrequency, const FloatM &SamplingFrequency, const IntS &NumHarmonics)
{
	UTL_TRACE_BIFS_MSITE(); 

	if (NumHarmonics < 0)
	{
		UTL_ErrorValueList values;

		values.push_back(UTL_ErrorValueInfo("NumHarmonics", NumHarmonics));
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"NumHarmonics must not be negative",
						UTL_VOID, NO_SITES, values, __FILE__, __LINE__);

		return FloatS1D(0);
	}

	UnsignedS numHarmonics = NumHarmonics;
	return UTL::UTL_MATH::DFTHarmonics(Array, SignalFrequency, SamplingFrequency, numHarmonics);
}


//-----------------------------------------------------------------------------
//
// Single site DFTHarmonics.
//
//-----------------------------------------------------------------------------

static void SingleSiteDFTHarmonics(UTL_MT_StackS &stack)
{
	// Pop the argurments off the stack.

	const double *arrayBegin, *arrayEnd;
	double *resultBegin, *resultEnd;

	if (stack.PopConstFloat(arrayBegin, arrayEnd))
	{
		const FloatS SignalFrequency   = stack.PopConstFloatS();
		const FloatS SamplingFrequency = stack.PopConstFloatS();
		const UnsignedS NumHarmonics   = stack.PopConstUnsignedS();
		stack.PopFloat((double *&)resultBegin, (double *&)resultEnd);

		// Call the real method.

		unsigned int size = arrayEnd - arrayBegin;
		double cycles = size * (double)SignalFrequency / (double)SamplingFrequency;
		unsigned int bin = (unsigned int)(cycles+0.5);

		LTXC::Cosmos::Math::DftHarmonics(arrayBegin, size, bin, NumHarmonics, resultBegin[0], resultBegin[1], resultBegin[2], resultBegin+3);
	}
}


//-----------------------------------------------------------------------------
//
// Multi-site DFT harmonics BIF.
//
//-----------------------------------------------------------------------------

FloatM1D UTL::UTL_MATH::DFTHarmonics(const FloatM1D &Array, const FloatM &SignalFrequency, const FloatM &SamplingFrequency, const UnsignedS &NumHarmonics)
{
	UTL_TRACE_BIFS_MSITE(); 

	FloatM1D result(3+NumHarmonics*3);

	// Create an argument stack, and push the input and return parameters.

	UTL_MT_Stack stack;
	stack.Push(Array);
	stack.Push(SignalFrequency);
	stack.Push(SamplingFrequency);
	stack.Push(NumHarmonics);
	stack.Push(result);

	UTL_MT_Execute(SingleSiteDFTHarmonics, stack);

	return result;
}


//-----------------------------------------------------------------------------
//
// Multi-site DFT harmonics BIF.
// 
//-----------------------------------------------------------------------------

FloatM1D UTL::UTL_MATH::DFTHarmonics(const FloatM1D &Array, const FloatM &SignalFrequency, const FloatM &SamplingFrequency, const IntS &NumHarmonics,
									 FloatMRef SignalRms, FloatMRef NonHarmonicRms, FloatMRef DcVoltage)
{
	UTL_TRACE_BIFS_MSITE(); 

	if (NumHarmonics < 0)
	{
		UTL_ErrorValueList values;

		values.push_back(UTL_ErrorValueInfo("NumHarmonics", NumHarmonics));
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"NumHarmonics must not be negative",
						UTL_VOID, NO_SITES, values, __FILE__, __LINE__);

		return FloatS1D(0);
	}

	UnsignedS numHarmonics = NumHarmonics;
	return UTL::UTL_MATH::DFTHarmonics(Array, SignalFrequency, SamplingFrequency, numHarmonics, SignalRms, NonHarmonicRms, DcVoltage);
}


//-----------------------------------------------------------------------------
//
// Single site DFTHarmonics with separate return values.
//
//-----------------------------------------------------------------------------

static void SingleSiteDFTHarmonics2(UTL_MT_StackS &stack)
{
	// Pop the argurments off the stack.

	const double *arrayBegin, *arrayEnd;
	double *resultBegin, *resultEnd;

	if (stack.PopConstFloat(arrayBegin, arrayEnd))
	{
		const FloatS SignalFrequency   = stack.PopConstFloatS();
		const FloatS SamplingFrequency = stack.PopConstFloatS();
		const UnsignedS NumHarmonics   = stack.PopConstUnsignedS();
		FloatS &SignalRms        = stack.PopFloatS();
		FloatS &NonHarmonicRms   = stack.PopFloatS();
		FloatS &DcVoltage        = stack.PopFloatS();
		stack.PopFloat((double *&)resultBegin, (double *&)resultEnd);

		// Call the real method.

		unsigned int size = arrayEnd - arrayBegin;
		double cycles = size * (double)SignalFrequency / (double)SamplingFrequency;
		unsigned int bin = (unsigned int)(cycles+0.5);

		double signalRms, nonHarmonicRms, dcVoltage;

		LTXC::Cosmos::Math::DftHarmonics(arrayBegin, size, bin, NumHarmonics, signalRms, nonHarmonicRms, dcVoltage, resultBegin);

		SignalRms      = signalRms;
		NonHarmonicRms = nonHarmonicRms;
		DcVoltage      = dcVoltage;
	}
}


//-----------------------------------------------------------------------------
//
// Multi-site DFT harmonics BIF.
// 
//-----------------------------------------------------------------------------

FloatM1D UTL::UTL_MATH::DFTHarmonics(const FloatM1D &Array, const FloatM &SignalFrequency, const FloatM &SamplingFrequency, const UnsignedS &NumHarmonics,
									 FloatMRef SignalRms, FloatMRef NonHarmonicRms, FloatMRef DcVoltage)
{
	UTL_TRACE_BIFS_MSITE(); 

	FloatM1D result(NumHarmonics*3);

	// Create an argument stack, and push the input and return parameters.

	UTL_MT_Stack stack;
	stack.Push(Array);
	stack.Push(SignalFrequency);
	stack.Push(SamplingFrequency);
	stack.Push(NumHarmonics);
	stack.Push(SignalRms);
	stack.Push(NonHarmonicRms);
	stack.Push(DcVoltage);
	stack.Push(result);

	UTL_MT_Execute(SingleSiteDFTHarmonics2, stack);

	return result;
}


//-----------------------------------------------------------------------------
//
// FVM BIF.
// 
//-----------------------------------------------------------------------------

FloatS1D UTL::UTL_MATH::FVM(const FloatS1D &Array, const UnsignedS &Harmonic)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	FloatS1D result(2);
	const double *arrayBegin, *arrayEnd;
	double *resultBegin, *resultEnd;

	if (UTL_SV_Helpers::GetPointers(Array, (const double *&)arrayBegin, (const double *&)arrayEnd) &&
		(UTL_SV_Helpers::GetPointers(result, (double *&)resultBegin, (double *&)resultEnd)))
	{
		LTXC::Cosmos::Math::Fvm(arrayBegin, arrayEnd, Harmonic, resultBegin[0], resultBegin[1]);
	}

	return result;
}


//-----------------------------------------------------------------------------
//
// Single site FVM.
//
//-----------------------------------------------------------------------------

static void SingleSiteFvm(UTL_MT_StackS &stack)
{
	// Pop the argurments off the stack.

	const double *arrayBegin, *arrayEnd;
	double *resultBegin, *resultEnd;

	if (stack.PopConstFloat(arrayBegin, arrayEnd))
	{
		const UnsignedS Harmonic = stack.PopConstUnsignedS();
		stack.PopFloat((double *&)resultBegin, (double *&)resultEnd);

		// Call the real method.

		LTXC::Cosmos::Math::Fvm(arrayBegin, arrayEnd, Harmonic, resultBegin[0], resultBegin[1]);
	}
}


//-----------------------------------------------------------------------------
//
// Multi-site FVM BIF.
// 
//-----------------------------------------------------------------------------

FloatM1D UTL::UTL_MATH::FVM(const FloatM1D &Array, const UnsignedS &Harmonic)
{
	UTL_TRACE_BIFS_MSITE(); 

	FloatM1D result(2);

	// Create an argument stack, and push the input and return parameters.

	UTL_MT_Stack stack;
	stack.Push(Array);
	stack.Push(Harmonic);
	stack.Push(result);

	UTL_MT_Execute(SingleSiteFvm, stack);

	return result;
}


//-----------------------------------------------------------------------------
//
// FVM BIF.
// 
//-----------------------------------------------------------------------------

void UTL::UTL_MATH::FVM(const FloatS1D &Array, const UnsignedS &Harmonic, FloatSRef Cosine, FloatSRef Sine)
{
	UTL_TRACE_BIFS_SSITE_THREAD_SAFE(); 

	const double *arrayBegin, *arrayEnd;

	if (UTL_SV_Helpers::GetPointers(Array, (const double *&)arrayBegin, (const double *&)arrayEnd))
	{
		double cosine, sine;

		LTXC::Cosmos::Math::Fvm(arrayBegin, arrayEnd, Harmonic, cosine, sine);

		Cosine = cosine;
		Sine   = sine;
	}
}


//-----------------------------------------------------------------------------
//
// Single site FVM with separate return values.
//
//-----------------------------------------------------------------------------

static void SingleSiteFvm2(UTL_MT_StackS &stack)
{
	// Pop the argurments off the stack.

	const double *arrayBegin, *arrayEnd;

	if (stack.PopConstFloat(arrayBegin, arrayEnd))
	{
		const UnsignedS Harmonic = stack.PopConstUnsignedS();
		FloatS &Cosine = stack.PopFloatS();
		FloatS &Sine   = stack.PopFloatS();

		// Call the real method.

		double cosine, sine;
		LTXC::Cosmos::Math::Fvm(arrayBegin, arrayEnd, Harmonic, cosine, sine);

		Cosine = cosine;
		Sine   = sine;
	}
}


//-----------------------------------------------------------------------------
//
// Multi-site FVM BIF.
// 
//-----------------------------------------------------------------------------

void UTL::UTL_MATH::FVM(const FloatM1D &Array, const UnsignedS &Harmonic, FloatMRef Cosine, FloatMRef Sine)
{
	UTL_TRACE_BIFS_MSITE(); 

	// Create an argument stack, and push the input and return parameters.

	UTL_MT_Stack stack;
	stack.Push(Array);
	stack.Push(Harmonic);
	stack.Push(Cosine);
	stack.Push(Sine);

	UTL_MT_Execute(SingleSiteFvm2, stack);
}

