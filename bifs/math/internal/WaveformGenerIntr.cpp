#include "Math.h"
#include <complex>
#include "cosmos/math/Math.h"


const int  meas_freq_nr_results = 9;
const int  meas_freq_amp_width  = 7;


//generate rosenfeld window
static void RosenfeldWindow(int length,double *meas_freq_window)
{
	double wnd_scale_factor,rms_sum;
	double *temp = new double[length];

	double *ptr = meas_freq_window;
	double *ptr1 = temp;
	for (int i = 0; i < length; ++i, ++ptr, ++ptr1)
	{
		*ptr = 0.0;
		*ptr1 = 0.0;
	}

	//calculate the meas_freq_window
	temp[0] = 0.762;
	temp[2] = -1.00;
	temp[4] = 0.238;

	//call the inverse fft
	LTXC::Cosmos::Math::InverseFft(temp,meas_freq_window,length);

	//normalize the window to the unity power gain
	rms_sum = 0;
	for (int i = 0; i < length; i++ )
		rms_sum += meas_freq_window[i]*meas_freq_window[i];

	wnd_scale_factor = sqrt( (double)length / rms_sum );

	for (int i=0; i<length; i++ )
		meas_freq_window[i] *= wnd_scale_factor;
	delete[] temp;
}    


/** 
 * \brief generating array of ramp values
 * \param startValue StartValue
 * \param endValue EndValue
 * \param dataBegin pointer to begin of retured array
 * \param dataEnd   pointer to end of retured array+1;
 *  RampArray[n] = StartValue + (n*(EndValue-StartValue))/(NumberOfSamples-1)
 */

void LTXC::Math::GenerateRamp(double startValue, double endValue, double *dataBegin, double *dataEnd)
{
	// ns is NumberOfSamples or size of array.
	unsigned int ns = dataEnd - dataBegin; 
   	double k = (endValue-startValue) / (ns-1);
   	double i = 0;

	for (double *ptr = dataBegin; ptr != dataEnd; ++ptr, ++i)
		*ptr = startValue + i*k;
}

/** 
 * \brief genetrating array of values that represents a triangle.
 * \param sv StartValue
 * \param pv PickValue
 * \param ps PickSample
 * \param dataBegin pointer to begin of retured array
 * \param dataEnd   pointer to end of retured array+1;
 * For an n-based array, for values of the index n between 0 and PeakSample:
 * TriangleArray[n] = StartValue + (n*( PeakValue-StartValue))/( PeakSample)
 * For values of the index n greater than PeakSample:
 * TriangleArray[n] = PeakValue + ((n-PeakSample)*( StartValue-PeakValue))/( NumberOfSamples-PeakSample-1)
 *
 */


void LTXC::Math::GenerateTriangle(double sv,double pv,unsigned int ps,double* dataBegin,double* dataEnd)
{
	//ns is NumberOfSamples or size of array.
	unsigned int ns = dataEnd - dataBegin; 
	double k = (pv-sv)/ps;
	unsigned int i = 0;
	double *ptr = dataBegin;
	for ( ; i <= ps; ++i, ++ptr)
		*ptr = sv + i*k;
	k = (sv-pv)/(ns-ps-1);
	for (; ptr != dataEnd; ++ptr, ++i)
		*ptr = pv + (i-ps)*k;
}


//-----------------------------------------------------------------------------
/**
 * \brief Generate Sine wave
 *	
 * \param pointsPerCycle - number of points per one sine cycle
 *    calculated from (bin_number/samples) or from (frequency/sample_rate)
 *    samples - number of samples, bin_number - harmonic number of sine wave
 *    sample_rate,frequency both are in Hz
 * \param amplitude of sine wave
 * \param phase angle in radians
 * \param dataBegin pointer to begin of retured array
 * \param dataEnd   pointer to end of retured array+1;
 */
//-----------------------------------------------------------------------------

