#pragma once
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
// History:
//          20130425 -nbg-  Created.
//
//////////////////////////////////////////////////////////////////////////
#include <vector>

namespace DCV {

// 3rd order polynominal coefficients calculation
// Input args:
//    expect1D - expected data values
//    meas1D - measured data values
//    cafactors1D - resultant polynomial coefficients
//    defaultCoeffs - if the defaults coefficients are not 0,1,0,0 then
//       the caller can pass in the non-standard defaults to be used in
//       calculation of the polynomial coefficients. Only non-standard
//       gain and offset calfactors are supported at this time.
//    isMeasureFunction - for the forcing functions(FV, FI, DVH) the
//       default cal factors are applied to the expected values. In the
//       case of measure functions(MV, MI, Comparator), the default
//       cal needs to be applied to the measured value.
bool
CalculatePolyCoef(
		  const std::vector<double> &expect1D,
		  const std::vector<double> &meas1D,
		  std::vector<double> &calfactors1D,
		  std::vector<double> defaultCoeffs,//if default calfactors are not the standard 0,1,0,0
		  bool isMeasureFunction = false
		  );
bool
CalculatePolyCoef(
		  const std::vector<double> &expect1D,
		  const std::vector<double> &meas1D,
		  std::vector<double> &calfactors1D,
		  bool isMeasureFunction = false
		  );

// Nth order polynominal coefficients calculation
// Input args:
//    expect1D - expected data values
//    meas1D - measured data values
//    cafactors1D - resultant polynomial coefficients
//    defaultCoeffs - if the defaults coefficients are not 0,1,0,0 then
//       the caller can pass in the non-standard defaults to be used in
//       calculation of the polynomial coefficients. Only non-standard
//       gain and offset calfactors are supported at this time.
//    NthOrder - order of the highest coefficient to be calculated
//    isMeasureFunction - for the forcing functions(FV, FI, DVH) the
//       default cal factors are applied to the expected values. In the
//       case of measure functions(MV, MI, Comparator), the default
//       cal needs to be applied to the measured value.
bool
CalculateNthPolyCoef(
		  const std::vector<double> &expect1D,
		  const std::vector<double> &meas1D,
		  std::vector<double> &calfactors1D,
		  std::vector<double> defaultCoeffs,//if default calfactors are not the standard 0,1,0,0
		  unsigned int NthOrder,
		  bool isMeasureFunction = false
		  );
bool
CalculateNthPolyCoef(
		  const std::vector<double> &expect1D,
		  const std::vector<double> &meas1D,
		  std::vector<double> &calfactors1D,
		  unsigned int NthOrder,
		  bool isMeasureFunction = false
		  );

////////////////////////////////////////////////////////////
// ComputeLinearRegression()
//   Generic function for Simple linear regression.
// Commonly used to compute gain and offset, where
//   x_array = the input (expected) values
//   y_array = the output (measured) values
bool ComputeLinearRegression(
	const std::vector<double> &x_array,
	const std::vector<double> &y_array,
	double &gain,
	double &offset);

int CalculateGainAndOffset(
	const std::vector<double> &expect1D,
	const std::vector<double> &meas1D,
	std::vector<double> &calfactors1D);

}//end DCV namespace


