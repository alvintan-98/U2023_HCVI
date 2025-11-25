#include "Vp.h"
#include <complex>
#include <math.h>
#include "UnisonEnums.h"
#include "UnisonDriversCommon.h"
#include "UnisonGlobals.h"
#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"
#include "UnisonStructs.h"
#include "UnisonObjects.h"
#include "UnisonApplicationDrivers.h"
#include "UnisonBIFs.h"
#include "MethodInterface.h"
#include "typeinfo"
/** 
 * \brief performs trapezoidal rule integration
 * \param step value
 * \param v1 pointer to begining of input array
 * \param i1 increment of input arrray
 * \param v2 pointer to begining of output array
 * \param i2 increment of output array 
 * \param len number of elements
 */
void LTXC::Vp::Trapezoidal(const double step,const double* v1,const unsigned int i1,
		double* v2, const unsigned int i2, const unsigned int len)
{
	double  prev2, coeff;
    *v2  = 0.0;
    prev2 = *v2;
    coeff   = step /2;

    for (unsigned int i = 0; i < len; i++)
    {
        *v2 = prev2 + (*v1 + *(v1+i1)) * coeff;
        prev2    = *v2;
        v1 += i1;  
        v2 += i2;

   }
}



/** 
 * \brief performs simpsons rule integration
 * \param step value
 * \param v1 pointer to begining of input array
 * \param i1 increment of input arrray
 * \param v2 pointer to begining of output array
 * \param i2 increment of output array 
 * \param len number of elements
 */
void LTXC::Vp::Simpsons( const double step,const double* v1, const unsigned int i1,
		double* v2, const unsigned int i2, const unsigned int len)
{
    double       a2, a3;
    double       prev2 = 0;
    
    
    *v2 = 0;
    double coeff = step / 3;
    for (unsigned int i = 0; i < len; ++i)
    {
        a2 = *(v1+i1);
        a3 = *(v1+2*i1);

        *v2 = prev2 + (*v1 + (4 * a2) + a3) * coeff;
        prev2    = *v2;

        v1 += 2*i1;  
        v2 += i2;

    }
}
