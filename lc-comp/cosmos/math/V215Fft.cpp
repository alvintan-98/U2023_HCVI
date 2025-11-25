#include "fftw.h"
#include "rfftw.h"
#include <map>

#include "FftPlugin.h"
#include "cosmlib/thread_support/Mutex.h"

using namespace LTXC;

namespace {

    class V215Fft : public Cosmos::FftHandle { // A singleton class that provides an FFt implementation
    public:
        V215Fft() {}
        ~V215Fft() {}
        void Fft(const double *from, double *to, unsigned int size) const;
        void Fft(const double *from, unsigned int fromStride, double *to, unsigned int toStride, unsigned int size) const;
        void Fft(const std::complex<double> *from, std::complex<double> *to, unsigned int size) const;
        void Fft(const std::complex<double> *from, std::complex<double> *to, unsigned int size, unsigned int fromStride, unsigned int toStride, unsigned int howMany, unsigned int fromDistance, unsigned int toDistance) const;
        void InverseFft(const double *from, double *to, unsigned int size) const;
        void InverseFft(const double *from, unsigned int fromStride, double *to, unsigned int toStride, unsigned int size) const;
        void InverseFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size) const;
        void ScaledFft(const double *from, double *to, unsigned int size) const;
        void ScaledFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size) const;
        void ScaledFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size, unsigned int fromStride, unsigned int toStride, unsigned int howMany, unsigned int fromDistance, unsigned int toDistance) const;
        void FftMagnitude(const double *from, double *to, unsigned int size) const;
        void FftPower(const double *from, double *to, unsigned int size) const;
        void FftComplexPower(const double *from, double *to, unsigned int size) const;
        void DftHarmonics(const double *data, unsigned int size, unsigned int bin, unsigned int numResults, 
                          double &signalRms, double &nonHarmonicRms, double &dcVoltage, double *results) const;
        void Fvm(const double *dataBegin, const double *dataEnd, unsigned int harmonic, double &cosine, double &sine) const;

        V215Fft           (const V215Fft&) = delete; // No copy.
        V215Fft &operator=(const V215Fft&) = delete; // No assignment.
    };
    Cosmos::FftPluginFactory<V215Fft> defaultPluginFactory("FFTw_V2.1.5"); // The default impl installs as part of this library.

    Cosmos::Mutex _mu;
    fftw_plan GetPlan(std::map<int, fftw_plan> & plans, fftw_plan (*function)(int, fftw_direction, int), int size, fftw_direction direction) {
        Cosmos::Mutex::Lock lock(_mu);
        fftw_plan plan;

        std::map<int, fftw_plan>::iterator it = plans.find(size);
        if (it == plans.end()) {
            plan = function(size, direction, FFTW_ESTIMATE|FFTW_THREADSAFE);
            plans[size] = plan;
        }
        else
            plan = it->second;

        return plan;
    }

    fftw_plan GetComplexForwardPlan(int size) {
        static std::map<int, fftw_plan> *complexForwardPlans = new std::map<int, fftw_plan>; // One time instantiation
        return GetPlan(*complexForwardPlans, fftw_create_plan, size, FFTW_FORWARD);
    }

    fftw_plan GetComplexBackwardPlan(int size) {
        static std::map<int, fftw_plan> *complexBackwardPlans = new std::map<int, fftw_plan>; // One time instantiation
        return GetPlan(*complexBackwardPlans, fftw_create_plan, size, FFTW_BACKWARD);
    }

    rfftw_plan GetRealForwardPlan(int size) {
        static std::map<int, rfftw_plan> *realForwardPlans = new std::map<int, rfftw_plan>; // One time instantiation
        return GetPlan(*realForwardPlans, rfftw_create_plan, size, FFTW_FORWARD);
    }
    
    rfftw_plan GetRealBackwardPlan(int size) {
        static std::map<int, rfftw_plan> *realBackwardPlans = new std::map<int, rfftw_plan>; // One time instantiation
        return GetPlan(*realBackwardPlans, rfftw_create_plan, size, FFTW_COMPLEX_TO_REAL);
    }
}

const Cosmos::FftHandle &Cosmos::FftManager::PluginItf::defaultFftHandle()
{
    return *defaultPluginFactory.getFftHandle();
}

