#include "Conv.h"
#include <limits>
#include <math.h>
#include <stddef.h>

static const double  db_mag_scale = 1.0/20.0;   
static const double  db_power_scale = 1.0/10.0;   
static const double  base = 10.0; //  Holds value of base power
static const double  min_val = std::numeric_limits<double>::min(); /*Holds minimum allowable array value*/


/**
 * \brief converts magnitude ratio value of array element into dB value  
 *    result dB = 20.0 * log( inputArray[i] )
 *  Valid domain for ratio  > 0
 * \param dataBegin pointer to beginning of input array
 * \param dataEnd pointer to end of input array
 * \param result pointer to begin of retured array
*/
const double* LTXC::Math::MagRatioTodB(const double* dataBegin,const double* dataEnd, double* result)
{
	double temp_val; 
	for (; dataBegin != dataEnd; ++dataBegin, ++result)
	{	
		if (*dataBegin < 0 )
		{		
			return dataBegin;
		}	
		else
		{
	        /*Because some values in the array may be zero, and the log
	           of zero produces an error, we set a minimum value of
	           min_val on the entire array 
		    */
	        temp_val = (*dataBegin < min_val ? min_val : *dataBegin);
			*result = 20.0 * log10( temp_val );
		}
	}
	return NULL;
}


/**
* \brief converts  dB values of input array  into a magnitude RMS ratio
*     result magnitude = 10.0^(inputArray[i]/20.0) 
* \param dataBegin pointer to beginning of input array
* \param dataEnd pointer to end of input array
* \param result pointer to begin of retured array
*/
void LTXC::Math::dBToMagRatio(const double* dataBegin,const double* dataEnd, double* result)
{
	for (; dataBegin != dataEnd; ++dataBegin, ++result)
			*result = pow(base, *dataBegin * db_mag_scale);
}


/**
 * \brief converts power ratio value of input array into dB value  
 *    result dB = 10.0 * log( inputArray[i] )
 *  Valid domain for ratio  > 0
 * \param dataBegin pointer to beginning of input array
 * \param dataEnd pointer to end of input array
 * \param result pointer to begin of retured array
*/
const double* LTXC::Math::PowerRatioTodB(const double* dataBegin,const double* dataEnd, double* result)
{
	double temp_val; 
	for (; dataBegin != dataEnd; ++dataBegin, ++result)
	{	
		if (*dataBegin < 0 )
		{		
			return dataBegin;
		}	
		else
		{
	        /*Because some values in the array may be zero, and the log
	           of zero produces an error, we set a minimum value of
	           min_val on the entire array 
		    */
	        temp_val = (*dataBegin < min_val ? min_val : *dataBegin);
			*result = 10.0 * log10( temp_val );
		}
	}
	return NULL;
}

/**
* \brief converts  dB values of input array into power ratio
*     result power ratio = 10.0^(inputArray[i]/10.0) 
* \param dataBegin pointer to beginning of input array
* \param dataEnd pointer to end of input array
* \param result pointer to begin of retured array
*/
void LTXC::Math::dBToPowerRatio(const double* dataBegin,const double* dataEnd, double* result)
{
	for (; dataBegin != dataEnd; ++dataBegin, ++result)
			*result = pow(base, *dataBegin * db_power_scale);
}

/**
 * \brief converts ratio values of input array into dBc value  
 *   result dBc = 20.0 * log( inputArray[i]/maxRatio )
 * \param dataBegin pointer to beginning of input array
 * \param dataEnd pointer to end of input array
 * \param maxRatio max value founded in input array
 * \param result pointer to begin of retured array
*/
const double* LTXC::Math::MagRatioTodBc(const double* dataBegin,const double* dataEnd,double maxRatio, double* result)
{
	double temp_val; 
	for (; dataBegin != dataEnd; ++dataBegin, ++result)
	{	
		if (*dataBegin < 0 )
		{		
			return dataBegin;
		}	
		else
		{
	        /*Because some values in the array may be zero, and the log
	           of zero produces an error, we set a minimum value of
	           min_val on the entire array 
		    */
	        temp_val = (*dataBegin < min_val ? min_val : *dataBegin);
			*result = 20.0 * log10( temp_val/maxRatio );
		}
	}
	return NULL;
}


void LTXC::Math::MaskBits(
    const unsigned int* in_arr,
    unsigned int* out_arr,
    unsigned int mask,
    unsigned int mask_len,
    unsigned int incr1,
    unsigned int start2,
    unsigned int incr2,
    unsigned int len)
{     
    unsigned ind_in; // index - input array   
    unsigned k_in; // counter - since start of unsigned int (input array)    
    unsigned ind_out; // index - output array 
    unsigned loop,i,j; // general counters 
      
     
    // ----- initialization ---- 
    ind_in = 0;
    k_in = 0;
    // output array must be cleaned up by 0 

    if (incr2) 
    {
       // ----- Mask Mode ----- 
       ind_out = start2;
       // ----- general loop for len elements -----  
       for (loop = 0; loop <  len; loop++)
       {
           j = 0;
           // ----- masking loop ----- 
           for (i = 0; i < mask_len; i++)
           {
               if (k_in > 31)
               { 
            	   ind_in++;  
                   k_in=0;            
               }
               // ----- masking and compressing ----  
               if ((mask >> i) & 0x0001) 
               {
            	   if ((in_arr[ind_in] >> k_in) & 0x0001) 
	                 out_arr[ind_out] |= 0x0001 << j;
            	   j++; 
	           }
               k_in++;
           }
       
           // ----- move to the next element in each array ----- 
           k_in +=(incr1-1)*mask_len;
           if (k_in>31)
           {
        	   ind_in += k_in/32;
        	   k_in = k_in%32;
           }
           ind_out+=incr2; 
       }
   }
   else 
   {
       // ----- Bit Sream Mode ----- 
       // ----- general loop for len elements -----  
       ind_out = 0;
       j = 0;
       for (loop = 0; loop <  len; loop++)
       {
           // ----- masking loop ----- 
    	   for (i = 0; i < mask_len; i++)
    	   {
               if (k_in > 31)
               { 
            	   ind_in++;  
                   k_in=0;            
               }
             
               if (j > 31)
	           {
            	   j = 0;
            	   ind_out++;
	           }
	           // ----- masking and compressing ----  
               if ((mask >> i) & 0x0001) 
	           {
            	   if ((in_arr[ind_in] >> k_in) & 0x0001) 
            		   out_arr[ind_out] |= 0x0001 << j;
            	   j++;
	           }
               k_in++;
           }
       
           // ----- move to the next element in each array ----- 
           k_in +=(incr1-1)*mask_len;
           if (k_in>31)
           {
            	ind_in += k_in/32;
            	k_in = k_in%32;
           }
       }
   }
}

