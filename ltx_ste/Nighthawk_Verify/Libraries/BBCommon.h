#pragma once

#include <Unison.h>
#include <UnisonDiag.h>
#include <GNUplotSV.h>
#include <DiagCommonSupport.h> 
#include <RFDiag.h>


// NH Variables declared and initialized in RFTrace.cpp
extern bool APPTrace;
extern bool RFTrace;
extern bool ExpandedDatalog;
extern double DebugMeasDelay;

// Macros
#define APP_TRACE( name , val ) if( APPTrace) std::cout << "APP_TRACE " << __FILE__ << " " << __LINE__ << ": "<< name << " = " << val << std::endl;
#define RF_TRACE_BEGIN if( RFTrace ) RFDIAG.SetDebug( (UTL::RF_DEBUG)(RF_DEBUG_INFO | RF_DEBUG_TRACE) );
#define RF_TRACE_END RFDIAG.SetDebug( RF_DEBUG_OFF );


void    BBComAwgSource       ( PinM nh_port, BoolS nh_awg_50ohm, FloatS nh_bb_frequency, FloatS nh_sample_rate, FloatS nh_samples, UnsignedM loop_count, FloatS nh_amplitude, FloatS nh_dc_offset, BoolS source_dc, FloatS1D &nh_bbi_waveform , FloatS nh_wait_time , StringS source_awg_setup);
void    BBComAwgCreateWaveform   ( PinM nh_port, FloatS nh_bb_frequency, FloatS &Sample_Rate, UnsignedS Samples, FloatS Amplitude, FloatS Phase, StringS my_bb_waves, FloatS1D &my_bbi_waveform, BoolS load_wave, BoolS scale_waveform, BoolS source_dc, UnsignedM loop_count);


void    BBComDigMeasure       ( PinM nh_port, BoolS nh_Dig_50ohm , FloatS nh_bb_frequency, FloatS nh_sample_rate , UnsignedM nh_samples, FloatS nh_dig_lvl, FloatS DigOffset, BoolS source_dc , IntS Num_Avg, RFAverageModeS  Average_Mode, FloatS nh_wait_time , FloatM &MeasVoltageRMS,  FloatM &MeasPower, FloatM1D  &time_domain, FloatM1D  &freq_domain, StringS  source_dig_setup );
FloatM BBComDigMeasureDc( PinM digPin, FloatS digRate, UnsignedM digSamples, FloatS digVRng, FloatS digVoltage, FloatS digOffset, IntS Num_Avg, FloatS digWait );

static std::vector<std::string> split_string(const std::string &st );

double BBComSqrtSumSqs( FloatS1D&  freqDomainArray, int freqDomainLen, int fundBin, int startBin, int stopBin, 
                   bool includeDC, bool includeFund, bool includeHarms, bool includeNoise, double binFreq );

enum BB_CONNECT_T { BB_RFGEN_TO_PS, BB_RFGEN_TO_DIG, BB_AWG_TO_PS, BB_AWG_TO_DMM, BB_AWG_TO_DIG }; 

FloatM DebugBBComDigMeasureDc( PinM digPin, FloatS digRate, UnsignedM digSamples, FloatS digVoltage, FloatS digOffset, IntS Num_Avg );

