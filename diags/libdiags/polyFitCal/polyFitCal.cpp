/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
// Module:  polyFitCal.h
//
// Purpose: Generate polynomial coefficients for 3rd order polynomial
//          curve fitting.
// 
//
// History:
//          20130425 -nbg-  Created.
//
//////////////////////////////////////////////////////////////////////////

#include "polyFitCal.h"                 // class definition must be the first #include
#include <gsl/gsl_multifit.h>
#include <iostream>                     // for std::cout

namespace DCV{

#define	ALPHA_DEVICE_ENABLE		0

bool
CalculatePolyCoef(
        const std::vector<double> &expect1D,
        const std::vector<double> &meas1D,
        std::vector<double> &calfactors1D,
	bool isMeasureFunction)
{
   double coeffs[] = {0,1,0,0};
   
   std::vector<double> defaultCoeffs(coeffs, coeffs + sizeof(coeffs) / sizeof(double) );
   bool status = CalculatePolyCoef(expect1D, meas1D, calfactors1D, defaultCoeffs, isMeasureFunction);
   return status;
}

bool
CalculatePolyCoef(
        const std::vector<double> &expect1D,
        const std::vector<double> &meas1D,
        std::vector<double> &calfactors1D,
        std::vector<double> defaultCoeffs,
	bool isMeasureFunction)
{
   const int kthOrder = 3;
   const int numCoef = kthOrder + 1;
   int ii = 0, xx = 0;
   double xi, yi, chisq;
   gsl_matrix *X, *cov;
   gsl_vector *y, *c;

   const int numPts = expect1D.size();//number of data points
   if( (numPts < numCoef) || (defaultCoeffs.size() < 2) ) return false;

   calfactors1D.clear();

#	if (0) // CWLEE
	for (int k = 0; k < numPts; k++)
	{
		printf("i=%d e=%e m=%e\n", k, expect1D[k], meas1D[k]);
	}
#	endif
   X = gsl_matrix_alloc(numPts, numCoef);
   y = gsl_vector_alloc(numPts);
   c = gsl_vector_alloc(numCoef);
   cov = gsl_matrix_alloc(numCoef, numCoef);


   for (ii = 0; ii < numPts; ii++)//loop through samples
   {
      if(isMeasureFunction){
	 xi = expect1D[ii];
	 yi = defaultCoeffs[0] + (meas1D[ii]*defaultCoeffs[1]);
      }else{
	 xi = meas1D[ii];
	 yi = defaultCoeffs[0] + (expect1D[ii]*defaultCoeffs[1]);
      }
// // modify to handle variable order ---------------
      gsl_matrix_set(X, ii, 0, 1.0);
      gsl_matrix_set(X, ii, 1, xi);
      gsl_matrix_set(X, ii, 2, xi * xi); 
      gsl_matrix_set(X, ii, 3, xi * xi * xi);
// //------------------------------------------------
      gsl_vector_set(y, ii, yi);
   }

   gsl_multifit_linear_workspace *work = gsl_multifit_linear_alloc(numPts, numCoef);
   gsl_multifit_linear(X, y, c, cov, &chisq, work);
   gsl_multifit_linear_free(work);

   for( xx = 0; xx < numCoef; xx++ ){
      calfactors1D.push_back(gsl_vector_get(c, xx));
   }
#	if (0) // CWLEE
	for (int x = 0; x < 4; x++)
	{
		printf("i=%d c=%e d=%e\n", x, calfactors1D[x], defaultCoeffs[x]);
	}
#	endif

   gsl_matrix_free(X);
   gsl_vector_free(y);
   gsl_vector_free(c);
   gsl_matrix_free(cov);

   return true;
}


bool
CalculateNthPolyCoef(
    const std::vector<double> &expect1D,
    const std::vector<double> &meas1D,
    std::vector<double> &calfactors1D,
    unsigned int NthOrder,
    bool isMeasureFunction)
{

  std::vector<double> defaultCoeffs;

  for(int idx = 0; idx <= NthOrder; idx++)
  {
    defaultCoeffs.push_back(0.0);
  }

  defaultCoeffs[1] = 1.0;

  bool status = CalculateNthPolyCoef(expect1D, meas1D, calfactors1D, defaultCoeffs, NthOrder, isMeasureFunction);
  return status;
}

bool
CalculateNthPolyCoef(
    const std::vector<double> &expect1D,
    const std::vector<double> &meas1D,
    std::vector<double> &calfactors1D,
    std::vector<double> defaultCoeffs,
    unsigned int NthOrder,
    bool isMeasureFunction)
{

  const int numCoef = NthOrder + 1;
  int ii = 0, xx = 0;
  double xi, yi, chisq;
  gsl_matrix *X, *cov;
  gsl_vector *y, *c;

  const int numPts = expect1D.size();//number of data points
  if( (numPts < numCoef) || (defaultCoeffs.size() < 2) ) return false;

  calfactors1D.clear();

#	if (0) // CWLEE
  for (int k = 0; k < numPts; k++)
  {
    printf("i=%d e=%e m=%e\n", k, expect1D[k], meas1D[k]);
  }
#	endif
  X = gsl_matrix_alloc(numPts, numCoef);
  y = gsl_vector_alloc(numPts);
  c = gsl_vector_alloc(numCoef);
  cov = gsl_matrix_alloc(numCoef, numCoef);


  for (ii = 0; ii < numPts; ii++)//loop through samples
  {
    if(isMeasureFunction){
      xi = expect1D[ii];
      yi = defaultCoeffs[0] + (meas1D[ii]*defaultCoeffs[1]);
    }else{
      xi = meas1D[ii];
      yi = defaultCoeffs[0] + (expect1D[ii]*defaultCoeffs[1]);
    }

    double multXi = 1.0;
    gsl_matrix_set(X, ii, 0, multXi);
    for(int idx = 1; idx < numCoef; idx++){
      multXi *= xi;
      gsl_matrix_set(X, ii, idx, multXi); 
    }

    gsl_vector_set(y, ii, yi);
  }

  gsl_multifit_linear_workspace *work = gsl_multifit_linear_alloc(numPts, numCoef);
  gsl_multifit_linear(X, y, c, cov, &chisq, work);
  gsl_multifit_linear_free(work);

  for( xx = 0; xx < numCoef; xx++ ){
    calfactors1D.push_back(gsl_vector_get(c, xx));
  }
#	if (0) // CWLEE
  for (int x = 0; x < numCoef; x++)
  {
    printf("i=%d c=%e d=%e\n", x, calfactors1D[x], defaultCoeffs[x]);
  }
#	endif

  gsl_matrix_free(X);
  gsl_vector_free(y);
  gsl_vector_free(c);
  gsl_matrix_free(cov);

  return true;
}

////////////////////////////////////////////////////////////
// ComputeLinearRegression() 
//   Generic function for Simple linear regression.
// Commonly used to compute gain and offset, where
//   x_array = the input (expected) values
//   y_array = the output (measured) values
//
// 20131024 - Lew Mullen
//   Moved from LbSupport.cpp, converted to std::vector, added error checking
//
// Note from Lew:
// - Do not change the behavior without checking ALL places this function is used.
// - This may do the same thing as "gsl" when the number of coefficents is 2,
//   and could be converted.

bool ComputeLinearRegression(
	const std::vector<double> &x_array,
	const std::vector<double> &y_array,
	double &gain_result,
	double &offset_result)
{
	// set output size=2 and both elements to INFINITY
	gain_result = INFINITY;
	offset_result = INFINITY;

	size_t n(x_array.size());
	size_t num_y(y_array.size());
	if ((n < 2) || (num_y != n)) {
		std::cout
			<< "Error in DCV::ComputeLinearRegression(): ";
		if (n < 2) {
			std::cout << "Minimum array size is 2";
		} else {
			std::cout
				<< "Array sizes("
				<< n << " and " << num_y << ") must match";
		}
		std::cout << std::endl;
		return false;
	}

    double   sumX(0.0);                 // sum of x
    double   sumXX(0.0);                // sum of x**2
    double   sumXY(0.0);                // sum of x * y
    double   sumY(0.0);                 // sum of y
  //double   sumYY(0.0);                // sum of y**2

    for (size_t p = 0; p < n; p++)
    {
        double x = x_array[p];
        double y = y_array[p];
        sumX  += x; 
        sumXX += x * x;
        sumXY += x * y;
        sumY  += y;
      //sumYY += y * y;
    }

    gain_result = (n*sumXY - sumX*sumY) / (n*sumXX - sumX*sumX);
    offset_result = (sumY*sumXX - sumX*sumXY) / (n*sumXX - sumX*sumX);

	return isfinite(gain_result) && isfinite(offset_result);

} // end ComputeLinearRegression()


// method for calculation of gain and offset for calibration
// Note from Lew:
// - Theoretically, this should do the same thing as ComputeLinearRegression(), above,
//   except this function only processes the first 2 elements of the input arrays.
int CalculateGainAndOffset(
	const std::vector<double> &expect1D,
	const std::vector<double> &meas1D,
	std::vector<double> &calfactors) // [0] = gain, [1] = offset
{

   const int numCoef = 2;
   int ii = 0, xx = 0;
   double expect1, expect2;
   double x[2], y[2];
   double meas1, meas2,calc_gain,calc_offset;
   const int numPts = meas1D.size();//number of data points

   if (numPts < numCoef) return 1;

   calfactors.clear();
   for (ii = 0; ii < 2; ii++){//loop through samples
      x[ii] = expect1D[ii];
      y[ii] = meas1D[ii];
   }
   calc_gain =  (y[0]-y[1])/ (x[0]-x[1]);  // gain
   calc_offset =  y[0] - ( calc_gain * x[0]);  // offset

   calfactors.push_back(calc_offset);
   calfactors.push_back(calc_gain);
   
   return 0;
}


}//end namespace DCV
