#include "Math.h"
#include <complex>

/**************************************************
 * Calculates the Pearson product moment correlation coefficient
 * Returns denominator ( to show error message in case of dividing by 0 
 *	or square rooting a negative number )
 * n - length of input arrays
 * X - floating point array
 * Y - floating point array
 * result - calculated value 
 */

/** 
 * R(x,y) = A / sqrt(B * C);
 * 
 * A = n * SUM(x[i]*y[i]) - SUM(x[i])*SUM(y[i]);
 * 
 * B = n * SUM(x[i]*x[i]) - SUM(x[i])*SUM(x[i]);
 * 
 * C = n * SUM(y[i]*y[i]) - SUM(y[i])*SUM(y[i]);
 */
 
double LTXC::Math::Pearson(int n, const double* X, const double* Y, double& result)
{
	double sumX = 0, sum_sqX = 0;//sumX=SUM(x[i])|1..n, sum_sqX = SUM(x[i]*x[i])|1..n
	double sumY = 0, sum_sqY = 0;//
	double sumXY = 0;	

	for( int i = 0; i < n; ++i){
		sumX += X[i];
		sum_sqX += X[i] * X[i];

		sumY += Y[i];
		sum_sqY += Y[i] * Y[i];

		sumXY += X[i] * Y[i];
	}

	double den = (n*sum_sqX - sumX*sumX )*(n*sum_sqY-sumY*sumY);
	if (den <= 0){
		return den;
	}

	result = ( n*sumXY - sumX*sumY )/sqrt(den);

	return den;
}


/**************************************************
 * Calculates the Pearson product moment correlation coefficients
 * Returns denominator ( to show error message in case of dividing by 0 
 *	or square rooting a negative number )
 * n - length of X array
 * X - floating point array
 * Y - floating point array
 * result - vector of calculated values
 * 
 * R[j] = A / sqrt(B * C);
 * 
 * A = n * SUM(x[i]*y[k]) - SUM(x[i])*SUM(y[k]);
 * 
 * B = n * SUM(x[i]*x[i]) - SUM(x[i])*SUM(x[i]);
 * 
 * C = n * SUM(y[k]*y[k]) - SUM(y[k])*SUM(y[k]);
 *
 * 
 * j= 0..rn-1, rn - result array length
 *  SUM=SUM|i=0..n-1, k=j+i..j+i+n-1
 *
 *
 *
 *	Sequentally correlated  X and Y[j] arrays, and result put in result[j]
 *   for j = 0..(End - Start - 1)
 *	n - length of X(InputArray1) array
 *	X    = (InputArray1[0],..,InputArray1[n-1])
 *	Y[j] = (InputArray2[j],..,InputArray2[j+n-1])
 **************************************************/	

static double ShiftingPearson(const double* X, unsigned int n, 
							  const double* Y, 
								    double* result, unsigned int resultSize )
{		
	double sumX = 0, sum_sqX = 0;

	unsigned int i;
	for( i = 0; i < n; ++i){
		sumX += X[i];
		sum_sqX += X[i] * X[i];			
	}

	//Calculate the array1 portion of the denominator
	double den1;
	den1 = n * sum_sqX - sumX*sumX;
	
	if( den1 == 0.0 )
		return den1;

	double sumY;
	double sum_sqY;
	double sum_XY;
	 
	
	unsigned int j,k;
	for( j = 0; j < resultSize; ++j ){
		sumY = sum_sqY = sum_XY = 0.0;

		for( i = 0, k = j; i < n ; ++i, ++k){
			sumY    += Y[k];
			sum_sqY += Y[k] * Y[k];
			sum_XY  += X[i] * Y[k];
		}

		double den = n * sum_sqY - sumY*sumY;
		if( den == 0.0 )
			return den;

		den*=den1; 
		if( den < 0 )
			return den;

		result[j] = ( n*sum_XY - sumX * sumY ) / sqrt(den);
	}

	return den1;
}


