/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//#include <string>
//using namespace std;
/*
BOOL InstrumentResetGpib(int gpibAddr);
BOOL InstrumentWriteGpib(int gpibAddr, char* command, int bytes);
BOOL InstrumentReadGpib (int gpibAddr, char* readString, int maxLength);
*/
BOOL Spectrum_analyzer_inventory(int gpibAddr, char *name);
BOOL Set_spectrum_analyzer_center_freq (int gpibAddr, double c_f);
BOOL Set_spectrum_analyzer_freq_range(int gpibAddr, double StartFreq, double StopFreq);
BOOL Set_spectrum_analyzer_freq_span (int gpibAddr, double FreqSpan);
BOOL Set_spectrum_analyzer_ref_level (int gpibAddr, double RefLevel);
BOOL Put_spectrum_thd_to (int gpibAddr, double *thd, double *harmonics);
BOOL Put_spectrum_noise_to (int gpibAddr, double *noiseLevel, double *maxPeak);
BOOL Read_max_level_from_spectrum(int gpibAddr, double *maxLevel, double Freq);
BOOL Reset_spectrum_analyzer (int gpibAddr);
void InstrumentWaitmSec(float delay);
