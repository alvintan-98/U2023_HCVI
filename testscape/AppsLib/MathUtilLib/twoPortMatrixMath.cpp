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


void TwoPortMatrixConjugate (dcomplex (*inMatrix)[2][2] ,dcomplex (*outMatrix)[2][2])
{
// This function takes in a freq domain array in the form of cosine sine pairs
// and returns the complex conjugate of the data 

	dcomplex   (*tempArray1)[2][2];
	int i,j;

	tempArray1 = inMatrix;

	for (i=0;i<2;i++)
	{
		for (j=0;j<2;j++)
		{
			outMatrix[i][j]->re = tempArray1[i][j]->re;
			outMatrix[i][j]->im = -1.0*tempArray1[i][j]->im;
		}
	}
}

