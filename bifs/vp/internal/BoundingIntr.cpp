#include "Vp.h"
#include <complex>
using namespace std;



/** 
 * \brief This procedure's output is the input pA array limited
 *  to bipolar bounds specified in pB array
 * \param pA pointer to begining of first input array
 * \param incr1 increment step of first input array indices.
 * \param pB pointer to begining of second input array
 * \param incr2 increment step of second input array indices.
 * \param result pointer to begining of output array
 * \param incr3 increment of output array
 * \param len number of output array elements
 */

template <class T>
void bnd_tp(const T* pA, unsigned int incr1,
		    const T* pB, unsigned int incr2, 
			      T* result, unsigned int incr3, unsigned int len)
{
    T      pos_val;
    T      neg_val;
    T      tmp;

	unsigned int i;    

	for (i = 0; i < len; i++) 
	{
		pos_val = ( T ) fabs(*pB);
		neg_val = -pos_val;				

		tmp = *pA;

		if (tmp > pos_val) 
		{
			*result = pos_val;
		} else if (tmp < neg_val) 
		{
			*result = neg_val;			
		} else {
			*result = tmp;
		}

		pA += incr1;
		pB += incr2;
		result += incr3;
	}
}


void LTXC::Vp::Bound(const int* inputFrom1, unsigned int incr1,
				     const int* inputFrom2, unsigned int incr2, 
					       int* result, unsigned int incr3, unsigned int len3)
{
	bnd_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}


void LTXC::Vp::Bound(const double* inputFrom1, unsigned int incr1,
				     const double* inputFrom2, unsigned int incr2, 
					       double* result, unsigned int incr3, unsigned int len3)
{
	bnd_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}



/** 
 * \brief This procedure's output is the input pA array limited
 *  to the  outside of the bipolar bounds specified in pB array
 * \param pA pointer to begining of first input array
 * \param incr1 increment step of first input array indices.
 * \param pB pointer to begining of second input array
 * \param incr2 increment step of second input array indices.
 * \param result pointer to begining of output array
 * \param incr3 increment of output array
 * \param len number of output array elements
 */

template <class T>
void ibnd_tp(const T* pA, unsigned int incr1,
		    const T* pB, unsigned int incr2, 
			      T* result, unsigned int incr3, unsigned int len)
{
    T      pos_val;
    T      neg_val;
    T      tmp;

	unsigned int i;    

	for (i = 0; i < len; i++) 
	{
		pos_val = ( T ) fabs(*pB);
		neg_val = -pos_val;

		tmp = *pA;		

		if (( T ) fabs(tmp) > pos_val) 
		{
			*result = tmp;
		} 
		else if (tmp < 0) 
		{
			*result = neg_val;
		} 
		else 
		{
			*result = pos_val;
		}

		pA += incr1;
		pB += incr2;
		result += incr3;
	}
}

void LTXC::Vp::InverseBound(const int* inputFrom1, unsigned int incr1,
				     const int* inputFrom2, unsigned int incr2, 
					       int* result, unsigned int incr3, unsigned int len3)
{
	ibnd_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}

void LTXC::Vp::InverseBound(const double* inputFrom1, unsigned int incr1,
				     const double* inputFrom2, unsigned int incr2, 
					       double* result, unsigned int incr3, unsigned int len3)
{
	ibnd_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}


/** 
 * \brief sets to selected elements lower-bounded by the given value
 * \param scl pointer to begining of first input array
 * \param pA pointer to begining of first input array
 * \param incr1 increment step of first input array indices.
 * \param result pointer to begining of output array
 * \param incr2 increment of output array
 * \param len number of selected elements
 */
template <class T>
void smax_tp(T scl, const T* pA, unsigned int incr1,		    
			      T* result, unsigned int incr2, unsigned int len)
{
	unsigned int i;    
	T tmp;

	for (i = 0; i < len; i++) 
	{
		tmp = *pA;

		if (tmp > scl) 
		{
			*result = tmp;
		} 
		else 
		{
			*result = scl;
		}


		pA += incr1;
		result += incr2;
	}
}

void LTXC::Vp::SMax(int scl, const int* inputFrom1, unsigned int incr1,
					       int* result, unsigned int incr2, unsigned int len)
{
	smax_tp(scl, inputFrom1, incr1, result, incr2, len);
}

void LTXC::Vp::SMax(unsigned int scl, const unsigned int* inputFrom1, unsigned int incr1,
					       unsigned int* result, unsigned int incr2, unsigned int len)
{
	smax_tp(scl, inputFrom1, incr1, result, incr2, len);
}

void LTXC::Vp::SMax(double scl, const double* inputFrom1, unsigned int incr1,				     
					       double* result, unsigned int incr2, unsigned int len)
{
	smax_tp(scl, inputFrom1, incr1, result, incr2, len);
}


/** 
 * \brief sets to selected elements upper-bounded by the given value
 * \param pA pointer to begining of first input array
 * \param incr1 increment step of first input array indices.
 * \param pB pointer to begining of second input array
 * \param incr2 increment step of second input array indices.
 * \param result pointer to begining of output array
 * \param incr3 increment of output array
 * \param len number of selected elements
 */
template <class T>
void smin_tp(T scl, const T* pA, unsigned int incr1,		    
			      T* result, unsigned int incr2, unsigned int len)
{
	unsigned int i;    
	T tmp;

	for (i = 0; i < len; i++) 
	{
		tmp = *pA;

		if (tmp < scl) 
		{
			*result = tmp;
		} 
		else 
		{
			*result = scl;
		}


		pA += incr1;
		result += incr2;
	}
}

void LTXC::Vp::SMin(int scl, const int* inputFrom1, unsigned int incr1,				  
					       int* result, unsigned int incr2, unsigned int len)
{
	smin_tp(scl, inputFrom1, incr1, result, incr2, len);
}

void LTXC::Vp::SMin(unsigned int scl, const unsigned int* inputFrom1, unsigned int incr1,
					       unsigned int* result, unsigned int incr2, unsigned int len)
{
	smin_tp(scl, inputFrom1, incr1, result, incr2, len);
}

void LTXC::Vp::SMin(double scl, const double* inputFrom1, unsigned int incr1,
					       double* result, unsigned int incr2, unsigned int len)
{
	smin_tp(scl, inputFrom1, incr1, result, incr2, len);
}

