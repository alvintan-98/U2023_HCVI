#include "CommonFunction.h"
#include "SupportInstruments.h"

enum RF_MODTEST_MEASURE_TYPE
{
    RF_INSTR_EXTPWM,
    RF_INSTR_AUTOCAL,
    RF_INSTR_EXTFSMR
};
typedef EnumS<RF_MODTEST_MEASURE_TYPE> RFModTestMeasureTypeS;


static const unsigned short CHECK_MAX_GENS = 5; ;//= (unsigned short)RF_GENERATOR_5;

void thctl_gnd_cal();
void rfAdapterRegW_R(IntS segment, IntS slot, IntS address, IntS data);
void rfAdapterRegR(IntS segment, IntS slot, IntS address);
void SetRFMSBPath(IntS Brick, UnsignedS msbIn, UnsignedS msbOut,UnsignedS msbPort, BoolS msbGain);
void SetRFMSBPathMan(IntS segment, IntS slot);

/////////////////////////////////////////////////////////////////////
//=======================================================


