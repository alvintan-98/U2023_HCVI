#include "Vp.h"
#include <complex>
using namespace std;


/** 
 * \brief performs bitwise AND
 * \param inputFrom1 pointer to begining of first input array
 * \param incr1 increment step of first input array indices.
 * \param inputFrom2 pointer to begining of second input array
 * \param incr2 increment step of second input array indices.
 * \param result pointer to begining of output array
 * \param incr3 increment of output array
 * \param len3 number of output array elements
 */

template <class T>
void and_tp(const T* pA, unsigned int incr1,
		    const T* pB, unsigned int incr2, 
			      T* result, unsigned int incr3, unsigned int len)
{
	unsigned int i;    

    for (i = 0; i < len; i++)
	{
		*result = *pA & *pB;
	
		pA += incr1;
		pB += incr2;
		result += incr3;
	}
}

void LTXC::Vp::And(const int* inputFrom1, unsigned int incr1,
				     const int* inputFrom2, unsigned int incr2, 
					       int* result, unsigned int incr3, unsigned int len3)
{
	and_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}

void LTXC::Vp::And(const unsigned int* inputFrom1, unsigned int incr1,
				     const unsigned int* inputFrom2, unsigned int incr2, 
					       unsigned int* result, unsigned int incr3, unsigned int len3)
{
	and_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}


/** 
 * \brief performs bitwise OR
 * \param inputFrom1 pointer to begining of first input array
 * \param incr1 increment step of first input array indices.
 * \param inputFrom2 pointer to begining of second input array
 * \param incr2 increment step of second input array indices.
 * \param result pointer to begining of output array
 * \param incr3 increment of output array
 * \param len3 number of output array elements
 */

template <class T>
void or_tp(const T* pA, unsigned int incr1,
		    const T* pB, unsigned int incr2, 
			      T* result, unsigned int incr3, unsigned int len)
{
	unsigned int i;    

    for (i = 0; i < len; i++)
	{
		*result = *pA | *pB;

		pA += incr1;
		pB += incr2;
		result += incr3;
	}
}

void LTXC::Vp::Or(const int* inputFrom1, unsigned int incr1,
				     const int* inputFrom2, unsigned int incr2, 
					       int* result, unsigned int incr3, unsigned int len3)
{
	or_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}

void LTXC::Vp::Or(const unsigned int* inputFrom1, unsigned int incr1,
				     const unsigned int* inputFrom2, unsigned int incr2, 
					       unsigned int* result, unsigned int incr3, unsigned int len3)
{
	or_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}


/** 
 * \brief performs bitwise XOR
 * \param inputFrom1 pointer to begining of first input array
 * \param incr1 increment step of first input array indices.
 * \param inputFrom2 pointer to begining of second input array
 * \param incr2 increment step of second input array indices.
 * \param result pointer to begining of output array
 * \param incr3 increment of output array
 * \param len3 number of output array elements
 */

template <class T>
void xor_tp(const T* pA, unsigned int incr1,
		    const T* pB, unsigned int incr2, 
			      T* result, unsigned int incr3, unsigned int len)
{
	unsigned int i;    

    for (i = 0; i < len; i++)
	{
		*result = *pA ^ *pB;		
		pA += incr1;
		pB += incr2;
		result += incr3;
	}
}

void LTXC::Vp::XOr(const int* inputFrom1, unsigned int incr1,
				     const int* inputFrom2, unsigned int incr2, 
					       int* result, unsigned int incr3, unsigned int len3)
{
	xor_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}

void LTXC::Vp::XOr(const unsigned int* inputFrom1, unsigned int incr1,
				     const unsigned int* inputFrom2, unsigned int incr2, 
					       unsigned int* result, unsigned int incr3, unsigned int len3)
{
	xor_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len3);
}

/** 
 * \brief performs a left shift
 * \param pA pointer to begining of input array
 * \param incr1 increment step of first input array indices.
 * \param result pointer to begining of output array
 * \param incr2 increment of output array
 * \param len number of output array elements
 */

template <class T>
void left_shift_tp(int shift, const T* pA, unsigned int incr1,		    
			      T* result, unsigned int incr2, unsigned int len)
{
	unsigned int i;    

    for (i = 0; i < len; i++)
	{
		if(shift == 32)
			*result = 0;
		else
           *result = *pA << shift;
	
		pA += incr1;		
		result += incr2;
	}

}
void LTXC::Vp::LeftShift(int shift, const int* inputFrom1, unsigned int incr1,				     
					       int* result, unsigned int incr2, unsigned int len)
{
	left_shift_tp(shift, inputFrom1, incr1, result, incr2, len);
}

void LTXC::Vp::LeftShift(int shift, const unsigned int* inputFrom1, unsigned int incr1,
					       unsigned int* result, unsigned int incr2, unsigned int len)
{
	left_shift_tp(shift, inputFrom1, incr1, result, incr2, len);
}


/** 
 * \brief performs a right shift
 * \param pA pointer to begining of input array
 * \param incr1 increment step of first input array indices.
 * \param result pointer to begining of output array
 * \param incr2 increment of output array
 * \param len number of output array elements
 */

template <class T>
void right_shift_tp(int shift, const T* pA, unsigned int incr1,		    
			      T* result, unsigned int incr2, unsigned int len)
{
	unsigned int i;    

    for (i = 0; i < len; i++)
	{
		if(shift == 32)
			*result = 0;
		else
           *result = *pA >> shift;
	
		pA += incr1;		
		result += incr2;
	}

}

void LTXC::Vp::RightShift(int shift, const int* inputFrom1, unsigned int incr1,				     
					       int* result, unsigned int incr2, unsigned int len)
{
	right_shift_tp(shift, inputFrom1, incr1, result, incr2, len);
}

void LTXC::Vp::RightShift(int shift, const unsigned int* inputFrom1, unsigned int incr1,
					       unsigned int* result, unsigned int incr2, unsigned int len)
{
	right_shift_tp(shift, inputFrom1, incr1, result, incr2, len);
}

