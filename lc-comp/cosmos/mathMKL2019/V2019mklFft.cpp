#include <map>
#include <tuple>
#include <string.h>
#include <iostream>
#include <iomanip>
#include <pthread.h>
#include <complex>

#include "fftw3.h"
#include "FftPlugin.h"
#include "cosmlib/thread_support/Mutex.h"

#define MKL_Complex8 std::complex<float>
#define MKL_Complex16 std::complex<double>
#define LOCK 0

#include "mkl_service.h"
#include "mkl_dfti.h"

// examples of debug flags with code in @@/.../dlam_U1909_RFTTR_185046/5
#define MKL_DWNSMPLD 1 // 0: new/delete (unsafe); 1:unique_ptr<Cplx[]>; 2:unique_ptr<CplxList>;
//#define DEBUG_TIME
#ifdef MKL_DWNSMPLD
#include <memory>
#endif
#ifdef DEBUG_TIME
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"
#endif

using namespace LTXC;
using Cplx     = std::complex<double>;
using CplxList = std::vector<Cplx>;

namespace {

    class MklFft : public Cosmos::FftHandle { // A singleton class that provides an FFt implementation
    public:
        MklFft() {}
        virtual ~MklFft() {}
        void Fft(const double *from, double *to, unsigned int size) const;
        void Fft(const double *from, unsigned int fromStride, double *to, unsigned int toStride, unsigned int size) const;
        void Fft(const Cplx *from, Cplx *to, unsigned int size) const;
        void Fft(const Cplx *from, Cplx *to, unsigned int size, unsigned int fromStride, unsigned int toStride, unsigned int howMany, unsigned int fromDistance, unsigned int toDistance) const;
        void InverseFft(const double *from, double *to, unsigned int size) const;
        void InverseFft(const double *from, unsigned int fromStride, double *to, unsigned int toStride, unsigned int size) const;
        void InverseFft(const Cplx *from, Cplx *to, unsigned int size) const;
        void ScaledFft(const double *from, double *to, unsigned int size) const;
        void ScaledFft(const Cplx *from, Cplx *to, unsigned int size) const;
        void ScaledFft(const Cplx *from, Cplx *to, unsigned int size, unsigned int fromStride, unsigned int toStride, unsigned int howMany, unsigned int fromDistance, unsigned int toDistance) const;
        void FftMagnitude(const double *from, double *to, unsigned int size) const;
        void FftPower(const double *from, double *to, unsigned int size) const;
        void FftComplexPower(const double *from, double *to, unsigned int size) const;
        void DftHarmonics(const double *data, unsigned int size, unsigned int bin, unsigned int numResults,
                double &signalRms, double &nonHarmonicRms, double &dcVoltage, double *results) const;
        void Fvm(const double *dataBegin, const double *dataEnd, unsigned int harmonic, double &cosine, double &sine) const;

        MklFft(const MklFft&) = delete;  // No copy.
        MklFft &operator=(const MklFft&) = delete;  // No assignment.
    };
    Cosmos::FftPluginFactory<MklFft> defaultPluginFactory("MKL_V2019.5");  // The default impl installs as part of this library.

    static Cosmos::Mutex mutex;
}

///////////////////////////////////////////////////////////////////////////////
class HandleManager
{
#define MAX_HANDLES 32
    struct HandleHolder
    {
        DFTI_DESCRIPTOR_HANDLE handles[MAX_HANDLES];
        void put(DFTI_DESCRIPTOR_HANDLE handle)
        {
            numHandles +=1;
            handles[(putIndex++) % MAX_HANDLES] = handle;
        }

        DFTI_DESCRIPTOR_HANDLE get()
        {
            numHandles -=1;
            return handles[(getIndex++) % MAX_HANDLES];
        }

        bool isEmpty()
        {
            return numHandles == 0;
        }

        bool isFull()
        {
            return numHandles >= MAX_HANDLES;
        }

        HandleHolder() :
                putIndex(0), getIndex(0), numHandles(0)
        {

        }
        ~HandleHolder()
        {
            while (!isEmpty())
            {
                DftiFreeDescriptor(handles + getIndex++);
            }
        }

