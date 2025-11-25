#ifndef SPFFTW_H
#define SPFFTW_H

#if !defined(FFTW_ENABLE_FLOAT)
#define     FFTW_ENABLE_FLOAT
#endif

#include "include/fftw_mgr.h"

#undef      FFTW_ENABLE_FLOAT

#endif