// Fills shftArray with values from array2 array, starting from start index.
// array2=[array2From, array2To -1 ]
// shftArray = [shftArray_from, shftArray_to -1]
// start - index in array2
static void CreatePeriodicArray(int start, const double* array2From, const double* array2To,
									double* shftArray_from, double* shftArray_to)

{	
	//if the start index is positive, copy InputArray2 starting at the start index 
	// and up to its end or until it fills the temporary array. 
	// If there is any space left over, start over at the beginning of InputArray2 and fill in.

	if(start > 0){
		//Copy InputArray2 from the start index to its end 
		// or up to the size of the temporary array

		for(const double* a2 = array2From + start ; a2 != array2To && shftArray_from != shftArray_to;){
			*shftArray_from++ = *a2++;			
		}

		//Start over at the beginning of the InputArray2 and fill in the rest
		for( const double* a2 = array2From; shftArray_from != shftArray_to;){
			*shftArray_from++ = *a2++;			
		}
	}
		//Else if the start index is negative, copy the last (-start) elements of InputArray2
		//then copy InputArray2 starting at its beginning. If there is any space leftover, 
		//start at the beginning of InputArray2 ahain until the temporary array is filled.

	else{
		//Copy last (-start) elements of InputArray2
		for(const double* a2 = array2To + start; a2 != array2To && shftArray_from != shftArray_to;){
			*shftArray_from++ = *a2++;
		}

		//Copy InputArray2 until its end or until the temporary array is filled
		for(const double* a2 = array2From; a2 != array2To && shftArray_from != shftArray_to;){
			*shftArray_from++ = *a2++;
		}

		//Copy InputArray2 from beginning if there is still space
		for(const double* a2 = array2From; shftArray_from != shftArray_to;){
			*shftArray_from++ = *a2++;
		}

	}

}


// Fills shftArray with values from array2 array, starting from start index.
// array2=[array2From, array2To -1 ]
// shftArray = [shftArray_from, shftArray_to -1]
// start - index in array2
static void CreateNonPeriodicArray(int start, const double*  array2From, const double*  array2To,
									double* shftArray_from, double*  shftArray_to)

{	
	//if the start index is positive, copy InputArray2 starting at the start index 
	// and up to its end or until it fills the temporary array. 
	// If there is any space left over, fill with zeros.	

	if(start > 0){
		//Copy InputArray2 from the start index to its end 
		// or up to the size of the temporary array

		for(const double* a2 = array2From + start ; a2 != array2To && shftArray_from != shftArray_to;){
			*shftArray_from++ = *a2++;
		}

		//Fill the rest with zeros
		for( ; shftArray_from != shftArray_to;){
			*shftArray_from++ = 0.0;
		}
	}
		//Else if the start index is negative, then first copy the leading (-start) 
		// elements with zeros. Then copy as many elements of InputArray2 as will fit up
		// to the size of the temporary array. 
		// Then if there is any space left over, fill with zeros.


	else{
		//Fill leading elements up to the start index with zeros.
		for( int i = 0; i < -start && shftArray_from != shftArray_to;++i){
			*shftArray_from++ = 0.0;			
		}

		//Copy InputArray2 up to the size of the temporary array
		for(const double* a2 = array2From; a2 != array2To && shftArray_from != shftArray_to;){
			*shftArray_from++ = *a2++;
		}

		//Fill any trailing elements with zeros.
		while(shftArray_from != shftArray_to){
			*shftArray_from++ = 0.0;
		}

	}

}

