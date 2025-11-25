#include "Vp.h"
#include <complex>
using namespace std;

/** 
 * \brief calculates max of selected elements
 * \param pA pointer to begining of first input array
 * \param incr1 increment step of first input array indices.
 * \param pB pointer to begining of second input array
 * \param incr2 increment step of second input array indices.
 * \param result pointer to begining of output array
 * \param incr3 increment of output array
 * \param len number of selected elements
 */


template <class T>
void max_tp(const T* pA, unsigned int incr1,
		    const T* pB, unsigned int incr2, 
			      T* result, unsigned int incr3, unsigned int len)
{
	unsigned int i;    

	for (i = 0; i < len; i++) 
	{
		*result = max(*pA, *pB);

		pA += incr1;
		pB += incr2;
		result += incr3;
	}
}

void LTXC::Vp::Max(const int* inputFrom1, unsigned int incr1,
				     const int* inputFrom2, unsigned int incr2, 
					       int* result, unsigned int incr3, unsigned int len3)
{
	max_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}

void LTXC::Vp::Max(const unsigned int* inputFrom1, unsigned int incr1,
				     const unsigned int* inputFrom2, unsigned int incr2, 
					       unsigned int* result, unsigned int incr3, unsigned int len3)
{
	max_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}

void LTXC::Vp::Max(const double* inputFrom1, unsigned int incr1,
				     const double* inputFrom2, unsigned int incr2, 
					       double* result, unsigned int incr3, unsigned int len3)
{
	max_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}

/** 
 * \brief calculates min of selected elements
 * \param pA pointer to begining of first input array
 * \param incr1 increment step of first input array indices.
 * \param pB pointer to begining of second input array
 * \param incr2 increment step of second input array indices.
 * \param result pointer to begining of output array
 * \param incr3 increment of output array
 * \param len number of selected elements
 */
template <class T>
void min_tp(const T* pA, unsigned int incr1,
		    const T* pB, unsigned int incr2, 
			      T* result, unsigned int incr3, unsigned int len)
{
	unsigned int i;    

	for (i = 0; i < len; i++) 
	{
		*result = min(*pA, *pB);

		pA += incr1;
		pB += incr2;
		result += incr3;
	}
}

void LTXC::Vp::Min(const int* inputFrom1, unsigned int incr1,
				     const int* inputFrom2, unsigned int incr2, 
					       int* result, unsigned int incr3, unsigned int len3)
{
	min_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}

void LTXC::Vp::Min(const unsigned int* inputFrom1, unsigned int incr1,
				     const unsigned int* inputFrom2, unsigned int incr2, 
					       unsigned int* result, unsigned int incr3, unsigned int len3)
{
	min_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}

void LTXC::Vp::Min(const double* inputFrom1, unsigned int incr1,
				     const double* inputFrom2, unsigned int incr2, 
					       double* result, unsigned int incr3, unsigned int len3)
{
	min_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}
