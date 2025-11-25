/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 
#include <math.h>
#include "mathConstants.h"
template <class T>
void ComplexConjugateTemplate (int inPoints, T *inArray ,T *outArray)
{
// This function takes in a complex array in the form of cosine sine pairs
// and returns the complex conjugate of the data 

	int		i;
	for (i=0; i<inPoints; i++)
	{
		if ((i%2) == 0) //even elements are real
			outArray[i] = inArray[i];
		else
			outArray[i] = (T)(-1.0)*inArray[i]; // odds are imaginary
	}	
}
template <class T>
void ComplexAddTemplate (int inPoints, T *inArray1, T *inArray2 ,T *outArray)
{
// This function takes in two complex arrays in the form of cosine sine pairs (cartesian)
// and returns the complex sum.  If inPoints = 2 then the operation is simple complex  

	int		i;

	for (i=0; i<inPoints; i=i+2)
	{
		outArray[i] = inArray1[i]+inArray2[i];
		outArray[i+1] = inArray1[i+1]+inArray2[i+1];
	}
}
template <class T>
void ComplexSubtractTemplate (int inPoints, T *inArray1, T *inArray2 ,T *outArray)
{
// This function takes in two complex arrays in the form of cosine sine pairs (cartesian)
// and returns the complex difference.  If inPoints = 2 then the operation is simple complex  

	int		i;

	for (i=0; i<inPoints; i=i+2)
	{
		outArray[i] = inArray1[i]-inArray2[i];
		outArray[i+1] = inArray1[i+1]-inArray2[i+1];
	}
}
template <class T>
void ComplexMultiplyTemplate (int inPoints, T *inArray1, T *inArray2 ,T *outArray)
{
// This function takes in two complex arrays in the form of cosine sine pairs
// and returns the complex product.  If inPoints = 2 then the operation is simple complex  

	int		i;

	for (i=0; i<inPoints; i=i+2)
	{
		outArray[i] = ((inArray1[i])*(inArray2[i])-(inArray1[i+1])*(inArray2[i+1]));
		outArray[i+1] = ((inArray1[i])*(inArray2[i+1])+(inArray1[i+1])*(inArray2[i]));
	}
}
template <class T>
void ComplexDivideTemplate (int inPoints, T *inArray1, T *inArray2 ,T *outArray)
{
// This function takes in two complex arrays in the form of cosine sine pairs
// and returns the complex ratio.  If inPoints = 2 then the operation is simple complex  

	T   *tempArray2;
	T	modulus;
	int		i;
	tempArray2 = new T[inPoints];
	ComplexConjugate (inPoints, inArray2 ,tempArray2);
	for (i=0; i<inPoints; i=i+2)
	{
		modulus = tempArray2[i]*tempArray2[i]+tempArray2[i+1]*tempArray2[i+1];
		outArray[i] = ((inArray1[i])*(tempArray2[i])-(inArray1[i+1])*(tempArray2[i+1]))/modulus; 
		outArray[i+1] = ((tempArray2[i])*(inArray1[i+1])+(inArray1[i])*(tempArray2[i+1]))/modulus;
	}
	delete [] tempArray2;
}
template <class T>
void CartesianToPolarTemplate (int inPoints, T *inArray ,T *outArray)
{
// This function takes in a complex cartesian array in the form of real imag pairs
// and returns the polar format 

	int		i;

	for (i=0; i<inPoints; i=i+2)
	{

		outArray[i] = sqrt(inArray[i]*inArray[i]+inArray[i+1]*inArray[i+1]); 
		outArray[i+1] = atan2(inArray[i+1],inArray[i]);
	}
}
template <class T>
void PolarToCartesianTemplate (int inPoints, T *inArray ,T *outArray)
{
// This function takes in a complex polar array in the form of mag phase pairs
// and returns the polar format 

	int		i;

	for (i=0; i<inPoints; i=i+2)
	{

		outArray[i] = inArray[i]*cos(inArray[i+1]); 
		outArray[i+1] = inArray[i]*sin(inArray[i+1]);
	}
}

// define header functions using templates here

void ComplexConjugate (int inPoints, double *inArray ,double *outArray)
{
	ComplexConjugateTemplate (inPoints, inArray ,outArray);
}
void ComplexConjugate (int inPoints, float *inArray ,float *outArray)
{
	ComplexConjugateTemplate (inPoints, inArray ,outArray);
}

void ComplexMultiply (int inPoints, double *inArray1, double *inArray2 ,double *outArray)
{
	ComplexMultiplyTemplate (inPoints, inArray1, inArray2 ,outArray);
}
void ComplexMultiply (int inPoints, float *inArray1, float *inArray2 ,float *outArray)
{
	ComplexMultiplyTemplate (inPoints, inArray1, inArray2 ,outArray);
}

void ComplexAdd (int inPoints, double *inArray1, double *inArray2 ,double *outArray)
{
	ComplexAddTemplate (inPoints, inArray1, inArray2 ,outArray);
}
void ComplexAdd (int inPoints, float *inArray1, float *inArray2 ,float *outArray)
{
	ComplexAddTemplate (inPoints, inArray1, inArray2 ,outArray);
}

void ComplexSubtract (int inPoints, double *inArray1, double *inArray2 ,double *outArray)
{
	ComplexSubtractTemplate (inPoints, inArray1, inArray2 ,outArray);
}
void ComplexSubtract (int inPoints, float *inArray1, float *inArray2 ,float *outArray)
{
	ComplexSubtractTemplate (inPoints, inArray1, inArray2 ,outArray);
}

void ComplexDivide (int inPoints, double *inArray1, double *inArray2 ,double *outArray)
{
	ComplexDivideTemplate (inPoints, inArray1, inArray2 ,outArray);
}
void ComplexDivide (int inPoints, float *inArray1, float *inArray2 ,float *outArray)
{
	ComplexDivideTemplate (inPoints, inArray1, inArray2 ,outArray);
}

void CartesianToPolar (int inPoints, double *inArray ,double *outArray)
{
	CartesianToPolarTemplate (inPoints, inArray ,outArray);
}
void CartesianToPolar (int inPoints, float *inArray ,float *outArray)
{
	CartesianToPolarTemplate (inPoints, inArray ,outArray);
}
void PolarToCartesian (int inPoints, double *inArray ,double *outArray)
{
	PolarToCartesianTemplate (inPoints, inArray ,outArray);
}
void PolarToCartesian (int inPoints, float *inArray ,float *outArray)
{
	PolarToCartesianTemplate (inPoints, inArray ,outArray);
}

