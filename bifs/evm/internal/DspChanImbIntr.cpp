#include "Evm.h"


#include "../../math/internal/Math.h"
#include "cosmos/math/Math.h"

using namespace std;


//-----------------------------------------------------------------------------
/**
 * \brief Calculate two-channel magnitude and phase immbalance
 *  
 * \param inputArray      - a two dimensional array containing the two input time-domain signals 
 * \param inputArrayCount - input array element count
 * \param sampleRate      - digitizer sample rate
 * \param outputMagArray  - a two dimensional array containing output data
 * \param degNotRad       - TRUE = phase in degrees, FALSE = phase in radians.
 * \param windowOn        - TRUE = incoherent data capture, FALSE = coherent capture data
 * \param results         - a float array containing 10 elements, defined below:
 *                          [0] - the magnitude of Channel 1
 *                          [1] - the magnitude of Channel 2
 *                          [2] - absolute magnitude imbalance
 *                          [3] - absolute phase of Channel 1, units depend on degNotRad state.
 *                          [4] - absolute phase of Channel 2, units depend on degNotRad state.
 *                          [5] - absolute phase imbalance, units depend on degNotRad state.
 *                          [6] - frequency of Channel 1
 *                          [7] - frequency of Channel 2
 *                          [8] - frequency bin of Channel 1
 *                          [9] - frequency bin of Channel 2
 **/
//-----------------------------------------------------------------------------

void LTXC::Evm::DspChanImb(const double *inputArray, int inputArrayCount, double sampleRate, 
						   double *outputMagArray, bool degNotRad, bool windowOn, double *results)
{
	if (!inputArray || !inputArrayCount || !outputMagArray || !results)
		return;

	int inLen  = inputArrayCount/2;
	int outLen = inLen/2 + 1;

	const int NumChannels = 2;
	double    magArr[NumChannels];
	double    freqArr[NumChannels];
	int       freqBinArr[NumChannels];
	complex<double> c12[NumChannels];    

	double *ph_arr = new double[inLen];
	double dspMeasFreqRes[9];

	for (int ch = 0; ch < NumChannels; ++ch)
	{
		if (windowOn)
		{
			LTXC::Math::MeasureFrequency(sampleRate, 0, &inputArray[ch*inLen], inLen,
										 &outputMagArray[ch*outLen], dspMeasFreqRes, ph_arr);

			magArr[ch] = dspMeasFreqRes[1] * sqrt(2.0);
			freqArr[ch] = dspMeasFreqRes[0];            
			freqBinArr[ch] = (int)dspMeasFreqRes[2];
		}
		else
		{
			LTXC::Cosmos::Math::ScaledFft(&inputArray[ch*inLen], ph_arr, inLen);

			// Calculate the magnitude of each bin.

			double *output = &outputMagArray[ch*outLen];
			output[0]        = ph_arr[0];
			output[outLen-1] = ph_arr[1];

			for (int i = 1; i*2 < inLen-1; ++i)
				output[i] = sqrt(ph_arr[i*2]*ph_arr[i*2] + ph_arr[i*2+1]*ph_arr[i*2+1]);

			// Find bin with the max value.

			double maxVal = output[1];
			int maxIndex  = 1;

			for (int i = 2; i < outLen; ++i)
			{
				if (output[i] > maxVal)
				{
					maxVal = output[i];
					maxIndex = i;
				}
			}

			magArr[ch]  = maxVal;            
			freqArr[ch] = (sampleRate/inLen) * maxIndex;            
			freqBinArr[ch] = maxIndex;
		}

		c12[ch] = complex<double>(ph_arr[2*freqBinArr[ch]], ph_arr[2*freqBinArr[ch]+1]);
	}

	double mag_delta  = magArr[0] - magArr[1];

	double modifier = degNotRad ? 180.0 / M_PI : 1.0;    
	double ph_1 = arg(c12[0]) * modifier;
	double ph_2 = arg(c12[1]) * modifier;    

	double ph_delta = 0.0;
	if (c12[1] != 0.0)
		ph_delta = arg(c12[0] / c12[1]) * modifier;

	results[0] = magArr[0];
	results[1] = magArr[1];
	results[2] = mag_delta;
	results[3] = ph_1;
	results[4] = ph_2;
	results[5] = ph_delta;
	results[6] = freqArr[0];
	results[7] = freqArr[1];
	results[8] = freqBinArr[0] + 1;
	results[9] = freqBinArr[1] + 1;

	delete[] ph_arr;
}
