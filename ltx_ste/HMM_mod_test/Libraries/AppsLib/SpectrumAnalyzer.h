#include <Unison.h>
#include "RavenGlobals.h"
#include "GIDrivers.h"




#define MARKER1_NOISE_STATE "CALC:MARK1:FUNC:NOIS"
#define MARKER2_NOISE_STATE "CALC:MARK2:FUNC:NOIS"
#define MARKER3_NOISE_STATE "CALC:MARK3:FUNC:NOIS"
#define MARKER4_NOISE_STATE "CALC:MARK4:FUNC:NOIS"
#define MARKER1_NOISE_RESULT "CALC:MARK1:FUNC:NOIS:RES?"
#define MARKER2_NOISE_RESULT "CALC:MARK2:FUNC:NOIS:RES?"
#define MARKER3_NOISE_RESULT "CALC:MARK3:FUNC:NOIS:RES?"
#define MARKER4_NOISE_RESULT "CALC:MARK4:FUNC:NOIS:RES?"
STISTATUS Spectrum_analyzer_inventory(int gpibAddr, char *name);
STISTATUS Set_spectrum_analyzer_center_freq (int gpibAddr, double c_f);
STISTATUS Set_spectrum_analyzer_sweep_time (int gpibAddr, double time);
STISTATUS Set_spectrum_analyzer_RBW (int gpibAddr, double rbw);
STISTATUS Set_spectrum_analyzer_freq_range(int gpibAddr, double StartFreq, double StopFreq);
STISTATUS Set_spectrum_analyzer_freq_span (int gpibAddr, double FreqSpan);
STISTATUS Set_spectrum_analyzer_ref_level (int gpibAddr, double RefLevel);
STISTATUS Read_max_level_from_spectrum(int gpibAddr, double *maxLevel, double Freq);
STISTATUS Read_max_level_from_spectrum_Ref(int gpibAddr, double* maxLevel, double Freq, double RefLevel);
STISTATUS Reset_spectrum_analyzer (int gpibAddr);
//----------------------------------------------------
FloatS CarriesToNoise1Hz(IntS gpibAddr, FloatS Freq, FloatS BWMeasure, FloatS RefLevel);
FloatS GetLevelFromReceive(IntS gpibAddr, FloatS Freq);
FloatS GetLevelFromPowerMeter(IntS gpibAddr, FloatS Freq);
FloatS Get_Max_Level(IntS gpibAddr, FloatS Freq);
FloatS GetPhaseNoiseLevel(IntS gpibAddr);
FloatS GetNoiseLevel(IntS gpibAddr, IntS MarkerNum);
FloatS1D GetNoise10k100k1M(IntS gpibAddr, FloatS Freq);
BoolS GpibInit();
void Spec_Freq_Span(IntS gpibAddr, FloatS FreqSpan);
void FSMRInitial(IntS gpibAddr, StringS SpecAnName);
void SetReceiveToFreq(IntS gpibAddr, FloatS Freq);

//STISTATUS ReadPhaseNoiseMarker(IntS gpibAddr);
//STISTATUS ReadNoiseMarker(IntS gpibAddr, IntS MarkerNum);


               

