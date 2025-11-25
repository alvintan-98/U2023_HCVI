#ifndef SPFFTW_H
#define SPFFTW_H
#define USE_NS
#if !defined(FFTW_ENABLE_FLOAT)
#define     FFTW_ENABLE_FLOAT
#endif

#undef      FFTW_NS

#include    "include/fftw.h"
#include    "include/rfftw.h"

#undef      NS
#if defined(FFTW_NS)
#  define NS FFTW_NS
#endif

#undef      FFTW_ENABLE_FLOAT

#if !defined(WIN32)
  using namespace spFFTW;
#endif
#endif

