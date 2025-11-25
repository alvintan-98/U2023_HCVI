#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.               All Rights Reserved.  *
\*************************************************************************/

/*! @file
This file contains: The FftHandle object definition. This contains the FFt API.

  Implements loadable library:  libltxcmath.so.

  Layout:

     FftHandle.h == OO Based User-level interface. Defines system FFt interface (pure-virtual).
         Provides handle to the current FFt implementation.

     Math.h == Global Static, User-level FFt interface.  Uses current FftHandle. 

  -----
   Upon loading of the ltxcmath.so library.  The default FFt methods are established.
   This assures the Math.h and FftHandle::get() methods are always valid / usable.

   System setup SW can come along during system startup and install a newer Fft library. 
   This will update the FftHandle to the latest version available / licensed for usage.
*/
#include <complex>

namespace LTXC
{
	namespace Cosmos {

		class FftHandle { // A singleton class that provides an FFt implementation
        protected:
            FftHandle();  // Only creatable by subclass.
            ~FftHandle(); // FftHandle should never be deleted. Each instance needs to live for the life of the process.
        public:
            static const FftHandle &get(); // Get access to currently installed handle.

            // All methods are pure virtual and must be implemented by handler.
            virtual void Fft(const double *from, double *to, unsigned int size) const =0;
            virtual void Fft(const double *from, unsigned int fromStride, double *to, unsigned int toStride, unsigned int size) const =0;
            virtual void Fft(const std::complex<double> *from, std::complex<double> *to, unsigned int size) const =0;
            virtual void Fft(const std::complex<double> *from, std::complex<double> *to, unsigned int size, unsigned int fromStride, unsigned int toStride = 1, unsigned int howMany = 1, unsigned int fromDistance = 0, unsigned int toDistance = 0) const =0;

            virtual void InverseFft(const double *from, double *to, unsigned int size) const =0;
            virtual void InverseFft(const double *from, unsigned int fromStride, double *to, unsigned int toStride, unsigned int size) const =0;
            virtual void InverseFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size) const =0;

            virtual void ScaledFft(const double *from, double *to, unsigned int size) const =0;
            virtual void ScaledFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size) const =0;
            virtual void ScaledFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size, unsigned int fromStride, unsigned int toStride = 1, unsigned int howMany = 1, unsigned int fromDistance = 0, unsigned int toDistance = 0) const =0;

            virtual void FftMagnitude(const double *from, double *to, unsigned int size) const =0;
            virtual void FftPower(const double *from, double *to, unsigned int size) const =0;
            virtual void FftComplexPower(const double *from, double *to, unsigned int size) const =0;
            virtual void DftHarmonics(const double *data, unsigned int size, unsigned int bin, unsigned int numResults, 
                                      double &signalRms, double &nonHarmonicRms, double &dcVoltage, double *results) const =0;
            virtual void Fvm(const double *dataBegin, const double *dataEnd, unsigned int harmonic, double &cosine, double &sine) const =0;

            FftHandle           (const FftHandle&) = delete; // No copy.
            FftHandle &operator=(const FftHandle&) = delete; // No assignment.
        };
    }
}
