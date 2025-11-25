#include "CommonFunction.h"


/////////////////////////////////////////////////////////////////////
//=======================================================

void SwgSource(PinML swgPins, DSPConnectPathS Connect, FloatS Range, FloatS SampleRate, UnsignedS AwgNumSamples,
               FloatS Frequency, FloatS waveAmpl);
FloatM2D DigMeas( PinML DigPins, DSPConnectPathS DigConnect, FloatS DigFilterFreq, FloatS  DigRange, FloatS  DigOffset,
              FloatS DigSampleRate, UnsignedS DigSamples, UnsignedS DigNumAverages, BoolS  DigUtp, BoolS debugPlot) ;