//-----------------------------------------------------------------------------
// 
//! \brief Performs an out-of-place forward FFT on real data.
//!
//! The resulting frequency domain data is not scaled.
//!
//! \note This function executes in O(n*log(n)) time for all values of n,
//! whether n is a power of 2 or not. However, power of 2 sizes will be
//! quicker.
//!
//! \param from the time domain input data. This data is unchanged.
//! \param to the frequency domain output data.
//! \param n the number of samples.
//!
//! The DC level is returned in to[0] and the nyquest term is returned in to[1].
//! The fundamental frequency and the harmonics are returned in to[2] and higher.
//
//-----------------------------------------------------------------------------
void V215Fft::Fft(const double *from, double *to, unsigned int size) const
{
	// No-op if size equals 0.

	if (size == 1)
		to[0] = from[0];
	else if (size >= 2)
	{
		double *temp = new double[size];

		// Do the FFT.

		rfftw_one(GetRealForwardPlan(size), const_cast<double *>(from), temp);

		// Convert from FFTw's half-complex packed form.

		to[0] = temp[0];			// DC term
		to[1] = temp[(size+1)/2];	// Nyquest term

		for (unsigned int i = 1; i*2 < size; ++i)
			to[i*2] = temp[i];

		for (unsigned int i = 1; i*2+1 < size; ++i)
			to[i*2+1] = temp[size-i];

		delete[] temp;
	}
}


//-----------------------------------------------------------------------------
// 
//! \brief Performs an out-of-place forward FFT on real data.
//!
//! The resulting frequency domain data is not scaled.
//!
//! \note This function executes in O(n*log(n)) time for all values of n,
//! whether n is a power of 2 or not. However, power of 2 sizes will be
//! quicker.
//!
//! \param from the time domain input data. This data is unchanged.
//! \param fromStride the stride of the input data.
//! \param to the frequency domain output data.
//! \param toStride the stride of the output data.
//! \param n the number of samples.
//!
//! The DC level is returned in to[0] and the nyquest term is returned in to[1].
//! The fundamental frequency and the harmonics are returned in to[2] and higher.
//
//-----------------------------------------------------------------------------

void V215Fft::Fft(const double *from, unsigned int fromStride,
               double *to, unsigned int toStride, unsigned int size) const
{
	// No-op if size equals 0.

	if (size == 1)
		to[0] = from[0];
	else if (size >= 2)
	{
		double *temp = new double[size];

		// Do the FFT.

		rfftw(GetRealForwardPlan(size), 1, const_cast<double *>(from), fromStride, 0, temp, 1, 0);

		// Convert from FFTw's half-complex packed form.

		to[0] = temp[0];			// DC term
		to[toStride] = 0.0;			// DC term
		to[size*toStride] = temp[(size+1)/2];	// Nyquest term
		to[size*toStride+1] = 0.0;

		for (unsigned int i = 1; i*2 < size; ++i)
			to[i*2*toStride] = temp[i];

		for (unsigned int i = 1; i*2+1 < size; ++i)
			to[(i*2+1)*toStride] = temp[size-i];

		delete[] temp;
	}
}


//-----------------------------------------------------------------------------
// 
//! \brief Performs an out-of-place forward FFT on complex data.
//!
//! The resulting frequency domain data is not scaled.
//!
//! \note This function executes in O(n*log(n)) time for all values of n,
//! whether n is a power of 2 or not. However, power of 2 sizes will be
//! quicker.
//!
//! \param from the time domain input data. This data is unchanged.
//! \param to the frequency domain output data.
//! \param size the number of complex samples.
// 
//-----------------------------------------------------------------------------

void V215Fft::Fft(const std::complex<double> *from, std::complex<double> *to, unsigned int size) const
{
	fftw_one(GetComplexForwardPlan(size), const_cast<fftw_complex *>((const fftw_complex *)from), (fftw_complex *)to);
}

