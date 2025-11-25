/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.               All Rights Reserved.  *
\*************************************************************************/
#include "FftPlugin.h" // First include to assure can compile standalone.
#include "Math.h"
#include "cosmlib/silo/Silo.h"

using namespace LTXC;
using Cosmos::FftHandle;
using Cosmos::FftManager::PluginItf;

//------------------------------------------------------------------------------------

namespace {
	Cosmos::PooledString _siloName("FftPluginFactory");
    const FftHandle *_handle(0); // Library init auto installs the default handler.
}

//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
FftHandle::FftHandle()
{
}

FftHandle::~FftHandle()
{
}

const FftHandle &FftHandle::get() 
{
    return *_handle; 
}

//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
PluginItf::PluginItf(const char *n):
    SiloFactoryInterface(Cosmos::PooledString(n), getSilo()), _drvr(0) 
{
}

PluginItf::~PluginItf()
{
}

void PluginItf::install(FftHandle *h)
{
    _drvr = h;
    installFftHandle(h);
}

//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
// Static plugin methods.
const FftHandle *PluginItf::installFftHandle(const FftHandle *newHandle) 
{
    const FftHandle *prev(_handle);
    if (newHandle != 0) _handle = newHandle; // Do not ever let handle become null.
    return prev;
}

Cosmos::Silo &PluginItf::getSilo() 
{
	return Cosmos::Silo::Manager::getSilo(_siloName);
}

const FftHandle *PluginItf::installPluginLibrary(const std::string &fftLib, bool fullPath)
{
    const FftHandle *prev(_handle);
    Cosmos::Silo::Manager::loadOnePlugin(fftLib, fullPath, false); // Load with local symbols only.
    if (_handle == prev) prev = 0; // Not a fftLibrary that we loaded.
    return prev;
}

//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
// Static global Math API's.
void Cosmos::Math::Fft(const double *from, double *to, unsigned int size)
{
    FftHandle::get().Fft(from, to, size);
}

void Cosmos::Math::Fft(const double *from, unsigned int fromStride,
               double *to, unsigned int toStride, unsigned int size)
{
    FftHandle::get().Fft(from, fromStride, to, toStride, size);
}

void Cosmos::Math::Fft(const std::complex<double> *from, std::complex<double> *to, unsigned int size)
{
    FftHandle::get().Fft(from, to, size);
}

void Cosmos::Math::Fft(const std::complex<double> *from, std::complex<double> *to, unsigned int size, unsigned int fromStride, unsigned int toStride, unsigned int howMany, unsigned int fromDistance, unsigned int toDistance)
{
    FftHandle::get().Fft(from, to, size, fromStride, toStride, howMany, fromDistance, toDistance);
}

void Cosmos::Math::InverseFft(const double *from, double *to, unsigned int size)
{
    FftHandle::get().InverseFft(from, to, size);
}

void Cosmos::Math::InverseFft(const double *from, unsigned int fromStride,
                      double *to, unsigned int toStride, unsigned int size)
{
    FftHandle::get().InverseFft(from, fromStride, to, toStride, size);
}

void Cosmos::Math::InverseFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size)
{
    FftHandle::get().InverseFft(from, to, size);
}

void Cosmos::Math::ScaledFft(const double *from, double *to, unsigned int size)
{
    FftHandle::get().ScaledFft(from, to, size);
}

void Cosmos::Math::ScaledFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size)
{
    FftHandle::get().ScaledFft(from, to, size);
}

void Cosmos::Math::ScaledFft(const std::complex<double> *from, std::complex<double> *to, unsigned int size, unsigned int fromStride, unsigned int toStride, unsigned int howMany, unsigned int fromDistance, unsigned int toDistance)
{
    FftHandle::get().ScaledFft(from, to, size, fromStride, toStride, howMany, fromDistance, toDistance);
}

void Cosmos::Math::FftMagnitude(const double *from, double *to, unsigned int size)
{
    FftHandle::get().FftMagnitude(from, to, size);
}

void Cosmos::Math::FftPower(const double *from, double *to, unsigned int size)
{
    FftHandle::get().FftPower(from, to, size);
}

void Cosmos::Math::FftComplexPower(const double *from, double *to, unsigned int size)
{
    FftHandle::get().FftComplexPower(from, to, size);
}

void Cosmos::Math::DftHarmonics(const double *data, unsigned int size, unsigned int bin, unsigned int numResults, 
                                double &signalRms, double &nonHarmonicRms, double &dcVoltage, double *results)
{
    FftHandle::get().DftHarmonics(data, size, bin, numResults, signalRms, nonHarmonicRms, dcVoltage, results);
}

void Cosmos::Math::Fvm(const double *dataBegin, const double *dataEnd, unsigned int harmonic, double &cosine, double &sine)
{
    FftHandle::get().Fvm(dataBegin, dataEnd, harmonic, cosine, sine);
}

