#ifndef COMPLEX_MATH_SV_H
#define COMPLEX_MATH_SV_H

#include "BasicVars.h"

void ComplexMultiply (UTL::IntS inPoints, UTL::FloatS1D &inArray1, UTL::FloatS1D &inArray2 ,UTL::FloatS1D &outArray);
void ComplexSubtract (UTL::IntS inPoints, UTL::FloatS1D &inArray1, UTL::FloatS1D &inArray2 ,UTL::FloatS1D &outArray);
void ComplexDivide (UTL::IntS inPoints, UTL::FloatS1D &inArray1, UTL::FloatS1D &inArray2 ,UTL::FloatS1D &outArray);
void ComplexConjugate (UTL::IntS inPoints, UTL::FloatS1D &inArray ,UTL::FloatS1D &outArray);
void ComplexAdd (UTL::IntS inPoints, UTL::FloatS1D &inArray1, UTL::FloatS1D &inArray2 ,UTL::FloatS1D &outArray);
void CartesianToPolar (UTL::IntS inPoints, UTL::FloatS1D &inArray ,UTL::FloatS1D &outArray);
void PolarToCartesian (UTL::IntS inPoints, UTL::FloatS1D &inArray ,UTL::FloatS1D &outArray);
#endif
