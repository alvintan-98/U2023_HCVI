
#ifndef CSLinear_H
#define CSLinear_H

 /*=======================================================*
                                                         |
    Copyright (C) 2000, Modulation Instruments, Inc.     |
    7606 N Union Blvd                                    |
    Colorado Springs, CO 80920                           |
                                                         |
    All rights reserved.                                 |
    The source code contained in this file is a          |
    proprietary trade secret of Modulation Instruments   |
    No part of this program may be copied,               |
    transmitted, or duplicated by any means without      |
    prior written approval of Modulation Instruments     |
                                                         |
  *=======================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"

/*============================================================*
   Array multiply
   dest = source1*source2
   This requires that type T has a *= operator
 *============================================================*/

template <class T> void CSMultiplyT(
    T* dest,                // (Output) dest vector
    const T* source1,       // (Input) source vector 1
    const T* source2,       // (Input) source vector 2
    int nElements           // (Input) length of arrays
)
{
    for (int i=0; i<nElements; i++)
    {
        *dest = *source1 * *source2;
        dest++;
        source1++;
        source2++;
    }
}



inline void CSMultiply(
    float* dest,            // (Output) dest vector
    const float* source1,   // (Input) source vector 1
    const float* source2,   // (Input) source vector 2
    int nElements           // (Input) length of arrays
)
{
#ifdef NSP
    // do some NSP call
#else
    CSMultiplyT<float>(dest, source1, source2, nElements);
#endif
}



inline void CSMultiply(
    double* dest,            // (Output) dest vector
    const double* source1,   // (Input) source vector 1
    const double* source2,   // (Input) source vector 2
    int nElements           // (Input) length of arrays
)
{
#ifdef NSP
    // do some NSP call
#else
    CSMultiplyT<double>(dest, source1, source2, nElements);
#endif
}



/*============================================================*
   Inplace Array multiply
   source1 = source1*source2
   This requires that type T has a *= operator
 *============================================================*/

template <class T> void CSMultiplyT(
    T* source1,       // (Input) source vector 1
    const T* source2,       // (Input) source vector 2
    int nElements           // (Input) length of arrays
)
{
    for (int i=0; i<nElements; i++)
    {
        *source1 *= *source2;
        source1++;
        source2++;
    }
}



inline void CSMultiply(
    float* source1,   // (Input) source vector 1
    const float* source2,   // (Input) source vector 2
    int nElements           // (Input) length of arrays
)
{
#ifdef NSP
    // do some NSP call
#else
    CSMultiplyT<float>(source1, source2, nElements);
#endif
}



inline void CSMultiply(
    double* source1,   // (Input) source vector 1
    const double* source2,   // (Input) source vector 2
    int nElements           // (Input) length of arrays
)
{
#ifdef NSP
    // do some NSP call
#else
    CSMultiplyT<double>(source1, source2, nElements);
#endif
}



/*============================================================*
   Array scalar multiply
   dest = source*value
   This requires that type T has a *= operator
 *============================================================*/

template <class T> void CSMultiplyT(
    T* dest,            // (Output) source and dest vector
    const T* source,    // (Input) source and dest vector
    T scale,            // (Input) scale value
    int nElements       // (Input) length of arrays
)
{
    for (int i=0; i<nElements; i++)
    {
        *dest = *source * scale;
        source++;
        dest++;
    }
}



/*============================================================*
    Magnitude of a vector
    This requires that type T has a:
        * operator,
        initializer of zero
        division by integer
 *============================================================*/

template <class T> T CSMagnitudeT(
    const T* vec,       // (Input) source vector
    int nElements       // (Input) length of arrays
)
{
    T sum(0);
    for (int i=0; i<nElements; i++)
    {
        sum += (*vec * *vec);
        vec++;
    }
    return sum/nElements;
}



/*============================================================*
    Multiply two complex vector which are store as separate
    real and imaginary vectors
    array1 = array1*array2
 *============================================================*/

inline void CSComplexMultiply(
    float*  real1,
    float*  image1,
	float*  real2,
    float*  image2,
    CSInt32 nElements
)
{
	for(int i=0; i<nElements; i++)
    {
		float rl1 = *real1;
		float im1 = *image1;
		float rl2 = *real2;
		float im2 = *image2;

		*real1=rl1*rl2-im1*im2;
		*image1=rl1*im2+im1*rl2;

		real1++;
		image1++;
		real2++;
		image2++;
	}
}

#endif