//-----------------------------------------------------------------------------
//
//! \brief Performs an out-of-place forward FFT on complex data with strides and multiple transforms.
//!
//! The resulting frequency domain data is not scaled.
//!
//! \note This function executes in O(n*log(n)) time for all values of n,
//! whether n is a power of 2 or not. However, power of 2 sizes will be quicker.
//!
//! \param from the time domain input data. This data is unchanged.
//! \param to the frequency domain output data.
//! \param size the number of complex samples.
//! \param fromStride the stride of the input data.
//! \param toStride the stride of the output data.
//! \param howMany the number of transforms.
//! \param fromDistance the distance between input data sets.
//! \param toDistance the distance of the output data sets.
//
//-----------------------------------------------------------------------------
void V215Fft::Fft(const std::complex<double> *from, std::complex<double> *to, unsigned int size, unsigned int fromStride, unsigned int toStride, unsigned int howMany, unsigned int fromDistance, unsigned int toDistance) const
{
	fftw(GetComplexForwardPlan(size), howMany,
       const_cast<fftw_complex *>((const fftw_complex *)from), fromStride, fromDistance,
       (fftw_complex *)to, toStride, toDistance);
}

//-----------------------------------------------------------------------------
// 
//! \brief Performs an out-of-place reverse FFT on real data.
//!
//! \note This function executes in O(n*log(n)) time for all values of n,
//! whether n is a power of 2 or not. However, power of 2 sizes will be
//! quicker.
//!
//! \param from the frequency domain input data. This data is unchanged.
//! \param to the time domain output data.
//! \param n the number of samples.
//!
//! The DC level is input in from[0] and the nyquest term is input in from[1].
//! The fundamental frequency and the harmonics are input in from[2] and higher.
// 
//-----------------------------------------------------------------------------

void V215Fft::InverseFft(const double *from, double *to, unsigned int size) const
{
	// No-op if size equals 0.

	if (size == 1)
		to[0] = from[0];
	else if (size >= 2)
	{
		double *tmp = new double[size];

		// Convert into FFTw's half-complex packed form.

		tmp[0]          = from[0];
		tmp[(size+1)/2] = from[1];

		for (unsigned int i = 1; i*2 < size; ++i)
			tmp[i] = from[i*2]/2.0;

		for (unsigned int i = 1; i*2+1 < size; ++i)
			tmp[size-i] = from[i*2+1]/2.0;

		// Do the FFT.

		rfftw_one(GetRealBackwardPlan(size), tmp, to);

		delete[] tmp;
	}
}


//-----------------------------------------------------------------------------
// 
//! \brief Performs an out-of-place reverse FFT on real data.
//!
//! \note This function executes in O(n*log(n)) time for all values of n,
//! whether n is a power of 2 or not. However, power of 2 sizes will be
//! quicker.
//!
//! \param from the frequency domain input data. This data is unchanged.
//! \param fromStride the stride of the input data.
//! \param to the time domain output data.
//! \param toStride the stride of the output data.
//! \param n the number of samples.
//!
//! The DC level is input in from[0] and the nyquest term is input in from[1].
//! The fundamental frequency and the harmonics are input in from[2] and higher.
// 
//-----------------------------------------------------------------------------

void V215Fft::InverseFft(const double *from, unsigned int fromStride,
                      double *to, unsigned int toStride, unsigned int size) const
{
	// No-op if size equals 0.

	if (size == 1)
		to[0] = from[0];
	else if (size >= 2)
	{
		double *tmp = new double[size+2];

		// Convert into FFTw's half-complex packed form.

		tmp[0]          = from[0]/size;
		tmp[(size+1)/2] = from[size*fromStride]/size;

		for (unsigned int i = 1; i*2 < size; ++i)
			tmp[i] = from[i*2*fromStride]/size;

		for (unsigned int i = 1; i*2+1 < size; ++i)
			tmp[size-i] = from[(i*2+1)*fromStride]/size;

		// Do the FFT.

		rfftw(GetRealBackwardPlan(size), 1, tmp, 1, 0, to, toStride, 0);

		delete[] tmp;
	}
}


//-----------------------------------------------------------------------------
// 
//! \brief Performs an out-of-place reverse FFT on complex data.
//!
//! \note This function executes in O(n*log(n)) time for all values of n,
//! whether n is a power of 2 or not. However, power of 2 sizes will be
//! quicker.
//!
//! \param from the frequency domain input data. This data is unchanged.
//! \param to the time domain output data.
//! \param n the number of complex samples.
//
//-----------------------------------------------------------------------------

