#include "Unison.h"
#include <MtStack.h>
#include "list"
#include "bitset"
#include "VarSites.h"
#include "stdint.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include "internal/Evm.h"


static bool CheckOfdmEvmParams(const FloatS1D &MsrArray, const FloatS1D &RefArray, const IntS &numSymbols, const FloatS2D &ConArray, SITE site)
{
	int iSize = MsrArray.GetSize();

	if (numSymbols > LTXC::Evm::OFDMA_MAX_SYMBOL)
	{
		UTL_ErrorValueList values;
		values.push_back(UTL_ErrorValueInfo("number of symbols is", IntS(numSymbols)));
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
						"UTL_EVM::OfdmEvm function - "
						"the maximum number of symbols is 95.",
						UTL_VOID, site, values,__FILE__, __LINE__); 
		return false;
	}

	if (numSymbols <1)
	{
		UTL_ErrorValueList values;
		values.push_back(UTL_ErrorValueInfo("number of symbols is", IntS(numSymbols)));
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
						"UTL_EVM::OfdmEvm function - "
						"the minimum number of symbols is 1.",
						UTL_VOID, site, values,__FILE__, __LINE__); 
		return false;
	}

	if (iSize < (numSymbols + 5) * 320)
	{
		UTL_ErrorValueList values;
		values.push_back(UTL_ErrorValueInfo("the size is", IntS(iSize)) );
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
						"UTL_EVM::OfdmEvm function - "
						"the size of MsrArray is less than (NrSymbols + 5) * 320.",
						UTL_VOID, site, values, __FILE__, __LINE__);
		// the size of MsrArray is less than (numSymbols + 3) * 320
		return false;
	}

	if (RefArray.GetSize() != iSize)
	{
		UTL_ErrorValueList values;
		values.push_back(UTL_ErrorValueInfo("the size is", IntS(iSize)) );
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
						"UTL_EVM::OfdmEvm function - "
						"the size of RefArray is not equal to the size of MsrArray.",
						UTL_VOID, site, values, __FILE__, __LINE__);
		// the size of RefArray is not equal to size of MsrArray
		return false;
	}

	if ((ConArray.GetSize(1) == 0) && (ConArray.GetSize(2) == 0))
		return true;

	if ((ConArray.GetSize(1) > 0) && (ConArray.GetSize(2) < numSymbols*52))
	{
		UTL_ErrorValueList values;
		values.push_back(UTL_ErrorValueInfo("the size is", IntS(ConArray.GetSize(2))) );
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
						"UTL_EVM::OfdmEvm function - "
						"the number of complex pairs has to be equal or greater than (NrSymbols * 52).",
						UTL_VOID, site, values, __FILE__, __LINE__);
		// the size of ConArray is less than (numSymbols * 52)
		return false;
	}

	if ((ConArray.GetSize(1) != -1) && (ConArray.GetSize(1) != 2))
	{
		UTL_ErrorValueList values;
		values.push_back(UTL_ErrorValueInfo("the size is", IntS(ConArray.GetSize(1))) );
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
						"UTL_EVM::OfdmEvm function - "
						"the second dimension size of ConArray should be 2.",
						UTL_VOID, site, values, __FILE__, __LINE__);
		return false;
	}

	return true;
}


static void OfdmEvmOneSite(UTL_MT_StackS &stack)
{
	double *inputFrom, *inputTo;
	stack.PopFloat(inputFrom, inputTo);

	const double *refFrom, *refTo;
	stack.PopConstFloat(refFrom, refTo);

	const double sampleRate = stack.PopConstFloatS();
	const int numSymbols = stack.PopConstIntS();
	FloatS &result = stack.PopFloatS();

	int input_size = refTo - refFrom;
	result = LTXC::Evm::OfdmEvm(inputFrom, refFrom, input_size, sampleRate,  numSymbols);
}


