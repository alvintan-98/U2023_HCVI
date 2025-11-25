#include <Unison.h>
STISTATUS Set_spectrum_analyzer_center_freq (int gpibAddr, double c_f);
STISTATUS Set_spectrum_analyzer_freq_span (int gpibAddr, double FreqSpan);
STISTATUS Set_spectrum_analyzer_ref_level (int gpibAddr, double RefLevel);
STISTATUS Reset_spectrum_analyzer (int gpibAddr);
FloatS Get_Max_Level(IntS gpibAddr, FloatS Freq);