void V215Fft::InverseFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size) const
{
	fftw_one(GetComplexBackwardPlan(size), const_cast<fftw_complex *>((const fftw_complex *)from), (fftw_complex *)to);
}


//-----------------------------------------------------------------------------
// 
//! \brief Performs an out-of-place forward FFT on real data.
//!
//! The resulting frequency domain data is scaled (divided) by the number of
//! samples.
//!
//! \note This function executes in O(n*log(n)) time for all values of n,
//! whether n is a power of 2 or not. However, power of 2 sizes will be
//! quicker.
//!
//! \param from the time domain input data. This data is unchanged.
//! \param to the frequency domain output data.
//! \param n the number of samples.
//!
//! The DC level is returned in to[0] and the nyquest term is returned in to[1].
//! The fundamental frequency and the harmonics are returned in to[2] and higher.
//
//-----------------------------------------------------------------------------

void V215Fft::ScaledFft(const double *from, double *to, unsigned int size) const
{
	// No-op if size equals 0.

	if (size == 1)
		to[0] = from[0];
	else if (size >= 2)
	{
		double *tmp = new double[size];

		// Do the FFT.

		rfftw_one(GetRealForwardPlan(size), const_cast<double *>(from), tmp);

		// Convert from FFTw's half-complex packed form and also scale the results.

		to[0] = tmp[0] / size;			// DC term
		to[1] = tmp[(size+1)/2] / size;	// Nyquest term

		for (unsigned int i = 1; i*2 < size; ++i)
			to[i*2] = tmp[i] * 2.0 / size;

		for (unsigned int i = 1; i*2+1 < size; ++i)
			to[i*2+1] = tmp[size-i] * 2.0 / size;

		delete[] tmp;
	}
}


//-----------------------------------------------------------------------------
// 
//! \brief Performs an out-of-place forward FFT on complex data.
//!
//! The resulting frequency domain data is scaled (divided) by the number of
//! samples.
//!
//! \note This function executes in O(n*log(n)) time for all values of n,
//! whether n is a power of 2 or not. However, power of 2 sizes will be
//! quicker.
//!
//! \param from the time domain input data. This data is unchanged.
//! \param to the frequency domain output data.
//! \param size the number of complex samples.
// 
//-----------------------------------------------------------------------------

void V215Fft::ScaledFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size) const
{
	// Do the FFT.

	Fft(from, to, size);

	// Scale the results.

	for (unsigned int i = 0; i < size; ++i)
	{
		to[i] /= size;
	}
}

//-----------------------------------------------------------------------------
//
//! \brief Performs an out-of-place forward FFT on complex data with strides and multiple transforms.
//!
//! The resulting frequency domain data is scaled (divided) by the number of samples.
//!
//! \note This function executes in O(n*log(n)) time for all values of n,
//! whether n is a power of 2 or not. However, power of 2 sizes will be quicker.
//!
//! \param from the time domain input data. This data is unchanged.
//! \param to the frequency domain output data.
//! \param size the number of complex samples.
//! \param fromStride the stride of the input data.
//! \param toStride the stride of the output data.
//! \param howMany the number of transforms.
//! \param fromDistance the distance between input data sets.
//! \param toDistance the distance of the output data sets.
//
//-----------------------------------------------------------------------------
void V215Fft::ScaledFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size, unsigned int fromStride, unsigned int toStride, unsigned int howMany, unsigned int fromDistance, unsigned int toDistance) const
{
	// Do the FFT.
	Fft(from, to, size, fromStride, toStride, howMany, fromDistance, toDistance);

	// Scale the results.
	double const scaleFactor(1.0 / size);
	for (unsigned int hdx(0), ddx(0); hdx < howMany; ++hdx, ddx += toDistance)
		for (unsigned int ndx(0), sdx(0); ndx < size; ++ndx, sdx += toStride)
			to[sdx + ddx] *= scaleFactor;
}