static void OfdmEvmCOneSite(UTL_MT_StackS &stack)
{
	double *inputFrom, *inputTo;
	stack.PopFloat(inputFrom, inputTo);

	const double *refFrom, *refTo;
	stack.PopConstFloat(refFrom, refTo);

	double sampleRate = stack.PopConstFloatS();
	int numSymbols = stack.PopConstIntS();

	double *conFrom, *conTo;
	stack.PopFloat(conFrom, conTo);

	FloatS &result = stack.PopFloatS();

	int input_size = refTo - refFrom;
	result = LTXC::Evm::OfdmEvm(inputFrom, refFrom, input_size, sampleRate,  numSymbols, conFrom);
}


FloatS UTL_EVM::OfdmEvm(FloatS1DRef MsrArray, const FloatS1D &RefArray, const FloatS &SampleRate, const IntS &numSymbols)
{
	UTL_TRACE_BIFS_SSITE();      

	if (!CheckOfdmEvmParams(MsrArray, RefArray, numSymbols, FloatS2D(0, 0), NO_SITES))
		return FloatS();

	double retVal = 0.0;
	double *msrArrayFrom, *msrArrayTo;
	const double *refArrayFrom, *refArrayTo;

	if (UTL_SV_Helpers::GetPointers(MsrArray, msrArrayFrom, msrArrayTo) &&
		UTL_SV_Helpers::GetPointers(RefArray, refArrayFrom, refArrayTo))
	{
		retVal = LTXC::Evm::OfdmEvm(msrArrayFrom, refArrayFrom, MsrArray.GetSize(), SampleRate,  numSymbols);
	}

	return retVal;
}


FloatS UTL_EVM::OfdmEvm(FloatS1DRef MsrArray, const FloatS1D &RefArray, const FloatS &SampleRate, const IntS &numSymbols, FloatS2DRef ConArray)
{
	UTL_TRACE_BIFS_SSITE();      

	if (!CheckOfdmEvmParams(MsrArray, RefArray, numSymbols, ConArray, NO_SITES))
		return FloatS();

	double retVal = 0.0;
	double *msrArrayFrom, *msrArrayTo;
	const double *refArrayFrom, *refArrayTo;
	double *conArrayFrom, *conArrayTo;

	if (UTL_SV_Helpers::GetPointers(MsrArray, msrArrayFrom, msrArrayTo) &&
		UTL_SV_Helpers::GetPointers(RefArray, refArrayFrom, refArrayTo) &&
		UTL_SV_Helpers::GetPointers(ConArray, conArrayFrom, conArrayTo))
	{
		retVal = LTXC::Evm::OfdmEvm (msrArrayFrom, refArrayFrom, MsrArray.GetSize(), SampleRate,  numSymbols, conArrayFrom);
	}

	return retVal;
}


FloatM UTL_EVM::OfdmEvm(FloatM1DRef MsrArray, const FloatM1D &RefArray, const FloatS &SampleRate, const IntS &numSymbols)
{
	UTL_TRACE_BIFS_MSITE();

	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		if (!CheckOfdmEvmParams(MsrArray[*si], RefArray[*si], numSymbols, FloatS2D(0, 0), *si))
			return FloatM();
	}

	FloatM result;

	UTL_MT_Stack stack;
	stack.Push(MsrArray);
	stack.Push(RefArray);
	stack.Push(SampleRate);
	stack.Push(numSymbols);
	stack.Push(result);
	UTL_MT_Execute(OfdmEvmOneSite, stack);

	return result;
}


FloatM UTL_EVM::OfdmEvm(FloatM1DRef MsrArray, const FloatM1D &RefArray, const FloatS &SampleRate, const IntS &numSymbols, FloatM2DRef ConArray)
{
	UTL_TRACE_BIFS_MSITE();

	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		if (!CheckOfdmEvmParams(MsrArray[*si], RefArray[*si], numSymbols, ConArray[*si], *si))
			return FloatM();
	}   

	FloatM result;

	UTL_MT_Stack stack;
	stack.Push(MsrArray);
	stack.Push(RefArray);
	stack.Push(SampleRate);
	stack.Push(numSymbols);
	stack.Push(ConArray);
	stack.Push(result);
	UTL_MT_Execute(OfdmEvmCOneSite, stack);

	return result;
}

