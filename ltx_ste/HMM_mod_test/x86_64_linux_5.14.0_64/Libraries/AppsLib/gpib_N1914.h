#include <Unison.h>
#define MAX_BUF			512

static const bool  debugPrint_N1914 = false; 
StringS        Talk_N1914( UnsignedS GPIBAddress,StringS data);
bool           Initalise_N1914(void);       //initalises 1N914 GPIB RF power meter 
StringS        ReadPower_N1914(UnsignedS channel = 1);
void           ClearErrors_N1914(void);
StringS        ReadError_N1914(void);
void           Configure_N1914(FloatS frequency, IntS level = 0,UnsignedS averages = 4, UnsignedS displayDigits = 3);
void           Reset_N1914(void);
TMResultM      CheckStatus_N1914();
TMResultM      Calibrate_N1914();
TMResultM      CheckCalibration_N1914();
StringS        Zero_N1914();







