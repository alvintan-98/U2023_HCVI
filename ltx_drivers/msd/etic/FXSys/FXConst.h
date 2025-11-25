#ifndef FXCONST_H
#define FXCONST_H

#include <evx_typedefs.hxx>
#include "FX1PatternLimits.h"

// stub for internal use with pattern memories.
// Should be used whenever "process_t process" parameter is required
#define MSD_LOADER_PROC 1

const unsigned long INVALID_ADDR = 0xFFFFFFFF;
const unsigned long LLA_CLEAR = INVALID_ADDR - 1;

const int Num_MSD_TimeSets = MSD_MAX_TSET_COUNT	;
const int Num_MSD_WaveSets = MSD_MAX_TSET_COUNT * 2;
const int Num_MSD_Pins = 1024;
const int Num_MSD_MasterClocks = 2;
const int Num_MSD_Backplanes = 4;
const int Num_MSD_Pins_per_PEC = 16;
const int Num_MSD_Pins_per_PATGEN = 4;
const int Num_MSD_TMU_Pins = 12;	// FXTMU4_TRIG - FXTMU1_A

const int Num_MSD_PECs = Num_MSD_Pins / (Num_MSD_Pins_per_PEC*2);
const unsigned Num_MSD_Slot_Mask = 0x1F;
const int Num_MSD_Pins_per_Backplane = (Num_MSD_Pins/2) / Num_MSD_Backplanes;
//const int Num_MSD_PECs_per_Backplane = Num_MSD_Pins_per_Backplane / Num_MSD_Pins_per_PEC;
const int Num_MSD_Segments = 8;

const double MSD_MCLK_Max_Freq = 50e6;
const double MSD_MCLK_Min_Freq = 49e6;
const double MSD_MCLK_Min_Freq_5_Percent = 47.5e6;
const double MSD_MCLK_Resolution = 1/(double)64;
const double MSD_BASE_PER_Tick = 1/(double)320;
const double MSD_MCLK2BASE_PER_Ratio = 32;
const double MSD_BASE_PER2Resolution_Ratio = 32;
const double MSD_Min_BASE_PER = 1/MSD_MCLK_Max_Freq/MSD_MCLK2BASE_PER_Ratio;
const double MSD_Max_BASE_PER = 1/MSD_MCLK_Min_Freq/MSD_MCLK2BASE_PER_Ratio;
const unsigned MSD_Max_Period_Word = 0xFFFFFFF;
const double MSD_Min_TS_PER = MSD_Min_BASE_PER * 8;
const double MSD_Max_TS_PER = MSD_Max_BASE_PER * MSD_Max_Period_Word / 32;
const double MSD_Min_TS_PER_Resolution = MSD_Min_BASE_PER / MSD_BASE_PER2Resolution_Ratio;
const double MSD_Max_TS_PER_Resolution = MSD_Max_BASE_PER / MSD_BASE_PER2Resolution_Ratio;
const double MSD_Min_DVM_PER = 1/180e6;

const double MSD_Min_A0_PER = 30e-9;
const double MSD_Max_A0_PER = MSD_Max_BASE_PER * MSD_Max_Period_Word / 32;

const unsigned MSD_Max_TG_Word = 0x3FFFF;
const unsigned MSD_Max_EMR_TG_Word = 0xFFFFFFF; // extended mode - no bigger than the period
const double   MSD_Max_TG_Delay = 5.098e-6; // has cal factor budget

// SPR108591 disables msd EMR mode until hardware fixed.
const double   MSD_Max_EMR_TG_Delay = MSD_Max_TG_Delay;
// const double   MSD_Max_EMR_TG_Delay = MSD_Max_TS_PER_Resolution * MSD_Max_EMR_TG_Word;

//TMU constants
const double TMU_TIME_DELAY_TICK = (1.0/160.0e6);  //in seconds
const float MSD_MAX_COMP_VOLTAGE = 2.5;
const float MSD_MIN_COMP_VOLTAGE = -2.5;
const double MSD_MAX_HYST_VOLTAGE = 0.1e-3;     //based on rogers spec
const float MSD_MIN_HYST_VOLTAGE = 0.0;
const unsigned MSD_TMU_MAX_SAMPLES = 8388606/2;
const unsigned MSD_TMU_MIN_SAMPLES = 1;
const unsigned MSD_TMU_MAX_PERIODS = 8388606;
const unsigned MSD_TMU_MIN_PERIODS = 1;
const unsigned MSD_TMU_MIN_EVENTS = 1;
const unsigned MSD_TMU_MAX_EVENTS_INTERNAL_MEMORY = 1000;
const unsigned MSD_TMU_MAX_EVENTS =(16 * 1024 * 1024);
const unsigned MSD_TMU_MAX_TIMEOUT = 5;
const unsigned MSD_TMU_MIN_TIMEOUT = 0;
const double MSD_TMU_MAX_TIME_DELAY=((1<<28)-1)*TMU_TIME_DELAY_TICK;
const double MSD_TMU_MIN_TIME_DELAY=25e-9;
const float MSD_TMU_MAX_START_EVENT_DELAY=((1<<24)-2);
const float MSD_TMU_MIN_START_EVENT_DELAY=0.;

const unsigned MSD_TMU_MAX_DUTY_EVENTS = 2097152;
const unsigned MSD_TMU_MAX_TED_EVENTS = 4194304;

#define MSD_MAX_SEGMENT_COUNT 8

const int32 MSD_TGMODE = 0x00018000;
const int32 MSD_ENABLE_PREV_TIMING_SET = 0xC0000000;

const int32 MSD_KA_SWITCH_ADDR = 0x000000FFF;



#endif //FXCONST_H
