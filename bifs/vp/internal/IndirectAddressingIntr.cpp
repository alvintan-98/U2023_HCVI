#include "Vp.h"
#include <complex>
using namespace std;


/** 
 * \brief selects elements to be loaded into result array from
 * corresponding elements in first array
 * \param pA pointer to begining of first input array
 * \param incr1 increment step of first input array indices.
 * \param pB pointer to begining of second input array
 * \param incr2 increment step of second input array indices.
 * \param result pointer to begining of output array
 * \param incr3 increment of output array
 * \param len number of elements of second array
 */
template <class T>
void compress_tp(const T* pA, unsigned int incr1,		    
				 const T* pB, unsigned int incr2,		    
			      T* result, unsigned int incr3, unsigned int len)
{
	unsigned int i;    

	for (i = 0; i < len; i++) 
	{
		if ( *pB != ( T ) 0 ) 
		{
			*result = *pA;
			result += incr3;
		} 		

		pA += incr1;
		pB += incr2;
	}
}

void LTXC::Vp::Compress(const int* inputFrom1, unsigned int incr1,
						  const int* inputFrom2, unsigned int incr2,
					       int* result, unsigned int incr3, unsigned int len)
{
	compress_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len);
}

void LTXC::Vp::Compress(const unsigned int* inputFrom1, unsigned int incr1,
						  const unsigned int* inputFrom2, unsigned int incr2,
					       unsigned int* result, unsigned int incr3, unsigned int len)
{
	compress_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len);
}

void LTXC::Vp::Compress(const double* inputFrom1, unsigned int incr1,
						  const double* inputFrom2, unsigned int incr2,
					       double* result, unsigned int incr3, unsigned int len)
{
	compress_tp(inputFrom1, incr1, inputFrom2, incr2, result, incr3, len);
}



/** 
 * \brief assigns values from first array to output array using
 * second array as indexes
 * \param pA pointer to begining of first input array
 * \param incr1 increment step of first input array indices.
 * \param pB pointer to begining of second input array
 * \param incr2 increment step of second input array indices.
 * \param result pointer to begining of output array
 * \param incr3 increment of output array
 * \param len number of elements of second array
 */
template <class T>
void scatter_tp(const T* pA, unsigned int incr1,		    
				 const unsigned int* pInd, unsigned int incr2,		    
			      T* result, unsigned int len)
{
	unsigned int i;    	

	for (i = 0; i < len; i++) 
	{
		*(result + *pInd) = *pA;				 		

		pA += incr1;
		pInd += incr2;
	}
}

void LTXC::Vp::Scatter(const int* inputFrom1, unsigned int incr1,
						  const unsigned int* indices, unsigned int incr2,
					       int* result, unsigned int len)
{
	scatter_tp(inputFrom1, incr1, indices, incr2, result, len);	
}

void LTXC::Vp::Scatter(const unsigned int* inputFrom1, unsigned int incr1,
						  const unsigned int* indices, unsigned int incr2,
					       unsigned int* result, unsigned int len)
{
	scatter_tp(inputFrom1, incr1, indices, incr2, result, len);
}

void LTXC::Vp::Scatter(const double* inputFrom1, unsigned int incr1,
						  const unsigned int* indices, unsigned int incr2,
					       double* result, unsigned int len)
{
	scatter_tp(inputFrom1, incr1, indices, incr2, result, len);
}

/** 
 * \brief adds values from first array to output array using
 * second array as indexes
 * \param pA pointer to begining of first input array
 * \param incr1 increment step of first input array indices.
 * \param pB pointer to begining of second input array
 * \param incr2 increment step of second input array indices.
 * \param result pointer to begining of output array
 * \param incr3 increment of output array
 * \param len number of elements of second array
 */
template <class T>
void scattered_add_tp(const T* pA, unsigned int incr1,		    
				 const unsigned int* pInd, unsigned int incr2,		    
			      T* result, unsigned int len)
{
	unsigned int i;    	

	for (i = 0; i < len; i++) 
	{
		
		*(result + *pInd) += *pA;				 		

		pA += incr1;
		pInd += incr2;
	}
}

void LTXC::Vp::ScatteredAdd(const int* inputFrom1, unsigned int incr1,
						  const unsigned int* indices, unsigned int incr2,
					       int* result, unsigned int len)
{
	scattered_add_tp(inputFrom1, incr1, indices, incr2, result, len);
}

void LTXC::Vp::ScatteredAdd(const unsigned int* inputFrom1, unsigned int incr1,
						  const unsigned int* indices, unsigned int incr2,
					       unsigned int* result, unsigned int len)
{
	scattered_add_tp(inputFrom1, incr1, indices, incr2, result, len);
}

void LTXC::Vp::ScatteredAdd(const double* inputFrom1, unsigned int incr1,
						  const unsigned int* indices, unsigned int incr2,
					       double* result, unsigned int len)
{
	scattered_add_tp(inputFrom1, incr1, indices, incr2, result, len);
}


/**
 Built in vector processor procedure which forms an
 array from elements selected from one or the other
 input array.
 
 This procedure will select elements to be loaded into
 v4 from corresponding elements in either v1 or v2,
 based on the values contained in array v3.  If the element
 of v3 is less than zero, then the element of v4 will be
 loaded with the corresponding element of v1.  If the element
 of v3 is greater than or equal to zero, then the element of
 v4 will be loaded with the corresponding element of v2.
*/

template <class T>
static void Merge(const T *v1,const unsigned int i1,const T *v2,const unsigned int i2, 
		               const T *v3,const unsigned int i3,T *v4,const unsigned int i4,
  	                   const unsigned int len)
{
    for (unsigned int i = 0; i < len; i++)
    {
        if (*v3 < ( T ) 0)
            *v4 = *v2;
        else
            *v4 = *v1;
   
        v1 += i1;
        v2 += i2;
        v3 += i3;
        v4 += i4;
    }
}

