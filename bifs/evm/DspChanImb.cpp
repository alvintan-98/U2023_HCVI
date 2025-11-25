#include "Unison.h"
#include <MtStack.h>
#include "list"
#include "bitset"
#include "VarSites.h"
#include "stdint.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include "internal/Evm.h"


//-----------------------------------------------------------------------------
/**
 * \brief Check input parameters for size
 *  
 * \param inputArray     - 2 dimensional input array
 * \param outputMagArray - 2 dimensional output array
 *
 * \return true if all input parameter checks are passed.
 */
//-----------------------------------------------------------------------------

template <class T, class TRef>
static bool checkInputs(const T &inputArray, TRef outputMagArray)
{
	bool checkPass = true;    

	int sizeInputArray1  = inputArray.GetSize(1);
	int sizeOutputArray1 = outputMagArray.GetSize(1);
	int sizeInputArray2  = inputArray.GetSize(2);
	int sizeOutputArray2 = outputMagArray.GetSize(2);

	// Ensure array second dimensions are 2.

	if ((sizeInputArray2 != 2) || (sizeOutputArray2 != 2))
	{
		UTL_ErrorValueList value_list;
		value_list.push_back(UTL_ErrorValueInfo("InputArray second dimension", IntS(sizeInputArray2)));
		value_list.push_back(UTL_ErrorValueInfo("OutputMagArray second dimension", IntS(sizeOutputArray2)));
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
						"DspChanImb" " function - "
						"Arrays second dimension must be 2", 
						UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);    

		checkPass = false;
	}

	// Ensure input array first dimension is a power of 2.

	if (sizeInputArray1 & (sizeInputArray1-1))
	{
		UTL_ErrorValueList value_list;
		value_list.push_back(UTL_ErrorValueInfo("InputArray first dimension", IntS(sizeInputArray1)));
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
						"DspChanImb" " function - "
						"Input array first dimension must be a power of 2", 
						UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);    

		checkPass = false;
	}

	// Ensure input array first dimension is greater than 1.

	if (sizeInputArray1 <= 1)
	{
		UTL_ErrorValueList value_list;
		value_list.push_back(UTL_ErrorValueInfo("InputArray first dimension", IntS(sizeInputArray1)));
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
						"DspChanImb" " function - "
						"Input array first dimension must be greater than 1", 
						UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);    

		checkPass = false;
	}

	// Ensure output array first dimension is N/2 + 1.

	if (sizeOutputArray1 != (sizeInputArray1/2 + 1))
	{
		UTL_ErrorValueList value_list;
		value_list.push_back(UTL_ErrorValueInfo("OutputMagArray first dimension", IntS(sizeOutputArray1)));
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
						"DspChanImb" " function - "
						"Output array first dimension must be: N/2 + 1, where N is the size of the InputArray first dimension", 
						UTL_VOID, NO_SITES, value_list, __FILE__, __LINE__);    

		checkPass = false;
	}

	return checkPass;
}


//-----------------------------------------------------------------------------
/**
 * \brief Single site DspChanImb routine
 *  
 * \param stack - stack containing parameters
 */
//-----------------------------------------------------------------------------

static void DspChanImbSS(UTL_MT_StackS &stack)
{
	// Pop pointers to the arguments from the stack:

	const double *inArrayFrom, *inArrayTo;
	double *outArrayFrom, *outArrayTo;
	double *resultFrom, *resultTo;

	stack.PopConstFloat(inArrayFrom, inArrayTo);
	const FloatS sampleRate = stack.PopConstFloatS();
	stack.PopFloat(outArrayFrom, outArrayTo); 
	const BoolS degNotRad = stack.PopConstBoolS();
	const BoolS windowOn = stack.PopConstBoolS();    
	stack.PopFloat(resultFrom, resultTo); 

	LTXC::Evm::DspChanImb(inArrayFrom, inArrayTo - inArrayFrom, 
						  sampleRate, outArrayFrom, degNotRad, windowOn, resultFrom);  
}