//-----------------------------------------------------------------------------
//
//! \brief Performs an out-of-place forward FFT on real data, returning the
//! magnitude of the result.
//!
//! The first element of the result is the absolute value of the DC component
//! of the input signal. Subsequent values are the amplitudes (the square root
//! of the sum of squares of the cosine and sine components) of the
//! fundamental analysis frequency and its harmonics, ordered by frequency.
//! The last element is the magnitude of the nyquest frequency.
//!
//! \note This function executes in O(n*log(n)) time for all values of n,
//! whether n is a power of 2 or not. However, power of 2 sizes will be
//! quicker.
//!
//! \param from the time domain input data. This data is unchanged.
//! \param to the frequency domain output data. The size of the array must be
//! at least (n/2)+1.
//! \param size the number of samples.
// 
//-----------------------------------------------------------------------------

void V215Fft::FftMagnitude(const double *from, double *to, unsigned int size) const
{
	if (size == 1)
		to[0] = fabs(from[0]);
	else if (size >= 2)
	{
		double *temp = new double[size];

		Fft(from, temp, size);

		to[0]      = fabs(temp[0]) / size;	// Dc term.
		to[size/2] = fabs(temp[1]) / size;	// Nyquest term.

		for (unsigned i = 1; i*2 < size-1; ++i)
			to[i] = sqrt(temp[i*2]*temp[i*2] + temp[i*2+1]*temp[i*2+1]) * 2.0 / size;

		delete[] temp;
	}
}

//-----------------------------------------------------------------------------
//
//! \brief Performs an out-of-place forward FFT on real data, returning the
//! power of the result.
//!
//! The first element of the result is the square of the absolute value of the
//! DC component of the input signal. Subsequent values are the amplitudes
//! (power conent into a 1 Ohm load) of the sum of squares of the cosine and
//! sine components) of the fundamental analysis frequency and its harmonics,
//! ordered by frequency. The last element is the power of the nyquest
//! frequency.
//!
//! \note This function executes in O(n*log(n)) time for all values of n,
//! whether n is a power of 2 or not. However, power of 2 sizes will be
//! quicker.
//!
//! \param from the time domain input data. This data is unchanged.
//! \param to the frequency domain output data. The size of the array must be
//! at least (n/2)+1.
//! \param size the number of samples.
// 
//-----------------------------------------------------------------------------


void V215Fft::FftPower(const double *from, double *to, unsigned int size) const
{
	if (size == 1)
		to[0] = from[0] * from[0];
	else if (size >= 2)
	{
		double *temp = new double[size];

		Fft(from, temp, size);

		to[0]      = (temp[0]/size) * (temp[0]/size);	// Dc term.
		to[size/2] = (temp[1]/size) * (temp[1]/size);	// Nyquest term.

		for (unsigned i = 1; i*2 < size-1; ++i)
			to[i] = (temp[i*2]/size) * (temp[i*2]/size) * 4.0 + (temp[i*2+1]/size) * (temp[i*2+1])/size * 4.0;

		delete[] temp;
	}
}
//-----------------------------------------------------------------------------
// 
//! \brief Performs an out-of-place forward FFT on complex data, returning the
//! power of result.
//!
//! The resulting frequency domain data is scaled (divided) by the number of
//! samples.
//!
//! \note This function executes in O(n*log(n)) time for all values of n,
//! whether n is a power of 2 or not. However, power of 2 sizes will be
//! quicker.
//!
//! \param from the time domain input data. This data is unchanged.
//! \param to the power of signal domain output data.
//! \param size the number of complex samples * 2.
// 
//-----------------------------------------------------------------------------

void V215Fft::FftComplexPower(const double *from, double *to, unsigned int size) const
{
	unsigned samples = size/2;
	std::complex<double> *temp = new std::complex<double>[samples];
	Fft((const std::complex<double> *) from, temp,samples);
	for (unsigned i = 0; i < samples; i++)
	{
		to[i] = ((temp[i].real() * temp[i].real()) + (temp[i].imag() * temp[i].imag()))/samples/samples;     
	}
	delete [] temp;
}