// Performs a correlation between two arrays, array1 =[array1From, array1To-1] and 
// array2 = [array2From, array2From -1],  with array2 starting at the start and shifted 
// result_size times.
// The result is returned at the result=[resultFrom, resultTo-1] array location.
// 
double LTXC::Math::PearsonN( const double* array1From, const double* array1To, 
							 const double* array2From, const double* array2To, 
							 double* resultFrom, double* resultTo, int start, bool bPeriodic)
{
	int array1Size = array1To - array1From;
	int resultSize = resultTo - resultFrom;

	int padArSize = array1Size + resultSize - 1;
	double* paddedArray = new double[padArSize];
	double* shftArray_from = paddedArray;
	double* shftArray_to = paddedArray + padArSize;

	if( bPeriodic )
		CreatePeriodicArray(start, array2From, array2To, shftArray_from, shftArray_to);
	else
		CreateNonPeriodicArray(start, array2From, array2To, shftArray_from, shftArray_to);


	double den = ShiftingPearson( array1From, array1Size, shftArray_from,  
								  resultFrom, resultSize);
	delete[] paddedArray; 	

	return den;
}


// Fills temporary temp array by padding the signal.
static void CreateConvPaddedArray(const double* signalFrom, const double* signalTo, 
							 unsigned int filterSize, double* temp, bool bOpen)
{
	const double *psignal;

	if( bOpen )
	{		
		//Fill temp array starting with a pad of (filterSize-1) zeros, then the signal, 
		//then another pad of (filterSize-1) zeros.

		unsigned int fill_ct = filterSize - 1;
		for(unsigned i = 0; i < fill_ct; ++i )
			*temp++ = 0.0;

		for( psignal = signalFrom; psignal != signalTo; )
		{
			*temp++ = *psignal++;
		}

		while (fill_ct--) 
		{
			*temp++ = 0.0;
		}

	}
	else
	{
		unsigned int signalSize = signalTo - signalFrom;

		if( signalSize >= filterSize - 1 )
		{
			//copy (filterSize - 1) elements form the end of the signal then copy signal once			
			
			for( psignal = signalTo - (filterSize - 1); psignal != signalTo; )
			{
				*temp++ = *psignal++;
			}
		
			for( psignal = signalFrom; psignal != signalTo; )
			{
				*temp++ = *psignal++;
			} 
		}
		else
		{
			//copy any partial  cycle first and then as many cycles of the signal as will fit.					
			unsigned int partCycle = (filterSize - 1)%signalSize;// the same as (signalSize + filterSize - 1)%signalSize;
			unsigned int whCycleCount = (filterSize - 1)/signalSize + 1;// the same as (signalSize + filterSize - 1)/signalSize;
	
			for( psignal = signalTo - partCycle; psignal != signalTo; )
			{
				*temp++ = *psignal++;
			}
			
			while( whCycleCount-- )
			{
				for(psignal = signalFrom; psignal != signalTo; )
				{
					*temp++ = *psignal++;
				}
			}
		}
	}
}

//Applies the filter=[filterFrom, filterTo-1] to specified signal [signalFrom, signalTo-1]. 
// Result is placed at result= [resultFrom, resultTo-1]
void LTXC::Math::Convolution( const double* signalFrom, const double* signalTo,
							  const double* filterFrom, const double* filterTo,
							 double* resultFrom, double* resultTo, bool bOpen)
{	
	int timeDomainSize = signalTo - signalFrom;
	int filterSize = filterTo - filterFrom;	

	double* paddedSignal;
	//For open filtering, the temporary array length is the signal array length  plus 
	// two times (filterSize-1) elements. For periodic filtering, the temporary array length is
	// timeDomainSize + filterSize - 1

	if( bOpen )
		paddedSignal = new double[timeDomainSize + 2*(filterSize - 1)];
	else
		paddedSignal = new double[timeDomainSize + filterSize - 1];

	CreateConvPaddedArray(signalFrom, signalTo, filterSize, paddedSignal, bOpen);	

	double* pPadSig = paddedSignal;

	for( double* result = resultFrom; result != resultTo; ++result)
	{
		*result = 0.0;

		const double* pPS = pPadSig++;		
		
		for( const double* pFil = filterTo - 1; pFil != filterFrom - 1; )
		{			
			*result += (*pPS++) * (*pFil--);
		}
		
	}

	delete[] paddedSignal; 
}
