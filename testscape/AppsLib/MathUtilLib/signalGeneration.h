/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved

 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef SIGNAL_GENERATION_H
#define SIGNAL_GENERATION_H
void CosineGen (int inPoints, int numCycles, double ampVpk, double phaseDegs, double *outArray);
void SquareWaveGen (int inPoints, double dutyCycle, double ampVpk, double phaseDegs, double *outArray);
void TriangleWaveGen (int inPoints, double ampVpk, double phaseDegs, double *outArray);
void MultitoneGen (int numPoints, int numTones, int *toneSet ,double *outArray);
void QuadratureLoGen (int inPoints, int numCycles, double ampVpk, double phaseRotationDeg, double *LoArrayI, double *LoArrayQ );

void CosineGen (int inPoints, int numCycles, float ampVpk, float phaseDegs, float *outArray);
void SquareWaveGen (int inPoints, float dutyCycle, float ampVpk, float phaseDegs, float *outArray);
void TriangleWaveGen (int inPoints, float ampVpk, float phaseDegs, float *outArray);
void MultitoneGen (int numPoints, int numTones, int *toneSet ,float *outArray);
void QuadratureLoGen (int inPoints, int numCycles, float ampVpk, float phaseRotationDeg, float *LoArrayI, float *LoArrayQ );
#endif

