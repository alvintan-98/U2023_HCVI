#include "Vp.h"
#include <complex>
using namespace std;

/** 
 * \brief performs convolution
 * \param inputFrom1 pointer to begining of first input array
 * \param incr1 increment step of first input array indices.
 * \param inputFrom2 pointer to begining of second input array
 * \param incr2 increment step of second input array indices.
 * \param len2 number of second input array elements
 * \param result pointer to begining of output array
 * \param incr3 increment of output array
 * \param len3 number of output array elements
 */
void LTXC::Vp::Convolution(const double* inputFrom1, unsigned int incr1,
				  const double* inputFrom2, unsigned int incr2, unsigned int len2,
				  double* result, unsigned int incr3, unsigned int len3)
{
	unsigned int i;

	for (i = 0; i < len3; i++) 
	{

		*result = 0.0;

		const double* pPS = inputFrom1;
		inputFrom1+=incr1;

		const double* pF = inputFrom2 + (len2 - 1)*incr2;               

		while (pF != inputFrom2-incr2) {
			*result += ((*pPS) * (*pF));
			pPS+=incr1;
			pF-=incr2;
		}

		result += incr3;
	}   
}


/** 
 * \brief performs correlation
 * \param inputFrom1 pointer to begining of first input array
 * \param incr1 increment step of first input array indices.
 * \param inputFrom2 pointer to begining of second input array
 * \param incr2 increment step of second input array indices.
 * \param len2 number of second input array elements
 * \param result pointer to begining of output array
 * \param incr3 increment of output array
 * \param len3 number of output array elements
 */
void LTXC::Vp::Correlation(const double* inputFrom1, unsigned int incr1,
				  const double* inputFrom2, unsigned int incr2, unsigned int len2,
				  double* result, unsigned int incr3, unsigned int len3)
{	
    unsigned int i, j;
    
	for (i = 0; i < len3; i++) 
	{
		*result = 0.0;

		const double* pPS = inputFrom1;
		inputFrom1+=incr1;

		const double* pF = inputFrom2;
		for (j = 0; j < len2; j++) {

			*result += ((*pPS) * (*pF));
			pPS+=incr1;
			pF+=incr2;
		}

		result += incr3;
	}
}
