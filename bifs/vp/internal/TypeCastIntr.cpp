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


// set integer elements of array v1(2'n complementary) to its double equivalent 
// of elements in array v2.  
// Parameters:
// v1  - pointer to begining of input array 
// v2  - pointer to begining of output array 
// i1  - increment index of input arrray
// i2  - increment index of output arrray
// len - number of elements
// bits - width  of 2'n complemetary integer digits in the array v1  
void LTXC::Vp::FractionalToFloat(const int *v1,const unsigned int i1,double *v2,const unsigned int i2, 
		                const unsigned int len,const unsigned int bits)
{
    int tmp;
    int sign_shift = 8 * sizeof( int ) - bits;
    /* calculate a scale factor value */
    double scale_factor = 1.0 / (double)( ( (unsigned)1 ) << ( bits - 1 ) );
    
    for (unsigned int i = 0; i < len; i++)
    {
        /* propagate bit sign into all high bits */
        tmp = ( *v1 << sign_shift ) >> sign_shift;
        /* multiply by a scale factor */
        *v2 = (double)(scale_factor * ( (double)tmp ));
        v1  += i1;
        v2  += i2;
    }
}

// set unsigned integer elements of array v1(2'n complementary) to its double equivalent 
// of elements in array v2.  
// Parameters:
// v1  - pointer to begining of input array 
// v2  - pointer to begining of output array 
// i1  - increment index of input arrray
// i2  - increment index of output arrray
// len - number of elements
// bits - width  of 2'n complemetary integer digits in the array v1  
void LTXC::Vp::FractionalToFloat(const unsigned int *v1,const unsigned int i1,double *v2,const unsigned int i2, 
		                         const unsigned int len,const unsigned int bits)
{
	double   scale_factor ;
    int      signs, sign_bit;
    /* calculate a bit shift */
    signs = -1;
    signs <<= bits;
    sign_bit = 1 << (bits - 1);
            
    /* calculate a scale factor value */
    scale_factor =  1.0 / (double)( ( (unsigned)1 ) << ( bits - 1 ) );

    for (unsigned int i = 0; i < len; i++)
    {
    	/* propagate bit sign into all high Bits if its set */
        unsigned int lw = *v1 | ((sign_bit & *v1) ? signs : 0);
        signed int tmp = *(signed int*)&lw;  // Change the type to long
        
        /* multiply by a scale factor */
        *v2 = (double)(scale_factor * ( (double)tmp ));
     
        v1  += i1;
        v2  += i2;
    }
}

// set elements of array v2 to n-bits equivalent of elements of array v1.  
// Parameters:
// v1  - pointer to begining of input array 
// v2  - pointer to begining of output array 
// i1  - increment index of input arrray
// i2  - increment index of output arrray
// len - number of elements
// bits - width  of 2'n complemetary integer digits in the array v2  
void LTXC::Vp::FloatToFractional(const double *v1,const unsigned int i1,int *v2,const unsigned int i2, 
		                const unsigned int len,const unsigned int bits)
{
    int    var;
    unsigned mask = ((1 << bits) - 1);
    double scale =  (1 << (bits -1));
    for (unsigned int i = 0; i < len; i++)
    {
        var = (int)(*v1 * scale);
        *v2 = (int)( (unsigned)var & mask );
        v1  += i1;
        v2  += i2;
    }
}

/**
  Vector processor procedure which rounds each array element to the 
  nearest whole number.
  This procedure rounds the fractional part (sets everything
  to the right of the decimal point to zero) to the nearest
  whole number elements of v1 and puts the result into v2.
  If the fractional part is exactly 0.5, then the rounding is
  to the even integer.
  Parameters:
  v1  - pointer to begining of input array 
  v2  - pointer to begining of output array 
  i1  - increment index of input arrray
  i2  - increment index of output arrray
  len - number of elements to procees
 */ 
void LTXC::Vp::Round(const double *v1,const unsigned int i1,double *v2,const unsigned int i2, 
		                const unsigned int len)
{
    for (unsigned int i = 0; i < len; i++)
    {
        *v2 = nearbyint(*v1);
        v1  += i1;
        v2  += i2;
    }
}


/**
  This procedure rounds elements of v1 and puts the result into v2.
  Elements are rounded according to the old rounding rules, 
  i.e. the halfway cases are rounded to the nearest integer larger in absolute value. 
  Parameters:
  v1  - pointer to begining of input array 
  v2  - pointer to begining of output array 
  i1  - increment index of input arrray
  i2  - increment index of output arrray
  len - number of elements to procees
 */ 
void LTXC::Vp::LegacyRound(const double *v1,const unsigned int i1,double *v2,const unsigned int i2, 
		                const unsigned int len)
{
    for (unsigned int i = 0; i < len; i++)
    {
        *v2 = round(*v1);
        v1  += i1;
        v2  += i2;
    }
}

 /**
  Vector processor procedure that extracts the whole number portion of 
  each array element.
  Extracts only whole number portions of vector element in v1
  and places the result into v2.
  Parameters:
  v1  - pointer to begining of input array 
  v2  - pointer to begining of output array 
  i1  - increment index of input arrray
  i2  - increment index of output arrray
  len - number of elements to procees
 */ 
void LTXC::Vp::Truncate(const double *v1,const unsigned int i1,double *v2,const unsigned int i2, 
		                const unsigned int len)
{
    double    tmp;
    double    val;
    for (unsigned int i = 0; i < len; i++)
    {
        tmp = *v1;

        if (tmp < 0.0)
        {
            // Neg number...
            val = ceil(tmp);
        }
        else
        {
            // Pos number...
            val = floor(tmp);
        }

        *v2 = val;

		v1  += i1;
		v2  += i2;
    }	
}
