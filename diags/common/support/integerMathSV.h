#ifndef INTEGER_MATH_SV_H
#define INTEGER_MATH_SV_H

#include "BasicVars.h"

UTL::IntS Gcd (UTL::IntS a, UTL::IntS b);
UTL::IntS Lcm (UTL::IntS a, UTL::IntS b);
UTL::IntS Factor(UTL::IntS integer_in, UTL::IntS1D &prime_factors, UTL::IntS1D &exponents);
UTL::IntS PowerOf2(UTL::IntS number);
UTL::IntS decimalValue(UTL::IntS inPoints, bool lsbFirst, UTL::IntS1D &inArray);
UTL::IntS  greyEncoder(UTL::IntS symbolVal, UTL::IntS bitsPerSymbol);
void ratApprox(UTL::FloatS number, UTL::IntS1D &reducedFraction);
#endif