//-----------------------------------------------------------------------------
/**
 * \brief Calculate two-channel magnitude and phase immbalance
 *  
 * \param inputArray     - a two dimensional array containing the two input time-domain signals 
 * \param sampleRate     - digitizer sample rate
 * \param outputMagArray - a two dimensional array containing output data
 * \param degNotRad      - TRUE = phase in degrees, FALSE = phase in radians.
 * \param windowOn       - TRUE = incoherent data capture, FALSE = coherent capture data
 *
 * \return               - a float array containing 10 elements, defined below:
 *                         [0] - the magnitude of Channel 1
 *                         [1] - the magnitude of Channel 2
 *                         [2] - absolute magnitude imbalance
 *                         [3] - absolute phase of Channel 1, units depend on degNotRad state.
 *                         [4] - absolute phase of Channel 2, units depend on degNotRad state.
 *                         [5] - absolute phase imbalance, units depend on degNotRad state.
 *                         [6] - frequency of Channel 1
 *                         [7] - frequency of Channel 2
 *                         [8] - frequency bin of Channel 1
 *                         [9] - frequency bin of Channel 2
 */
//-----------------------------------------------------------------------------

FloatS1D UTL_EVM::DspChanImb(const FloatS2D &inputArray, const FloatS &sampleRate, FloatS2DRef outputMagArray, 
							 const BoolS &degNotRad, const BoolS &windowOn)
{
	UTL_TRACE_BIFS_SSITE();      

	if (!checkInputs(inputArray, outputMagArray))
		return FloatS1D();

	FloatS1D result(10);

	// Obtain pointers to the raw data:
	const double *inArrayFrom, *inArrayTo;
	double *outArrayFrom, *outArrayTo;
	double *resultFrom, *resultTo;

	UTL_SV_Helpers::GetPointers(inputArray, inArrayFrom, inArrayTo);
	UTL_SV_Helpers::GetPointers(outputMagArray, outArrayFrom, outArrayTo);
	UTL_SV_Helpers::GetPointers(result, resultFrom, resultTo);

	LTXC::Evm::DspChanImb(inArrayFrom, inArrayTo - inArrayFrom, 
						  sampleRate, outArrayFrom, degNotRad, windowOn, resultFrom);  

	return result;
}


//-----------------------------------------------------------------------------
/**
 * \brief Calculate two-channel magnitude and phase immbalance (multisite version)
 *  
 * \param inputArray     - a two dimensional array containing the two input time-domain signals 
 * \param sampleRate     - digitizer sample rate
 * \param outputMagArray - a two dimensional array containing output data
 * \param degNotRad      - TRUE = phase in degrees, FALSE = phase in radians.
 * \param windowOn       - TRUE = incoherent data capture, FALSE = coherent capture data
 *
 * \return               - a float array containing 10 elements, defined below:
 *                         [0] - the magnitude of Channel 1
 *                         [1] - the magnitude of Channel 2
 *                         [2] - absolute magnitude imbalance
 *                         [3] - absolute phase of Channel 1, units depend on degNotRad state.
 *                         [4] - absolute phase of Channel 2, units depend on degNotRad state.
 *                         [5] - absolute phase imbalance, units depend on degNotRad state.
 *                         [6] - frequency of Channel 1
 *                         [7] - frequency of Channel 2
 *                         [8] - frequency bin of Channel 1
 *                         [9] - frequency bin of Channel 2
 */
//-----------------------------------------------------------------------------

FloatM1D UTL_EVM::DspChanImb(const FloatM2D &inputArray, const FloatS &sampleRate, FloatM2DRef outputMagArray, 
							 const BoolS &degNotRad, const BoolS &windowOn)
{
	UTL_TRACE_BIFS_MSITE();      

	if (!checkInputs(inputArray, outputMagArray))
		return FloatM1D();

	FloatM1D result(10);

	UTL_MT_Stack stack;
	stack.Push(inputArray);
	stack.Push(sampleRate);
	stack.Push(outputMagArray);
	stack.Push(degNotRad);
	stack.Push(windowOn);
	stack.Push(result);
	UTL_MT_Execute(DspChanImbSS, stack);

	return result;
}

