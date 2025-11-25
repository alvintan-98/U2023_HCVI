#include "DiagCommonSupport.h"

void CosineGen (IntS inPoints, IntS numCycles, FloatS ampVpk, FloatS phaseDegs, FloatS1D &outArray)
{
	int numPoints = inPoints, cycles = numCycles;
	double amp = ampVpk, phase = phaseDegs;
	double lArray[numPoints];
	CosineGen(numPoints,cycles,amp,phase,lArray);
	dArray2svFloatS1D (lArray,outArray);

}
void SquareWaveGen (IntS inPoints, FloatS dutyCycle, FloatS ampVpk, FloatS phaseDegs, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double dutyC = dutyCycle, amp = ampVpk, phase = phaseDegs;
	double lArray[numPoints];
	SquareWaveGen(numPoints,dutyC,amp,phase,lArray);
	dArray2svFloatS1D (lArray,outArray);

}
void TriangleWaveGen (IntS inPoints, FloatS ampVpk, FloatS phaseDegs, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double amp = ampVpk, phase = phaseDegs;
	double lArray[numPoints];
	TriangleWaveGen(numPoints,amp,phase,lArray);
	dArray2svFloatS1D (lArray,outArray);

}
void MultitoneGen (IntS numPoints, IntS numTones, IntS1D &toneSet ,FloatS1D &outArray)
{
	int inPoints = numPoints, tones = numTones;
	double lArray[inPoints];
	int lArray2[tones];
	svIntS1D2iArray (toneSet, lArray2);
	MultitoneGen(numPoints, tones, lArray2, lArray);
	dArray2svFloatS1D (lArray,outArray);

}
void QuadratureLoGen (IntS inPoints, IntS numCycles, FloatS ampVpk, FloatS phaseRotationDeg, FloatS1D &LoArrayI, FloatS1D &LoArrayQ )
{
	int numPoints = inPoints, cycles = numCycles;
	double amp = ampVpk, phase = phaseRotationDeg;
	double lArray[numPoints];
	double lArray2[numPoints];
	QuadratureLoGen(numPoints, cycles, amp, phase, lArray, lArray2);
	dArray2svFloatS1D (lArray,LoArrayI);
	dArray2svFloatS1D (lArray2,LoArrayQ);

}