        int putIndex;
        int getIndex;
        int numHandles;
    };

public:
    static HandleManager* getInstance();

    DFTI_DESCRIPTOR_HANDLE AquireHandle(int dftSize, DFTI_CONFIG_VALUE dftType);
    void ReleaseHandle(int dftSize, DFTI_CONFIG_VALUE dftType, DFTI_DESCRIPTOR_HANDLE handle);
#ifdef MKL_DWNSMPLD
  DFTI_DESCRIPTOR_HANDLE AquireHandle(unsigned int dftSize, /*DFTI_CONFIG_VALUE dftType, */unsigned int howMany, unsigned int fromDistance, unsigned int toDistance);
    void ReleaseHandle(unsigned int dftSize, /*DFTI_CONFIG_VALUE dftType, */unsigned int howMany, unsigned int fromDistance, unsigned int toDistance, DFTI_DESCRIPTOR_HANDLE handle);
#else
    DFTI_DESCRIPTOR_HANDLE AquireHandle(unsigned int dftSize, DFTI_CONFIG_VALUE dftType, unsigned int fromStride, unsigned int toStride, unsigned int howMany, unsigned int fromDistance, unsigned int toDistance);
    void ReleaseHandle(unsigned int dftSize, DFTI_CONFIG_VALUE dftType, unsigned int fromStride, unsigned int toStride, unsigned int howMany, unsigned int fromDistance, unsigned int toDistance, DFTI_DESCRIPTOR_HANDLE handle);
#endif
    void Cleanup();

private:
    HandleManager();
    ~HandleManager();
    HandleManager(HandleManager const&);
    HandleManager &operator=(HandleManager const&);

    std::map<std::tuple<int, int>, HandleHolder> handleHolders; // [size, type]
#ifdef MKL_DWNSMPLD
    typedef std::map<std::tuple<unsigned, unsigned, unsigned, unsigned>, HandleHolder> HandleHolderStrideMap;
    HandleHolderStrideMap handleHolderStrides; // [size, howmany, idist, odist]
#else
    typedef std::map<std::tuple<unsigned, int, unsigned, unsigned, unsigned, unsigned, unsigned>, HandleHolder> HandleHolderStrideMap;
    HandleHolderStrideMap handleHolderStrides; // [size, type, istride, ostride, howmany, idist, odist]
#endif
    int numThreads;
};

HandleManager::HandleManager() :
        numThreads(1)
{
    static char *tmp = getenv("MKL_FFT_THREADS");
    if (tmp)
        numThreads = strtol(tmp, 0, 10);
}

HandleManager::~HandleManager()
{
    Cleanup();
}

void HandleManager::Cleanup()
{
    handleHolders.clear();
    handleHolderStrides.clear();
}

HandleManager* HandleManager::getInstance()
{
    static HandleManager* instance = new HandleManager;
    return instance;
}

DFTI_DESCRIPTOR_HANDLE HandleManager::AquireHandle(int dftSize, DFTI_CONFIG_VALUE dftType)
{
    Cosmos::Mutex::Lock lock(mutex);
    std::tuple<int, int> key(dftSize, dftType);
    HandleHolder& handleHolder = handleHolders[key];

    DFTI_DESCRIPTOR_HANDLE handle = 0;

    if (handleHolder.isEmpty())
    {

        switch (dftType)
        {
            case DFTI_REAL:
                DftiCreateDescriptor(&handle, DFTI_DOUBLE, DFTI_REAL, 1, (MKL_LONG)dftSize);
                DftiSetValue(handle, DFTI_PLACEMENT, DFTI_NOT_INPLACE);
                DftiSetValue(handle, DFTI_CONJUGATE_EVEN_STORAGE, DFTI_COMPLEX_COMPLEX);
                DftiSetValue(handle, DFTI_THREAD_LIMIT, numThreads);
                DftiCommitDescriptor(handle);
                break;

            case DFTI_COMPLEX:
                DftiCreateDescriptor(&handle, DFTI_DOUBLE, DFTI_COMPLEX, 1, (MKL_LONG)dftSize);
                DftiSetValue(handle, DFTI_PLACEMENT, DFTI_NOT_INPLACE);
                DftiSetValue(handle, DFTI_THREAD_LIMIT, numThreads);
                DftiCommitDescriptor(handle);
                break;

            default:
                break;
        }
    }
    else
        handle = handleHolder.get();
    return handle;
}

