#include "Vp.h"
#include <complex>


void LTXC::Vp::ASin(const double* arg_from, const unsigned int Incr1, 
						 double* result_from, const unsigned int Incr2, const unsigned int Len, int* index)
{
	int errIndex = 0;
	for (unsigned int i = 0; i < Len; ++i, arg_from += Incr1, result_from += Incr2)
	{
		if (*arg_from < -1.0 || *arg_from > 1.0)
		{   
			//in an error value, program is not broken 
			*result_from = asin (0.0);
			if (*index == -1) // enable fix only first error index
				*index = errIndex;
		}
		else
		{
			*result_from = asin(*arg_from);
		}
		errIndex += Incr1; 
	}
}

void LTXC::Vp::ACos(const double* arg_from, const unsigned int Incr1,
						 double* result_from, const unsigned int Incr2, const unsigned int Len, int* index)
{
	int errIndex = 0;
	for (unsigned int i = 0; i < Len; ++i, arg_from += Incr1, result_from += Incr2)
	{
		if (*arg_from < -1.0 || *arg_from > 1.0)
		{
			//in an error value, program is not broken
			*result_from = acos (0.0);
			if (*index == -1) // enable fix only first error index
				*index = errIndex;
		}
		else
		{
			*result_from = acos(*arg_from);
		}
		errIndex += Incr1;
	}
}

void LTXC::Vp::ATan(const double* arg_from, const unsigned int Incr1, 
						 double* result_from, const unsigned int Incr2, const unsigned int Len)
{
	for (unsigned int i = 0; i < Len; ++i, arg_from += Incr1, result_from += Incr2)
	{
		*result_from = atan(*arg_from);
	}
}

void LTXC::Vp::ATan2(const double* arg1_from, const unsigned int Incr1, 
					   const double* arg2_from, const unsigned int Incr2, 
					   double* result_from, const unsigned int Incr3, const unsigned int Len)
{
	for (unsigned int i = 0; i < Len; ++i, arg1_from += Incr1, arg2_from += Incr2, result_from += Incr3)
	{
		if (*arg2_from != 0)
			*result_from = atan2(*arg1_from, *arg2_from);
	}
}

void LTXC::Vp::Cos(const double* arg_from, const unsigned int Incr1, 
						 double* result_from, const unsigned int Incr2, const unsigned int Len)
{
	for (unsigned int i = 0; i < Len; ++i, arg_from += Incr1, result_from += Incr2)
	{
		*result_from = cos(*arg_from);
	}
}

void LTXC::Vp::Sin(const double* arg_from, const unsigned int Incr1, 
						 double* result_from, const unsigned int Incr2, const unsigned int Len)
{
	for (unsigned int i = 0; i < Len; ++i, arg_from += Incr1, result_from += Incr2)
	{
		*result_from = sin(*arg_from);
	}
}

void LTXC::Vp::Tan(const double* arg_from, const unsigned int Incr1, 
						 double* result_from, const unsigned int Incr2, const unsigned int Len)
{
	for (unsigned int i = 0; i < Len; ++i, arg_from += Incr1, result_from += Incr2)
	{
		*result_from = tan(*arg_from);
	}
}

// The PhaseUnwrap function uses the following algorithm:
// t[1] = 0.0 -- internal array
// array2[1] = array1[1]
// for i = 1 to len-1 do
//        if array1[i*inc1+1] - array1[(i-1)*inc1+1] > (2p - scalar) then // or (1 - scalar)
//             t[i+1] = t[i] - 2p // or t[i+1] = t[i] - 1
//        else_if array1[i*inc1+1] - array1[(i-1)*inc1+1] < (scalar - 2p) then  // or (scalar - 1)
//             t[i+1] = t[i] + 2p // or t[i+1] = t[i] + 1
//        else
//             t[i+1] = t[i]
//        end_if
//        array2[i*inc2+1] = array1[i*inc1+1] + t[i+1]
// end_for
void LTXC::Vp::PhaseUnwrap(double fac,             /* factor for the type */
							  double scl,             /* input value */
							  const double* array1,   /* 1st input array */
							  const unsigned int i1,  /* 1st increment */
							  double* array2,         /* output input array */
							  const unsigned int i2,  /* dest increment */
							  const unsigned int el)  /* number of elements */
{
    double cor   = 0.0;
    double limit = fac - scl;

    int ii1   = i1;
    int ii2   = i2;

    double delta;

    *array2 = *array1;
    for (unsigned int i = 2; i <= el; i++)
	{
        delta = *(array1 + ii1) - *(array1 + ii1 - i1);

        if (delta > limit)
            cor -= fac;
        else if (delta < -(limit))
            cor += fac;

        *(array2 + ii2) = *(array1 + ii1) + cor;
        ii1 += i1; 
        ii2 += i2;
	}
}


