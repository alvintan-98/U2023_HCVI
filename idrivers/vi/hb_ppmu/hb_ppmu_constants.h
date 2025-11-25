//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hb_ppmu_constants.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-03-13 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once

#include "UnisonVars.h"
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTANTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// voltage and current 
static const double HB_PPMU_DEFAULT_CURRENT									= 0.0;
static const double HB_PPMU_MIN_CURRENT 										= 0.0;
static const double HB_PPMU_MAX_CURRENT 										= 0.0;
static const double HB_PPMU_DEFAULT_VOLTAGE 								= 0.0;
static const double HB_PPMU_MIN_VOLTAGE 										= 0.0;
static const double HB_PPMU_MAX_VOLTAGE 										= 0.0;
static const double HB_PPMU_DEFAULT_IRANGE									= 0.0;
static const double HB_PPMU_MIN_IRANGE											= 0.0;
static const double HB_PPMU_MAX_IRANGE											= 0.0;
static const double HB_PPMU_DEFAULT_VRANGE									= 0.0;
static const double HB_PPMU_MIN_VRANGE											= 0.0;
static const double HB_PPMU_MAX_VRANGE											= 0.0;
static const double HB_PPMU_DEFAULT_ICLAMP									= 0.0;
static const double HB_PPMU_MIN_ICLAMP											= 0.0;
static const double HB_PPMU_MAX_ICLAMP											= 0.0;
static const double HB_PPMU_DEFAULT_VCLAMP_POS							= 0.0;
static const double HB_PPMU_MIN_VCLAMP_POS									= 0.0;
static const double HB_PPMU_MAX_VCLAMP_POS									= 0.0;
static const double HB_PPMU_DEFAULT_VCLAMP_NEG							= 0.0;
static const double HB_PPMU_MIN_VCLAMP_NEG									= 0.0;
static const double HB_PPMU_MAX_VCLAMP_NEG									= 0.0;
static const double HB_PPMU_MIN_INIT												= 0.0;

// measure
static const double HB_PPMU_DEFAULT_INVALID_MEASURE_VALUE		= UTL::UTL_FAIL_VALUE;
static const double HB_PPMU_MEASURE_DELAY 									= 0.0;
static const unsigned long HB_PPMU_DEFAULT_MEASURE_SAMPLES	= 0;
static const unsigned long HB_PPMU_MIN_MEASURE_SAMPLES 			= 0;
static const unsigned long HB_PPMU_MAX_MEASURE_SAMPLES 			= 0;
static const double HB_PPMU_DEFAULT_TIMEOUT									= 1.0;
static const double HB_PPMU_MIN_TIMEOUT 										= 0.0;
static const double HB_PPMU_MAX_TIMEOUT 										= 1.0;
static const double HB_PPMU_DEFAULT_DUTY_CYCLE_CREDIT				= 0.0;

static const double HB_PPMU_DEFAULT_FILTER_FREQUENCY				= 0.0;

#define VRANGE_15V 0.0
#define VRANGE_7p5V 0.0
#define VRANGE_7p5V_MIN 0.0
#define VRANGE_7p5V_MAX 0.0
#define VRANGE_15V_MIN 0.0
#define VRANGE_15V_MAX 0.0
#define IRANGE_2uA 0.0
#define IRANGE_20uA 0.0
#define IRANGE_200uA 0.0
#define IRANGE_2mA 0.0
#define IRANGE_25mA 0.0