void HandleManager::ReleaseHandle(int dftSize, DFTI_CONFIG_VALUE dftType, DFTI_DESCRIPTOR_HANDLE handle)
{
    Cosmos::Mutex::Lock lock(mutex);
    std::tuple<int, int> key(dftSize, dftType);
    HandleHolder& handleHolder = handleHolders[key];

    if (handleHolder.isFull())
    {
        DftiFreeDescriptor(&handle);
    }
    else
    {
        handleHolder.put(handle);
    }
}
#ifdef MKL_DWNSMPLD
DFTI_DESCRIPTOR_HANDLE HandleManager::AquireHandle(unsigned int dftSize, /*DFTI_CONFIG_VALUE dftType, */unsigned int howMany, unsigned int fromDistance, unsigned int toDistance)
{
  Cosmos::Mutex::Lock lock(mutex);
  HandleHolderStrideMap::key_type key(dftSize, /*dftType,*/howMany, fromDistance, toDistance);
  HandleHolder &handleHolder = handleHolderStrides[key];

  DFTI_DESCRIPTOR_HANDLE handle = 0;
  if (handleHolder.isEmpty()) {
    /*switch (dftType) {
      case DFTI_COMPLEX: {*/
      // inspired from $(MKL)/interfaces/fftw2xf/wrappers/fftwnd_create_plan_specific.c:mkl_memory_layout_get()
      // examples of debug code in @@/.../dlam_U1909_RFTTR_185046/2
      DftiCreateDescriptor(&handle, DFTI_DOUBLE, DFTI_COMPLEX, 1, (MKL_LONG)dftSize);
      DftiSetValue(handle, DFTI_PLACEMENT, DFTI_NOT_INPLACE);
      DftiSetValue(handle, DFTI_THREAD_LIMIT, numThreads);
      if (howMany > 1) {
        DftiSetValue(handle, DFTI_NUMBER_OF_TRANSFORMS, howMany);
        DftiSetValue(handle, DFTI_INPUT_DISTANCE, fromDistance);
        DftiSetValue(handle, DFTI_OUTPUT_DISTANCE, toDistance);
      }
      DftiCommitDescriptor(handle);
    /*  break;
    }
    default:
      break;
    }*/
  }
  else
    handle = handleHolder.get();
  return handle;
}

void HandleManager::ReleaseHandle(unsigned int dftSize, /*DFTI_CONFIG_VALUE dftType, */unsigned int howMany, unsigned int fromDistance, unsigned int toDistance, DFTI_DESCRIPTOR_HANDLE handle)
{
  Cosmos::Mutex::Lock lock(mutex);
  HandleHolderStrideMap::key_type key(dftSize, /*dftType,*/howMany, fromDistance, toDistance);
  HandleHolder &handleHolder(handleHolderStrides[key]);

  if (handleHolder.isFull())
    DftiFreeDescriptor(&handle);
  else
    handleHolder.put(handle);
}
#else
DFTI_DESCRIPTOR_HANDLE HandleManager::AquireHandle(unsigned int dftSize, DFTI_CONFIG_VALUE dftType, unsigned int fromStride, unsigned int toStride, unsigned int howMany, unsigned int fromDistance, unsigned int toDistance)
{
  Cosmos::Mutex::Lock lock(mutex);
  HandleHolderStrideMap::key_type key(dftSize, dftType, fromStride, toStride, howMany, fromDistance, toDistance);
  HandleHolder &handleHolder = handleHolderStrides[key];

  DFTI_DESCRIPTOR_HANDLE handle = 0;
  if (handleHolder.isEmpty()) {
    switch (dftType) {
    case DFTI_COMPLEX: {
      // inspired from $(MKL)/interfaces/fftw2xf/wrappers/fftwnd_create_plan_specific.c:mkl_memory_layout_get()
      // examples of debug code in @@/.../dlam_U1909_RFTTR_185046/2
      DftiCreateDescriptor(&handle, DFTI_DOUBLE, DFTI_COMPLEX, 1, (MKL_LONG)dftSize);
      DftiSetValue(handle, DFTI_PLACEMENT, DFTI_NOT_INPLACE);
      DftiSetValue(handle, DFTI_THREAD_LIMIT, numThreads);
      MKL_LONG fStride[2] {0, fromStride};
      MKL_LONG tStride[2] {0, toStride};
      DftiSetValue(handle, DFTI_INPUT_STRIDES, fStride);
      DftiSetValue(handle, DFTI_OUTPUT_STRIDES, tStride);
      if (howMany > 1) {
        DftiSetValue(handle, DFTI_NUMBER_OF_TRANSFORMS, howMany);
        DftiSetValue(handle, DFTI_INPUT_DISTANCE, fromDistance);
        DftiSetValue(handle, DFTI_OUTPUT_DISTANCE, toDistance);
      }
      DftiCommitDescriptor(handle);
      break;
    }
    default:
      break;
    }
  }
  else
    handle = handleHolder.get();
  return handle;
}

