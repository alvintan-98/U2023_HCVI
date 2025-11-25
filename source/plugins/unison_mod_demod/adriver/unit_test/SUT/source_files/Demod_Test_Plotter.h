#pragma once

// #include <Unison.h>
// #include <iostream>
// #include <UTL_ModDemod.h>
// #include "DlogMod.h"
// #include "Routines.h"

void generateWaveform     ( FloatM1D &myvarx, IntS cycles, FloatS phase );
void generateWaveformM    ( FloatM1D &myvarx, IntM cycles, FloatM phase );

void generate_sin_waveform( FloatS1D &myvarx, IntS smpls );

bool PlotterTest();
