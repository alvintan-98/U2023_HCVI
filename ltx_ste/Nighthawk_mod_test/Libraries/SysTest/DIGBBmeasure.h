#include <Unison.h>
#include "UnisonIncludeDiag.h"



FloatS DIGBBmeasure ( PinM msrPin , PinM srcPin , FloatS toneFreq);
IntS CalculateBin (int N, double Fs, FloatS Ftone);

enum DIG_CAL_PATH{PATH_16 = 0, PATH_4, PATH_1P55, PATH_END};
enum DIG_TERM {TERM_50OHM = 0, TERM_HIZ, TERM_END};

StringS pathToString(const DIG_CAL_PATH &path);
StringS TermToString(const DIG_TERM &termination);

FloatS MeasureDcWithDig(const unsigned &nonZeroBasedChannel);

typedef struct
{
    FloatS bbOffsetGainHlim;
    FloatS bbOffsetGainLlim;
    
    FloatS bbOffsetOffsetHlim;
    FloatS bbOffsetOffsetLlim;
    
    FloatS bbOffsetCheckHlim;
    FloatS bbOffsetCheckLlim;
    
    FloatS bbPathGainHlim;
    FloatS bbPathGainLlim;


}DigBBLimits;




DigBBLimits GetDigBBLimits(const DIG_CAL_PATH &path);
RFNHDigBBGainS PathToGain(const DIG_CAL_PATH &path);
StringS PathToString(const DIG_CAL_PATH &path);
RFNHDigBBImpedanceS TermToImpedance(const DIG_TERM &termination);
StringS TermToString(const DIG_TERM &termination);
FloatS MeasureDcWithDig(const unsigned &nonZeroBasedChannel);