void LTXC::Vp::Merge(const double *v1,const unsigned int i1,const double *v2,const unsigned int i2, 
		               const double *v3,const unsigned int i3,double *v4,const unsigned int i4,
  	                   const unsigned int len)
{
	::Merge(v1,i1,v2,i2,v3,i3,v4,i4,len);
}

void LTXC::Vp::Merge(const int *v1,const unsigned int i1,const int *v2,const unsigned int i2, 
		               const int *v3,const unsigned int i3,int *v4,const unsigned int i4,
  	                   const unsigned int len)
{
	::Merge(v1,i1,v2,i2,v3,i3,v4,i4,len);
}


/*	  
  vector processor procedure which forms an
  array from a table lookup(1-st input array).     
 
  This procedure performs an indirect addressing or
  table lookup.  Values of v2 become indices to table 
  array v1, for insertion into v3.  
 
  Algorithm used:
  v3[n] = v1[ integer(v2[n]) ]
 
  v2  must be of type double
  v2 values are truncated, not rounded, to form the array index
  Index values in v2 should be valid indices for the table
  array v1.
 
  Parameters:
  v1  - pointer to begining of 1-st input array 
  l1  - 1st array length
  v2  - pointer to begining of 2-nd input array 
  i2  - increment index of 2-nd input arrray
  v3  - pointer to begining of output array  
  i3  - increment index of output arrray
  len - number of elements to procees
 */	
template <class T>
static int Index(const T *v1,const unsigned int l1,const double *v2,const unsigned int i2, 
			               T *v3,const unsigned int i3,const unsigned int len)
{
    unsigned int idx;
    for (unsigned int i = 0; i < len; i++)
    {
        idx = (int) *v2;
        if ((l1 <= idx) || (0 > idx))
        {
			//error: the array idx attempted to go 
        	// beyond the length v1 array - l1 
            return idx;
        }
        *v3 = *(v1+idx);

        v2 += i2;
        v3 += i3;
    }
    return 0;
}

int LTXC::Vp::Index(const double *v1,const unsigned int l1,const double *v2,const unsigned int i2, 
		               double *v3,const unsigned int i3, const unsigned int len)
{
	return ::Index(v1,l1,v2,i2,v3,i3,len);
}

int LTXC::Vp::Index(const int *v1,const unsigned int l1,const double *v2,const unsigned int i2, 
		               int *v3,const unsigned int i3, const unsigned int len)
{
	return ::Index(v1,l1,v2,i2,v3,i3,len);
}

int LTXC::Vp::Index(const unsigned int *v1,const unsigned int l1,const double *v2,const unsigned int i2, 
		               unsigned int *v3,const unsigned int i3, const unsigned int len)
{
	return ::Index(v1,l1,v2,i2,v3,i3,len);
}

/**
  vector processor function performs a table look up with interpolation.
 
  This procedure performs an indirect addressing or table 
  lookup, with interpolation for values between whole 
  indices. Values of v2 become index offsets to array v1
  values for insertion into v3. Indices outside the range
  of the table, that is, less than 0.0 or greater than 
  (l1 - 1), are clipped at the values of  v1[0] or v1[l1-1]. 
  With indices between whole  numbers, the function performs a linear interpolation
  between adjacent v1 values to compute the value for v3.
  The parameters gain and offset are first applied to the
  input array v2, to allow it to be scaled to a legal range
  of array indices of the array v1.    
 
  Parameters:
  v1  - pointer to begining of 1-st input array 
  l1  - 1st array length 
  v2  - pointer to begining of 2-nd input array
  gain - gain
  offset - offset
  i2  - increment index of 2-nd input arrray
  v3  - pointer to begining of output array  
  i3  - increment index of output arrray
  len - number of elements to procees
*/

template <class T>
static void TableLookup(const T *v1, const unsigned int l1, 
		     const T *v2, const T gain, const T offset, const unsigned int i2,
             T *v3, const unsigned int i3, const unsigned int len)
{
    int j;
    T  index, f;
    for (unsigned int i = 0; i < len; i++)
    {
        index = (gain * *v2) + offset;

        if (index <= ( T ) 0.0)
        {
            *v3 = v1[0];
        }
        else if (index >= ( T ) (l1 - 1))
        {
            *v3 = v1[l1 - 1];
        }
        else
        {
            j = (int) index;
            f = index - ( T ) j;
            index = (v1[j + 1] - v1[j]);
            index = f * index;
            *v3 = (v1[j] + index);
        }

        v2 += i2; 
        v3 += i3;
    }
}

void LTXC::Vp::TableLookup(const double *v1, const unsigned int l1, 
		     const double *v2, const double gain,const double offset, const unsigned int i2,
             double *v3, const unsigned int i3, const unsigned int len)
{
	::TableLookup(v1,l1,v2,gain,offset,i2,v3,i3,len);
}

void LTXC::Vp::TableLookup(const int *v1, const unsigned int l1, 
		     const int *v2, const int gain,const int offset, const unsigned int i2,
		     int *v3, const unsigned int i3, const unsigned int len)
{
	::TableLookup(v1,l1,v2,gain,offset,i2,v3,i3,len);
}

void LTXC::Vp::TableLookup(const unsigned int *v1, const unsigned int l1, 
		     const unsigned int *v2, const unsigned int gain,const unsigned int offset, const unsigned int i2,
		     unsigned int *v3, const unsigned int i3, const unsigned int len)
{
	::TableLookup(v1,l1,v2,gain,offset,i2,v3,i3,len);
}