void HandleManager::ReleaseHandle(unsigned int dftSize, DFTI_CONFIG_VALUE dftType, unsigned int fromStride, unsigned int toStride, unsigned int howMany, unsigned int fromDistance, unsigned int toDistance, DFTI_DESCRIPTOR_HANDLE handle)
{
  Cosmos::Mutex::Lock lock(mutex);
  HandleHolderStrideMap::key_type key(dftSize, dftType, fromStride, toStride, howMany, fromDistance, toDistance);
  HandleHolder &handleHolder(handleHolderStrides[key]);

  if (handleHolder.isFull())
    DftiFreeDescriptor(&handle);
  else
    handleHolder.put(handle);
}
#endif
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

void MklFft::Fft(const double *from, double *to, unsigned int size) const  //
{
#if LOCK
    Cosmos::Mutex::Lock lock(mutex);
#endif

    // No-op if size equals 0.
    if (size == 1)
        to[0] = from[0];
    else if (size >= 2)
    {
        std::vector<double> out(size + 2);
        double* data = out.data();
        DFTI_DESCRIPTOR_HANDLE handle = HandleManager::getInstance()->AquireHandle((int) size, DFTI_REAL);
        DftiComputeForward(handle, (void*) from, data);
        HandleManager::getInstance()->ReleaseHandle((int) size, DFTI_REAL, handle);
        memcpy(to, data, size * sizeof(double));
        to[1] = data[size];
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

void MklFft::Fft(const double *from, unsigned int fromStride, double *to, unsigned int toStride, unsigned int size) const  //
{

#if LOCK
    Cosmos::Mutex::Lock lock(mutex);
#endif

    // No-op if size equals 0.
    if (size == 1)
        to[0] = from[0];
    else if (size >= 2)
    {
        double *in = fftw_alloc_real(size);
        fftw_complex *out = fftw_alloc_complex(size);

        int rank = 1;
        int n[] =
                { (int) size };
        int howmany = 1;
        int idist = 1;
        int odist = 1;
        int istride = fromStride;
        int ostride = toStride;
        int *inembed = n, *onembed = n;

        fftw_plan plan = fftw_plan_many_dft_r2c(rank, n, howmany, in, inembed, istride, idist, out, onembed, ostride, odist, FFTW_ESTIMATE | FFTW_DESTROY_INPUT);

        memcpy(in, from, sizeof(double) * size);
        fftw_execute(plan);
        memcpy(to, out, sizeof(double) * size);
        to[1] = ((double*) out)[size * toStride];
        fftw_destroy_plan(plan);
        fftw_free(in);
        fftw_free(out);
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

void MklFft::Fft(const Cplx *from, Cplx *to, unsigned int size) const  //
{
#if LOCK
    Cosmos::Mutex::Lock lock(mutex);
#endif
    DFTI_DESCRIPTOR_HANDLE handle = HandleManager::getInstance()->AquireHandle((int) size, DFTI_COMPLEX);
    DftiComputeForward(handle, (void*) from, to);
    HandleManager::getInstance()->ReleaseHandle((int) size, DFTI_COMPLEX, handle);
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
void MklFft::Fft(const Cplx *from, Cplx *to, unsigned int size, unsigned int fromStride, unsigned int toStride, unsigned int howMany, unsigned int fromDistance, unsigned int toDistance) const
{
#ifdef DEBUG_TIME
  Cosmos::CpuTickTime tagStart;
#endif
#if LOCK
  Cosmos::Mutex::Lock lock(mutex);
#endif
#ifdef MKL_DWNSMPLD
  Cplx *fromPtr(const_cast<Cplx *>(from)), *toPtr(to);
  unsigned int fromDist(fromDistance);
  if (fromDist && fromDist < size)
    fromDist = size; // concat instead of interleave
  #if MKL_DWNSMPLD == 1
  std::unique_ptr<Cplx[]> fromUptr, toUptr;
  #elif MKL_DWNSMPLD == 2
  std::unique_ptr<CplxList> fromUptr, toUptr;
  #endif
  if (fromStride != 1) {
  #if MKL_DWNSMPLD == 1
    fromUptr.reset(new Cplx[size + (howMany - 1) * fromDist]);
    // ?dx: idx to original arrays ; ?dd: idx to downsampled arrays
    for (std::size_t hdx(0), ddx(0), ddd(0); hdx < howMany; ++hdx, ddx += fromDistance, ddd += fromDist)
      for (std::size_t fdx(ddx), fdd(ddd); fdd < size+ddd; fdx += fromStride, ++fdd)
        fromUptr[fdd] = from[fdx];
    fromPtr = fromUptr.get();
  #elif MKL_DWNSMPLD == 2
    fromUptr.reset(new CplxList(size + (howMany - 1) * fromDist));
    CplxList::iterator dtr, dEnd;
    // ?dx: idx to original arrays ; ?dd: idx to downsampled arrays
    for (std::size_t hdx(0), ddx(0), ddd(0); hdx < howMany; ++hdx, ddx += fromDistance, ddd += fromDist) {
      dtr = fromUptr->begin() + ddd;
      dEnd = dtr + size;
      for (std::size_t fdx(ddx); dtr != dEnd; fdx += fromStride, ++dtr)
        *dtr = from[fdx];
    }
    fromPtr = fromUptr->data();
  #else
    fromPtr = new Cplx[size + (howMany - 1) * fromDist];
    // ?dx: idx to original arrays ; ?dd: idx to downsampled arrays
    for (std::size_t hdx(0), ddx(0), ddd(0); hdx < howMany; ++hdx, ddx += fromDistance, ddd += fromDist)
      for (std::size_t fdx(ddx), fdd(ddd); fdd < size+ddd; fdx += fromStride, ++fdd)
        fromPtr[fdd] = from[fdx];
  #endif
  }
  unsigned int toDist(toDistance);
  if (toDist && toDist < size)
    toDist = size; // concat instead of interleave
  if (toStride > 1) {
  #if MKL_DWNSMPLD == 1
    toUptr.reset(new Cplx[size + (howMany - 1) * toDist]);
    toPtr = toUptr.get();
  #elif MKL_DWNSMPLD == 2
    toUptr.reset(new CplxList(size + (howMany - 1) * toDist));
    toPtr = toUptr->data();
  #else
    toPtr = new Cplx[size + (howMany - 1) * toDist];
  #endif
  }
  #ifdef DEBUG_TIME
  Cosmos::CpuTickTime tagDwnSmp;
  #endif
  DFTI_DESCRIPTOR_HANDLE handle = HandleManager::getInstance()->AquireHandle(size, /*DFTI_COMPLEX, */howMany, fromDist, toDist);
  #ifdef DEBUG_TIME
  Cosmos::CpuTickTime tagHandle;
  #endif
  DftiComputeForward(handle, (void *) fromPtr, toPtr);
  #ifdef DEBUG_TIME
  Cosmos::CpuTickTime tagCompute;
  #endif
  HandleManager::getInstance()->ReleaseHandle(size, /*DFTI_COMPLEX, */howMany, fromDist, toDist, handle);
  #ifdef DEBUG_TIME
  Cosmos::CpuTickTime tagRelease;
  #endif
  if (toStride > 1) {
  #if MKL_DWNSMPLD == 1
    for (std::size_t hdx(0), ddx(0), ddd(0); hdx < howMany; ++hdx, ddx += toDistance, ddd += toDist)
      for (std::size_t tdx(ddx), tdd(ddd); tdd < size+ddd; tdx += toStride, ++tdd)
        to[tdx] = toUptr[tdd];
  #elif MKL_DWNSMPLD == 2
    CplxList::const_iterator dtr, dEnd;
    for (std::size_t hdx(0), ddx(0), ddd(0); hdx < howMany; ++hdx, ddx += toDistance, ddd += toDist) {
      dtr = toUptr->begin() + ddd;
      dEnd = dtr + size;
      for (std::size_t tdx(ddx); dtr != dEnd; tdx += toStride, ++dtr)
        to[tdx] = *dtr;
    }
  #else
    for (std::size_t hdx(0), ddx(0), ddd(0); hdx < howMany; ++hdx, ddx += toDistance, ddd += toDist)
      for (std::size_t tdx(ddx), tdd(ddd); tdd < size+ddd; tdx += toStride, ++tdd)
        to[tdx] = toPtr[tdd];
  #endif
  }
  #if MKL_DWNSMPLD == 0
  if (fromPtr != from) delete fromPtr;
  if (  toPtr != to  ) delete   toPtr;
  #endif
  #ifdef DEBUG_TIME
    #if MKL_DWNSMPLD == 1 || MKL_DWNSMPLD == 2
  fromUptr.release();
    toUptr.release();
    #endif
  Cosmos::CpuTickTime tagEnd;
  std::cout<<"total,"<<Cosmos::SecondsValue(tagEnd.time(tagStart))
           <<", dwns,"<<Cosmos::SecondsValue(tagDwnSmp.time(tagStart))
           <<", acqh,"<<Cosmos::SecondsValue(tagHandle.time(tagDwnSmp))
           <<", comp,"<<Cosmos::SecondsValue(tagCompute.time(tagHandle))
           <<", relh,"<<Cosmos::SecondsValue(tagRelease.time(tagCompute))
           <<", upsm,"<<Cosmos::SecondsValue(tagEnd.time(tagRelease))
           <<std::endl;
  #endif
#else
  // examples of debug code in @@/.../dlam_U1909_RFTTR_185046/2
  DFTI_DESCRIPTOR_HANDLE handle = HandleManager::getInstance()->AquireHandle(size, DFTI_COMPLEX, fromStride, toStride, howMany, fromDistance, toDistance);
  #ifdef DEBUG_TIME
  Cosmos::CpuTickTime tagHandle;
  #endif
  DftiComputeForward(handle, (void*) from, to);
  #ifdef DEBUG_TIME
  Cosmos::CpuTickTime tagCompute;
  #endif
  HandleManager::getInstance()->ReleaseHandle(size, DFTI_COMPLEX, fromStride, toStride, howMany, fromDistance, toDistance, handle);
  #ifdef DEBUG_TIME
  Cosmos::CpuTickTime tagEnd;
  std::cout<<"total,"<<Cosmos::SecondsValue(tagEnd.time(tagStart))
           <<", acqh,"<<Cosmos::SecondsValue(tagHandle.time(tagStart))
           <<", comp,"<<Cosmos::SecondsValue(tagCompute.time(tagHandle))
           <<", relh,"<<Cosmos::SecondsValue(tagEnd.time(tagCompute))
           <<std::endl;
  #endif
#endif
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

void MklFft::InverseFft(const double *from, double *to, unsigned int size) const  //
{
#if LOCK
    Cosmos::Mutex::Lock lock(mutex);
#endif
    // No-op if size equals 0.
    if (size == 1)
        to[0] = from[0];
    else if (size >= 2)
    {
        std::vector<double> in(size + 2);
        double* data = in.data();
        for (size_t i = 0; i < size; i++)
        {
            data[i] = from[i] / 2.0;
        }
        data[0] = from[0];
        data[1] = 0;
        data[size] = from[1];
        data[size + 1] = 0;

        DFTI_DESCRIPTOR_HANDLE handle = HandleManager::getInstance()->AquireHandle((int) size, DFTI_REAL);
        DftiComputeBackward(handle, in.data(), (void*) to);
        HandleManager::getInstance()->ReleaseHandle((int) size, DFTI_REAL, handle);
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

void MklFft::InverseFft(const double *from, unsigned int fromStride, double *to, unsigned int toStride, unsigned int size) const  //
{

#if LOCK
    Cosmos::Mutex::Lock lock(mutex);
#endif

    // No-op if size equals 0.

    if (size == 1)
        to[0] = from[0];
    else if (size >= 2)
    {

        double *out = fftw_alloc_real(size);
        fftw_complex *in = fftw_alloc_complex(size);

        int rank = 1;
        int n[] =
                { (int) size };
        int howmany = 1;
        int idist = 1;
        int odist = 1;
        int istride = fromStride;
        int ostride = toStride;
        int *inembed = n, *onembed = n;

        fftw_plan plan = fftw_plan_many_dft_c2r(rank, n, howmany, in, inembed, istride, idist, out, onembed, ostride, odist, FFTW_ESTIMATE | FFTW_DESTROY_INPUT);

        memcpy(in, from, sizeof(double) * size);
        fftw_execute(plan);

        for (size_t i = 0; i < size; i++)
        {
            to[i] = ((double*) out)[i] / size;
        }

        fftw_destroy_plan(plan);
        fftw_free(in);
        fftw_free(out);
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

void MklFft::InverseFft(const Cplx *from, Cplx *to, unsigned int size) const  //
{
#if LOCK
    Cosmos::Mutex::Lock lock(mutex);
#endif

    DFTI_DESCRIPTOR_HANDLE handle = HandleManager::getInstance()->AquireHandle((int) size, DFTI_COMPLEX);
    DftiComputeBackward(handle, (void*) from, to);
    HandleManager::getInstance()->ReleaseHandle((int) size, DFTI_COMPLEX, handle);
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

void MklFft::ScaledFft(const double *from, double *to, unsigned int size) const  //
{
#if LOCK
    Cosmos::Mutex::Lock lock(mutex);
#endif
    // No-op if size equals 0.
    if (size == 1)
        to[0] = from[0];
    else if (size >= 2)
    {
        std::vector<double> out(size + 2);
        double* data = out.data();
        DFTI_DESCRIPTOR_HANDLE handle = HandleManager::getInstance()->AquireHandle((int) size, DFTI_REAL);
        DftiComputeForward(handle, (void*) from, data);
        HandleManager::getInstance()->ReleaseHandle((int) size, DFTI_REAL, handle);

        double scaleFactor = 2.0 / size;
        for (unsigned int i = 2; i < size; ++i)
        {
            to[i] = data[i] * scaleFactor;
        }
        to[0] = data[0] / size;
        to[1] = data[size] / size;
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
void MklFft::ScaledFft(const Cplx *from, Cplx *to, unsigned int size) const  //
{
    // Do the FFT.
    MklFft::Fft(from, to, size);

    // Scale the results.
    double scaleFactor = 1. / size;
#if 0
    for (unsigned int i = 0; i < size * 2; ++i)
        ((double*) to)[i] *= scaleFactor;
#else
    for (unsigned int i = 0; i < size; ++i)
        to[i] *= scaleFactor;
#endif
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
void MklFft::ScaledFft(const Cplx *from, Cplx *to, unsigned int size, unsigned int fromStride, unsigned int toStride, unsigned int howMany, unsigned int fromDistance, unsigned int toDistance) const
{
    // Do the FFT.
    MklFft::Fft(from, to, size, fromStride, toStride, howMany, fromDistance, toDistance);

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
void MklFft::FftMagnitude(const double *from, double *to, unsigned int size) const  //
{

#if LOCK
    Cosmos::Mutex::Lock lock(mutex);
#endif
    if (size == 1)
        to[0] = fabs(from[0]);
    else if (size >= 2)
    {
        double *data = new double[size + 2];

        DFTI_DESCRIPTOR_HANDLE handle = HandleManager::getInstance()->AquireHandle((int) size, DFTI_REAL);
        DftiComputeForward(handle, (void*) from, (void*) data);
        HandleManager::getInstance()->ReleaseHandle((int) size, DFTI_REAL, handle);

        double scaleFactor = 2.0 / size;
        for (unsigned i = 1; i * 2 < size - 1; ++i)
        {
            double real = data[i * 2];
            double imag = data[i * 2 + 1];
            to[i] = sqrt(real * real + imag * imag) * scaleFactor;
        }

        to[0] = fabs(data[0]) / size;            // Dc term.
        to[size / 2] = fabs(data[size]) / size;  // Nyquest term.

        delete[] data;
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

void MklFft::FftPower(const double *from, double *to, unsigned int size) const  //
{

#if LOCK
    Cosmos::Mutex::Lock lock(mutex);
#endif

    if (size == 1)
        to[0] = from[0] * from[0];
    else if (size >= 2)
    {
        double *data = new double[size + 2];

        DFTI_DESCRIPTOR_HANDLE handle = HandleManager::getInstance()->AquireHandle((int) size, DFTI_REAL);
        DftiComputeForward(handle, (void*) from, (void*) data);
        HandleManager::getInstance()->ReleaseHandle((int) size, DFTI_REAL, handle);

        double pow2size = double(size) * size;
        double scaleFactor = 4.0 / pow2size;

        for (unsigned i = 1; i * 2 < size - 1; ++i)
        {
            double real = data[i * 2];
            double imag = data[i * 2 + 1];
            to[i] = (real * real + imag * imag) * scaleFactor;
        }

        to[0] = data[0] * data[0] / pow2size;            // Dc term.
        to[size / 2] = data[size] * data[size] / pow2size;  // Nyquest term.

        delete[] data;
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

void MklFft::FftComplexPower(const double *from, double *to, unsigned int size) const  //
{

#if LOCK
    Cosmos::Mutex::Lock lock(mutex);
#endif

    unsigned samples = size / 2;
    double *data = new double[size];
    MklFft::Fft((const Cplx *) from, (Cplx *) data, samples);

    double scaleFactor = 1.0 / ((double)samples * samples);

    for (unsigned i = 0; i < samples; i++)
    {
        double real = data[i * 2];
        double imag = data[i * 2 + 1];
        to[i] = (real * real + imag * imag) * scaleFactor;
    }
    delete[] data;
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

void MklFft::DftHarmonics(const double *data, unsigned int size, unsigned int bin, unsigned int numResults, double &signalRms, double &nonHarmonicRms, double &dcVoltage, double *results) const  //
{
    if (size < 2)
        return;

    double *temp = new double[size];

    MklFft::Fft(data, temp, size);

    dcVoltage = temp[0] / size;
    temp[0] = 0.0;	// Dc term.

    double signalSqr = 0.0;
    for (unsigned int i = 0; i < size; i += 2)
        signalSqr += temp[i] * temp[i] + temp[i + 1] * temp[i + 1];

    signalRms = sqrt(signalSqr) * 2.0 / size;

    for (unsigned int i = 1; i <= numResults; ++i)
    {
        unsigned int index = i * bin;

        if (index * 2 + 1 < size)
        {
            double real = temp[index * 2];
            double imag = temp[index * 2 + 1];
            double combined = sqrt(real * real + imag * imag);

            *(results++) = combined / (size / 2);
            *(results++) = imag / (size / 2);
            *(results++) = real / (size / 2);

            temp[index * 2] = 0.0;
            temp[index * 2 + 1] = 0.0;
        }
    }

    double noiseSqr = 0.0;
    for (unsigned int i = 0; i < size; ++i)
        noiseSqr += temp[i] * temp[i];

    nonHarmonicRms = sqrt(noiseSqr) * 2.0 / size;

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

void MklFft::Fvm(const double *dataBegin, const double *dataEnd, unsigned int harmonic, double &cosine, double &sine) const  //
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

        c += (wr * (double) (*ptr));
        s += (wi * (double) (*ptr));

        // Iterate the trigonometric recurrence.

        double wtemp = wr;
        wr = wr * wpr + wi * wpi;
        wi = wi * wpr - wtemp * wpi;
    }

    // Scale the results. If no harmonic was requested, then we are just calculating the DC offset.
    // This is a simple average of all the input data, so we don't need the gain factor.

    double gain = harmonic ? 2.0 : 1.0;

    cosine = c * gain / size;
    sine = s * gain / size;
}