//-----------------------------------------------------------------------------
//
//! \brief Performs a limited discrete fourier transform on real input data.
//!
//! The results array is filled in using the following scheme:
//! result[0] = peak amplitude of the 1st harmonic of the test tone
//! result[1] = peak sine amplitude of the 1st harmonic
//! result[2] = peak cosine amplitude of the 1st harmonic
//! result[3] = peak amplitude of the 2st harmonic of the test tone
//! result[4] = peak sine amplitude of the 2st harmonic
//! result[5] = peak cosine amplitude of the 2st harmonic
//! etc. etc.
//!
//! \param dataStart points to the first element in the array.
//! \param dataEnd points to one element past the last element in the array
//! \param cycles is the number of cycles of the base tone in the input signal.
//! This is usually the signal frequency divided by the sampling frequency.
//! \param numResults is the number of harmonic spectrums to calculate.
//! \signalRms returns the total signal RMS * sqrt(2).
//! \nonHarmonicRms returns the RMS of the non-harmonic noise * sqrt(2).
//! \dcVoltage returns the D.C. offset voltage of the input signal.
//! \results returns the harmonic information. The length of this array must
//! be equal to numResults * 3.
//!
//! \note the signalRms and nonHarmonicRms return values may look unusual,
//! but they match what an FFT would return.
//
//-----------------------------------------------------------------------------

void V215Fft::DftHarmonics(const double *data, unsigned int size, unsigned int bin, unsigned int numResults, 
                           double &signalRms, double &nonHarmonicRms, double &dcVoltage, double *results) const
{
	if (size < 2)
		return;

	double *temp = new double[size];

	Fft(data, temp, size);

	dcVoltage = temp[0] / size;
	temp[0] = 0.0;	// Dc term.

	double signalSqr = 0.0;
	for (unsigned int i = 0; i < size;  i += 2)
		signalSqr += temp[i]*temp[i] + temp[i+1]*temp[i+1];

	signalRms = sqrt(signalSqr)*2.0 / size;

	for (unsigned int i = 1; i <= numResults; ++i)
	{
		unsigned int index = i*bin;

		if (index*2+1 < size)
		{
			double real = temp[index*2];
			double imag = temp[index*2+1];
			double combined = sqrt(real*real + imag*imag);

			*(results++) = combined / (size/2);
			*(results++) = imag / (size/2);
			*(results++) = real / (size/2);

			temp[index*2]   = 0.0;
			temp[index*2+1] = 0.0;
		}
	}

	double noiseSqr = 0.0;
	for (unsigned int i = 0; i < size; ++i)
		noiseSqr += temp[i] * temp[i];

	nonHarmonicRms = sqrt(noiseSqr)*2.0 / size;

	delete[] temp;
}


//-----------------------------------------------------------------------------
//
//! \brief Fourier voltmeter.
//!
//! This function returns the cosine and sine amplitudes of the specified
//! harmonic of the time-domain input signal.
//!
//! \param dataStart points to the first element in the array.
//! \param dataEnd points to one element past the last element in the array.
//! \param harmonic which harmonic to measure.
//! \cosine returns the cosine amplitude.
//! \sine returns the sine amplitude.
//!
//! \note if harmonic is 0, then the dc offset is returned in the cosine
//! result.
// 
//-----------------------------------------------------------------------------

void V215Fft::Fvm(const double *dataBegin, const double *dataEnd, unsigned int harmonic, double &cosine, double &sine) const
{
	const double size = dataEnd - dataBegin;

	// Initialize the sine and cosine recurrence.

	double theta = M_PI * 2.0 * harmonic / size;
	double wpr = cos(theta);
	double wpi = sin(theta);
	double wr = 1.0;
	double wi = 0.0;

	// Lets go...

	double c = 0.0;
	double s = 0.0;

	for (const double *ptr = dataBegin; ptr != dataEnd; ++ptr)
	{
		// Calculate this step.

		c += (wr * (double)(*ptr));
		s += (wi * (double)(*ptr));

		// Iterate the trigonometric recurrence.

		double wtemp = wr;
		wr = wr*wpr + wi*wpi;
		wi = wi*wpr - wtemp*wpi;
	}

	// Scale the results. If no harmonic was requested, then we are just calculating the DC offset.
	// This is a simple average of all the input data, so we don't need the gain factor.

	double gain = harmonic ? 2.0 : 1.0;

	cosine = c * gain / size;
	sine   = s * gain / size;
}

