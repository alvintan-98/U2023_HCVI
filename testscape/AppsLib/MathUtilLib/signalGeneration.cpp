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
void CosineGenTemplate (int inPoints, int numCycles, T ampVpk, T phaseDegs, T *outArray )
{
// This function creates a time domain cosinewave, adding a phase of 90deg creates a sine wave.

	double	phaseRads,arg;

	phaseRads = (phaseDegs/180.0)*MLIB_PI;	
	int		i;
	for (i=0; i<inPoints; i++)
	{
		arg = 2.0*MLIB_PI*(double(i))/(double(inPoints)/double(numCycles))+phaseRads;
		outArray[i] = ampVpk*((T)cos(arg));
	}
}

template <class T>
void QuadratureLoGenTemplate (int inPoints, int numCycles, T ampVpk, T phaseRotationDeg, T *LoArrayI, T *LoArrayQ )
{
// This function creates quadrature sine waves for use as an LO for quadrature modulation.

	double	phaseRads,arg;

	phaseRads = (phaseRotationDeg/180.0)*MLIB_PI;	
	int		i;
	for (i=0; i<inPoints; i++)
	{
		arg = 2.0*MLIB_PI*(double(i))/(double(inPoints)/double(numCycles))+phaseRads;
		LoArrayI[i] = ampVpk*((T)cos(arg));
		LoArrayQ[i] = -1.0*ampVpk*((T)sin(arg));  // USB Suppression assumed for downconversion
	}
}

template <class T>
void SquareWaveGenTemplate (int inPoints, T dutyCycle, T ampVpk, T phaseDegs, T *outArray )
{
// This function creates one cycle of a square wave with arbitrary duty cycle, peak amplitude and phase
// shift relative to its period.

	int shiftPoints,highPoints;
	T   *tempArray1;
	int		i;

	highPoints = (int)((T)(inPoints)*dutyCycle);
	shiftPoints = (int)((T)(inPoints)*(phaseDegs/360.0));
	tempArray1 = new T[inPoints];
	tempArray1[0] = 0.0; 

	for (i=0; i<inPoints; i++)
	{
		if (i < highPoints)
			tempArray1[i] = ampVpk;
		else
			tempArray1[i] = -1.0*ampVpk;
	}
	ArrayShift (inPoints, shiftPoints, tempArray1 ,outArray);
	delete [] tempArray1;
}

template <class T>
void TriangleWaveGenTemplate (int inPoints, T ampVpk, T phaseDegs, T *outArray )
{
// This function creates one cycle of a triangle wave with arbitrary peak amplitude and phase
// shift relative to its period.

	T   *tempArray1;
	int		i,shiftPoints;
	shiftPoints = (int)((T)(inPoints)*(phaseDegs/360.0));

	tempArray1 = new T[inPoints];

	for (i=0; i<inPoints/2; i++)
	{
		tempArray1[i] = ampVpk*(1.0-2.0*(T)(i)/(T)(inPoints/2));
		tempArray1[i+inPoints/2] = -1.0*tempArray1[i];
	}
	ArrayShift (inPoints, shiftPoints, tempArray1 ,outArray);
	delete [] tempArray1;
}

template <class T>
void MultitoneGenTemplate (int numPoints, int numTones, int *toneSet ,T *outArray)
{
// This function uses the Neuman-Schroeder method for multitone generation with minimal
	// crest factor.
	T	*tempArray1;
	tempArray1 = new T[numPoints];

	ArrayZero(numPoints,tempArray1);

	T amp;
	double phase;
	int i;
	tempArray1[0] = 0.0;
	tempArray1[1] = 0.0;
	amp = (T)(numPoints/2.0)/sqrt((T)(numTones));

	for (i=0; i<numTones; i++)
	{
		phase = double(-1*(i+1)*(i+1))*MLIB_PI/(double)(numTones);
		tempArray1[toneSet[i]*2] = amp*(T)cos(phase);
		tempArray1[toneSet[i]*2+1] = amp*(T)sin(phase);
	}

	RIFFT (tempArray1, outArray, numPoints);
	delete [] tempArray1;
}

// define header functions here

void CosineGen (int inPoints, int numCycles, double ampVpk, double phaseDegs, double *outArray)
{
	CosineGenTemplate(inPoints,numCycles,ampVpk,phaseDegs,outArray);
}
void CosineGen (int inPoints, int numCycles, float ampVpk, float phaseDegs, float *outArray)
{
	CosineGenTemplate(inPoints,numCycles,ampVpk,phaseDegs,outArray);
}

void TriangleWaveGen (int inPoints, double ampVpk, double phaseDegs, double *outArray)
{
	TriangleWaveGenTemplate(inPoints,ampVpk,phaseDegs,outArray);
}
void TriangleWaveGen (int inPoints, float ampVpk, float phaseDegs, float *outArray)
{
	TriangleWaveGenTemplate(inPoints,ampVpk,phaseDegs,outArray);
}

void SquareWaveGen (int inPoints, double dutyCycle, double ampVpk, double phaseDegs, double *outArray)
{
	SquareWaveGenTemplate(inPoints,dutyCycle,ampVpk,phaseDegs,outArray);
}
void SquareWaveGen (int inPoints, float dutyCycle, float ampVpk, float phaseDegs, float *outArray)
{
	SquareWaveGenTemplate(inPoints,dutyCycle,ampVpk,phaseDegs,outArray);
}
void MultitoneGen (int numPoints, int numTones, int *toneSet ,double *outArray)
{
	MultitoneGenTemplate(numPoints,numTones,toneSet,outArray);
}
void MultitoneGen (int numPoints, int numTones, int *toneSet ,float *outArray)
{
	MultitoneGenTemplate(numPoints,numTones,toneSet,outArray);
}
void QuadratureLoGen (int inPoints, int numCycles, double ampVpk, double phaseRotationDeg, double *LoArrayI, double *LoArrayQ )
{
	QuadratureLoGenTemplate(inPoints,numCycles,ampVpk,phaseRotationDeg,LoArrayI,LoArrayQ);
}
void QuadratureLoGen (int inPoints, int numCycles, float ampVpk, float phaseRotationDeg, float *LoArrayI, float *LoArrayQ )
{
	QuadratureLoGenTemplate(inPoints,numCycles,ampVpk,phaseRotationDeg,LoArrayI,LoArrayQ);
}

