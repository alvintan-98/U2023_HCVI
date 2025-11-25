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
  set -  sets by i1 indexed elements of  array v1 to value val.
  val -  set value
  v1  - pointer to begining of output array  
  i1  - increment index of output arrray
  len - number of elements to procees
 */

template <class T>
static void Set(const T val, T *v1, const unsigned int i1, const unsigned int len)
{
    for (unsigned int i = 0; i < len; i++)
    {
        *v1 = val;
        v1 += i1;
   }
}

void LTXC::Vp::Set(const double val, double *v1, const unsigned int i1, const unsigned int len)
{
	::Set(val,v1,i1,len);
}

void LTXC::Vp::Set(const int val, int *v1, const unsigned int i1, const unsigned int len)
{
	::Set(val,v1,i1,len);
}

void LTXC::Vp::Set(const unsigned int val, unsigned int *v1, const unsigned int i1, const unsigned int len)
{
	::Set(val,v1,i1,len);
}

/**
this function creates  a linear sequence with selectable
starting point and slope. 
Array elements are calculated using array[i] = gain * i  + offset.
offset -  stating value of the ramp.
gain - gain/ramp value
v1  - pointer to begining of output array  
i1  - increment index of output arrray
len - number of elements to procees
*/

template <class T>
    static void GenerateRamp(const T offset,const T gain, T *v1, const unsigned int i1, const unsigned int len)
{
    for (unsigned int i = 0; i < len; i++)
    {
       *v1 = gain * i + offset;
        v1 += i1;
    }
}

void LTXC::Vp::GenerateRamp(const double offset,const double gain,double *v1,const unsigned int i1,const unsigned int len)
{
	::GenerateRamp(offset,gain,v1,i1,len);
}

void LTXC::Vp::GenerateRamp(const int offset,const int gain,int *v1,const unsigned int i1,const unsigned int len)
{
	::GenerateRamp(offset,gain,v1,i1,len);
}

void LTXC::Vp::GenerateRamp(const unsigned int offset,const unsigned int gain,unsigned int *v1,const unsigned int i1,const unsigned int len)
{
	::GenerateRamp(offset,gain,v1,i1,len);
}