void LTXC::Math::GenerateSine(double pointsPerCycle,
							  double amplitude,
							  double phase,
							  bool   sinx_corr,
							  double *dataBegin, double *dataEnd)
{
	double corrFactor;
	double x = 0.0;

	// Need to perform sin(x)/x correction  

	if (sinx_corr)
	{
		x = M_PI * pointsPerCycle;
		corrFactor = x / sin(x);
	}
	else
		corrFactor = 1.0;

	double theta = M_PI * 2 * pointsPerCycle;
	double c_inc = cos(theta);
	double s_inc = sin(theta);
	double cosine = cos(phase);
	double sine   = sin(phase);
  double maxValue = 0.0;

  for ( double *ptr = dataBegin; ptr != dataEnd; ++ptr)
	{
		*ptr = amplitude * sine * corrFactor;
    if(fabs(*ptr) > maxValue)maxValue = fabs(*ptr);
		// Increment the recurrence relationship.

		double temp = cosine;
		cosine = cosine * c_inc - sine * s_inc; 
		sine   = sine   * c_inc + temp * s_inc; 
    
	}
  if (!sinx_corr)
  if(maxValue > amplitude)  
    for ( double *ptr = dataBegin; ptr != dataEnd; ++ptr)
	  {
		  // we  devide by the max value 
      *ptr = *ptr / maxValue * amplitude;
      // printf("*ptr = %12.12f   maxValue = %12.12f   amplitude = %12.12f\n" , *ptr, maxValue,amplitude );

	  }
}


/*
 * \brief Create signal at higher sample rate from a time domain signal
 *
 * \param small_size size of input signal array, that contains time domain signal
 * \param big_size size of output array,that will contain signal at higher sample rate
 * \param big_ary pointer to beginning of output array
 * \param big_ary pointer to beginning of output array
 * \param which is enumeration for selecting method of upsampling
 */
void LTXC::Math::UpSample(int small_size,int big_size,const double *small_ary,double *big_ary,UP_SAMPLE_TYPE which)
{
	int     i,j,index;

	// upsample must be always multiply of small_size
	int upsample = big_size/small_size;

	switch (which)
	{
	case UP_SAMPLE_IDEAL:
		{
			double *temp = new double[big_size];
			LTXC::Cosmos::Math::ScaledFft(small_ary,temp,small_size);
			temp[1] = 0.0;	   // Clear the nyquest term.
			// uninitialized part of bigger array must be cleared
			for (int i = small_size; i < big_size; ++i)
				temp[i] = 0.0;
			LTXC::Cosmos::Math::InverseFft(temp, big_ary, big_size);
			delete[] temp;
		}
		break;
	case UP_SAMPLE_ZERO_ORDER_HOLD:
		index=0;
		for (i=0;i<small_size;i++)
		{
			for (j=0; j<upsample; j++)
				big_ary[index++]= small_ary[i];
		}
		break;
	case UP_SAMPLE_ZERO_PAD:
		index=0;
		for (i=0; i < big_size; i++)
			big_ary[i]= 0.0;
		for (i=0;i<small_size;i++)
		{
			big_ary[index]= small_ary[i];
			index+=upsample;
		}
		break;
	}
}

/*
 * \brief Create signal at lower sample rate from time domain signal 
 *
 * \param small_size size of output array,that will contain signal at lower sample rate
 * \param big_size size of input signal array, that contains time domain signal
 * \param small_ary pointer to beginning of output array
 * \param big_ary  pointer to beginning of input array 
 */
void LTXC::Math::Decimate(int small_size,int big_size,double *small_ary,const double *big_ary)
{
	double *temp = new double[big_size];
	LTXC::Cosmos::Math::ScaledFft(big_ary,temp,big_size);
	temp[1] = 0;	 // Clear the nyquest term.
	LTXC::Cosmos::Math::InverseFft(temp, small_ary, small_size);
	delete[] temp;
}

/*
 * \brief Create average over multiple UTP's from time domain signal  
 *        UTP(unit test period) - the number of signals samples ovewr which
 *           the signal coherently repeated 
 * \param small_size size of output array,that will contain averaged signal
 * \param big_size size of input signal array, that contains multiple signal UTP samples
 * \param small_ary pointer to beginning of output array
 * \param big_ary  pointer to beginning of input array 
 */

