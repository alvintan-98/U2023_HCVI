/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef COMPLEX_MATH_H
#define COMPLEX_MATH_H
void ComplexConjugate (int inPoints, double *inArray ,double *outArray);
void ComplexMultiply (int inPoints, double *inArray1, double *inArray2 ,double *outArray);
void ComplexAdd (int inPoints, double *inArray1, double *inArray2 ,double *outArray);
void ComplexSubtract (int inPoints, double *inArray1, double *inArray2 ,double *outArray);
void ComplexDivide (int inPoints, double *inArray1, double *inArray2 ,double *outArray);
void CartesianToPolar (int inPoints, double *inArray ,double *outArray);
void PolarToCartesian (int inPoints, double *inArray ,double *outArray);

void ComplexConjugate (int inPoints, float *inArray ,float *outArray);
void ComplexMultiply (int inPoints, float *inArray1, float *inArray2 ,float *outArray);
void ComplexAdd (int inPoints, float *inArray1, float *inArray2 ,float *outArray);
void ComplexSubtract (int inPoints, float *inArray1, float *inArray2 ,float *outArray);
void ComplexDivide (int inPoints, float *inArray1, float *inArray2 ,float *outArray);
void CartesianToPolar (int inPoints, float *inArray ,float *outArray);
void PolarToCartesian (int inPoints, float *inArray ,float *outArray);

#endif
