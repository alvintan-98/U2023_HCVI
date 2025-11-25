#ifndef SIGNAL_GENERATION_SV_H
#define SIGNAL_GENERATION_SV_H

#include "BasicVars.h"

void CosineGen (UTL::IntS inPoints, UTL::IntS numCycles, UTL::FloatS ampVpk, UTL::FloatS phaseDegs, UTL::FloatS1D &outArray);
void SquareWaveGen (UTL::IntS inPoints, UTL::FloatS dutyCycle, UTL::FloatS ampVpk, UTL::FloatS phaseDegs, UTL::FloatS1D &outArray);
void TriangleWaveGen (UTL::IntS inPoints, UTL::FloatS ampVpk, UTL::FloatS phaseDegs, UTL::FloatS1D &outArray);
void MultitoneGen (UTL::IntS numPoints, UTL::IntS numTones, UTL::IntS1D &toneSet ,UTL::FloatS1D &outArray);
void QuadratureLoGen (UTL::IntS inPoints, UTL::IntS numCycles, UTL::FloatS ampVpk, UTL::FloatS phaseRotationDeg, UTL::FloatS1D &LoArrayI, UTL::FloatS1D &LoArrayQ );
#endif