void LTXC::Math::UTPAverage(int small_size,int big_size,double *small_ary,const double *big_ary)
{
	int   num_averages,i,j,index;
	div_t upsample;

	upsample = div(big_size, small_size);
	num_averages=upsample.quot;
	double *ptr = small_ary;
	for ( i = 0; i < small_size; ++i)
		*ptr++ = 0.0;
	index=0;
	for (i=0; i<num_averages; ++i)
	{
		for (j=0;j<small_size;++j)
		{
			small_ary[j] += big_ary[index];
			index++;
		}
	}
	for (i=0;i<small_size; i++)
		small_ary[i] /= num_averages;
}

/**
 * \brief interpolates the frequency of the strongest spectral component of signal 
 *
 * \param f_sampl specifying the sample rate at which the waveform represented in input array  was sampled
 * \param offset specifying the frequency difference between the major spectral component (carrier)
 *          and the symmetrically located spurious components of interest.
 *          If frequency offset is equal to 0.0 no spurious components calculations are made.
 * \param in_arr pointer to beginning of input array,representing the time domain signal.
 *          Its length must be an integral power of 2.
 * \param length size of input array
 * \param out_arr pointer to beginning of output array, that holds the generated MagFFT(RosenfeldWindow(input_array)). 
 *          Its size must be: N/2 + 1, where N is the size of the input array.
 * 
 * \param  out_res  pointer to beginning of result array. it has length: 9.
 *          It holds the generated results described below.
 *          Note that elements 3 - 8 will be set to 0.0 if FrequencyOffset is 0.0.
 *          ResultsArray element definitions:
 *          [0] interpolated frequency of the carrier
 *          [1] interpolated carrier magnitude RMS
 *          [2] index (freq_bin) to carrier
 *          [3] interpolated frequency of the low spur
 *          [4] interpolated low spur magnitude RMS
 *          [5] index (freq bin) to the low spur
 *          [6] interpolated frequency of the high spur
 *          [7] interpolated high spur magnitude RMS
 *          [8] index (freq bin) to the high spur
 */
