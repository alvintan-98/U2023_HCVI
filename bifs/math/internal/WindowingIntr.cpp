#include "Math.h"
#include <complex>


// generates an array of floats that characterize the given window
// parameters:
// result_from - pointer to the first element of array
// NumberOfSamples - an array size
void LTXC::Math::Windowing(WINDOWINGTYPE wndName, double* result_from, unsigned int NumberOfSamples)
{
	if (NumberOfSamples == 1)
	{
		*result_from = 1.0;
		return;
	}
	double sqr_sum = 0.0;
	double scale_factor = 0.0;
	double* result_from_;
	result_from_ = result_from;
	unsigned int i;
	double arg;
	switch (wndName)
	{
	case BARTLETT:
		{
			arg = (2 / static_cast<double>(NumberOfSamples));
			for(i = 0; i <= (NumberOfSamples - 1) / 2; ++i, ++result_from_)
			{
				*result_from_ = arg * i;
				sqr_sum += (*result_from_) * (*result_from_);
			}
			for(; i < NumberOfSamples; ++i, ++result_from_)
			{
				*result_from_ = 2.0 - (arg * static_cast<double>(i));
				sqr_sum += (*result_from_) * (*result_from_);
			}
		}
		break;
	case BLACKMAN:
	case BLACKMANHARRIS:
	case HAMMING:
	case HANNING:
	case BLACKMAN3TERM:
	case ROSENFELD:
		arg = static_cast<double>(2.0 * M_PI / (NumberOfSamples));
		for (i = 0; i < NumberOfSamples; ++i, ++result_from_)
		{
			switch (wndName)
			{
			case BLACKMAN:
				*result_from_ = 0.42 - 0.5 * cos(arg * i) + 0.08 * cos(2 * arg * i);
				break;
			case BLACKMANHARRIS:
				*result_from_ = 0.35875 - 0.48829 * cos(arg * i) + 
					0.14128 * cos(2 * arg * i) - 0.01168 * cos(3 * arg * i);
				break;
			case HAMMING:
				*result_from_ = 0.54 - 0.46 * cos(arg * i);
				break;
			case HANNING:
				*result_from_ = 0.5 - 0.5 * cos(arg * i);
				break;
			case BLACKMAN3TERM:
				*result_from_ = 0.42323 - 0.49755 * cos(arg * i) + 0.07922 * cos(2.0 * arg * i);
				break;
			case ROSENFELD:
				*result_from_ = 0.762 - cos(arg * i) + 0.238 * cos(2.0 * arg * i);
				break;
            default: break;
			}
			sqr_sum += (*result_from_) * (*result_from_);
		}
		break;
	default:
		return;
	}
	if (sqr_sum == 0)
	{
		scale_factor = 1;
	}
	else
	{
		scale_factor = sqrt(static_cast<double>(NumberOfSamples / sqr_sum));
	}
	result_from_ = result_from;
	for(i = 0; i < NumberOfSamples; ++i, ++result_from_)
	{
		*result_from_ *= scale_factor;
	}
}

