#include <complex>

namespace LTXC
{
	namespace Cosmos
	{
		namespace Math
		{
			// Standard FFT algorithms. They accept non-power of 2 sizes, odd or even.

			void Fft(const double *from, double *to, unsigned int size);
			void Fft(const double *from, unsigned int fromStride,
			         double *to, unsigned int toStride, unsigned int size);
			void Fft(const std::complex<double> *from, std::complex<double> *to, unsigned int size);
			void Fft(const std::complex<double> *from, std::complex<double> *to, unsigned int size, unsigned int fromStride, unsigned int toStride = 1, unsigned int howMany = 1, unsigned int fromDistance = 0, unsigned int toDistance = 0);

			void InverseFft(const double *from, double *to, unsigned int size);
			void InverseFft(const double *from, unsigned int fromStride,
			                double *to, unsigned int toStride, unsigned int size);
			void InverseFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size);

			void ScaledFft(const double *from, double *to, unsigned int size);
			void ScaledFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size);
			void ScaledFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size, unsigned int fromStride, unsigned int toStride = 1, unsigned int howMany = 1, unsigned int fromDistance = 0, unsigned int toDistance = 0);

			void FftMagnitude(const double *from, double *to, unsigned int size);
			void FftPower(const double *from, double *to, unsigned int size);
			void FftComplexPower(const double *from, double *to, unsigned int size);

			void DftHarmonics(const double *data, unsigned int size, unsigned int bin, unsigned int numResults, double &signalRms, double &nonHarmonicRms, double &dcVoltage, double *results);
			void Fvm(const double *dataBegin, const double *dataEnd, unsigned int harmonic, double &cosine, double &sine);
		}
	}
}