void LTXC::Math::MeasureFrequency(double f_sampl, double offset,const double *in_arr, int length,
								  double *out_arr, double *out_res, double* out_ph_arr)
{
	double              off_bins;
	double              low_spur_bin, high_spur_bin;
	double              results[meas_freq_nr_results];
	int                 cur_idx;
	double              *magnitude = NULL,*meas_freq_window,*input_windowed; 
	int                 low_spur_idx, high_spur_idx, len_2;
	int                 start_idx, stop_idx;
	int                 ii;
	double              max_val = 0.0;
	int                 max_idx = 0;
	double              var1, var2, bin, rms_sum;
	double              dc, sum;
	double              *ptr,*ptr2;

	//clean results table
	ptr = results;
	for (int i = 0; i < meas_freq_nr_results; ++i)
		*ptr++ = 0;

	len_2  = length/2;

	//generate rosenfeld window
	meas_freq_window = new double[length];
	RosenfeldWindow(length,meas_freq_window);

	//make a local copy of the array
	input_windowed = new double[length];  
	ptr = input_windowed;
	for (int i = 0; i < length; ++i)
		*ptr++ = *in_arr++;

	//calculate dc component
	sum = 0;
	ptr = input_windowed;
	for (int i = 0; i < length; ++i)
		sum = sum + *ptr++;
	dc = sum/length; 

	//remove dc component and make a windowed signal
	ptr = input_windowed; ptr2 = meas_freq_window;
	for (int i = 0; i < length; ++i,++ptr, ++ptr2)
		*ptr = *ptr2 * (*ptr - dc); 


	if (out_ph_arr)
		LTXC::Cosmos::Math::ScaledFft(input_windowed,out_ph_arr,length);

	//take a mag fft
	magnitude = new double[length];  
	ptr = magnitude;
	for (int i = 0; i < length; ++i)
		*ptr++ = 0;
	LTXC::Cosmos::Math::FftMagnitude(input_windowed,magnitude, length);

	//search for the maximum
	start_idx = 2;
	stop_idx = length/2;
	for ( ii=start_idx; ii<=stop_idx; ii++ )
	{
		if ( magnitude[ii] > max_val )
		{
			max_val = magnitude[ii];
			max_idx = ii;
		}
	}
	//interpolate major frequency
	if ( max_idx > 1 && max_idx < (length/2-1) )
	{
		var1 = magnitude[max_idx+1] - magnitude[max_idx-1];
		var2 = 0.475 * ( magnitude[max_idx+2] - magnitude[max_idx-2] );
		bin = max_idx + (var1 - var2)*1.22453/magnitude[max_idx];
		results[0] = bin * f_sampl / (double)length;

		//calculate magnitude
		for ( ii=0, rms_sum=0; ii< meas_freq_amp_width; ii++ )
		{
			cur_idx = max_idx-(meas_freq_amp_width/2)+ii;
			if (cur_idx < 0 || cur_idx > len_2 )
				continue;
			rms_sum += magnitude[cur_idx]*magnitude[cur_idx];
		}

		results[1] = sqrt( rms_sum/2 );
		results[2] = (int)(bin + 0.5);

		if ( offset != 0.0 )
		{
			//calculate offset in bins
			off_bins = offset/f_sampl*(double)length;

			low_spur_idx  = max_idx - (int)floor(off_bins + 0.5);
			high_spur_idx = max_idx + (int)floor(off_bins + 0.5);

			//calculate lower spurious component
			if ( low_spur_idx > 1 &&  low_spur_idx < (length/2-1))
			{
				var1 = magnitude[low_spur_idx+1] - magnitude[low_spur_idx-1];
				var2 = 0.475 * ( magnitude[low_spur_idx+2] - magnitude[low_spur_idx-2] );
				low_spur_bin = low_spur_idx + (var1 - var2)*1.22453/magnitude[low_spur_idx];

				for ( ii=0, rms_sum=0.0; ii<meas_freq_amp_width; ii++ )
				{
					cur_idx = low_spur_idx-(meas_freq_amp_width/2)+ii;
					if ( cur_idx < 0 || cur_idx > len_2 )
						continue;
					rms_sum += magnitude[cur_idx]*magnitude[cur_idx];
				}
				results[3] = low_spur_bin * f_sampl/(double)length;
				results[4] = sqrt( rms_sum / 2 );
				results[5] = low_spur_idx;
			}

			//calculate higher spurious component
			if ( high_spur_idx > 1 &&  high_spur_idx < (length/2-1) )
			{
				var1 = magnitude[high_spur_idx+1] - magnitude[high_spur_idx-1];
				var2 = 0.475 * ( magnitude[high_spur_idx+2] - magnitude[high_spur_idx-2] );
				high_spur_bin = high_spur_idx + (var1 - var2)*1.22453/magnitude[high_spur_idx];
				for ( ii=0, rms_sum=0.0; ii<meas_freq_amp_width; ii++ )
				{
					cur_idx = high_spur_idx-(meas_freq_amp_width/2)+ii;
					if ( cur_idx < 0 || cur_idx > len_2 )
						continue;
					rms_sum += magnitude[cur_idx]*magnitude[cur_idx];
				}
				results[6] = high_spur_bin * f_sampl/(double)length;
				results[7] = sqrt( rms_sum/2 );
				results[8] = high_spur_idx;
			}

		}
	}
	//copy results to destination
	ptr = out_res;  ptr2 = results;
	for (int i = 0; i < meas_freq_nr_results; ++i)
		*ptr++ = *ptr2++;

	ptr = out_arr;  ptr2 = magnitude;
	len_2++; // to copy N/2+1 elements  
	for (int i = 0; i < len_2; ++i)
		*ptr++ = *ptr2++;

	//add dc component back in
 // SPR 160487
	out_arr[0] = fabs(out_arr[0] + dc); 

	delete[] magnitude;
	delete[] input_windowed;
	delete[] meas_freq_window;
}

