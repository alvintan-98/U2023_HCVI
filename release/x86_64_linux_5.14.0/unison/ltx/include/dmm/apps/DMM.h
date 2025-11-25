#pragma once

///////////////////////////////////////////////////////
//
//      DMM APPS DRIVER
//
///////////////////////////////////////////////////////

#include "EnumVars.h"
#include "GlobalEnums.h"
#include "FloatVars.h"

namespace UTL
{




enum DMM_MEASURE_MODE
{
	DMM_MODE_MEASURE_V,		// Measure voltage
	DMM_MODE_MEASURE_I,		// Measure current
	DMM_MODE_MEASURE_R2W,	// Measure resistance, 2-wire
	DMM_MODE_MEASURE_R4W,	// Measure resistance, 4-wire
	DMM_MODE_MEASURE_POWER,	// Measure power
	DMM_DISCONNECTED		// The DMM is disconnected
};
typedef EnumS<DMM_MEASURE_MODE> DMMMeasureModeS;
typedef EnumM<DMM_MEASURE_MODE> DMMMeasureModeM;
typedef EnumM1D<DMM_MEASURE_MODE> DMMMeasureModeM1D;


class UTL_DMM
{


public:

	static void Initialize(const PinM &Pin);


	static void SetMeasureMode(const PinM &Pin, const DMMMeasureModeS &Mode);


	static DMMMeasureModeM GetMeasureMode(const PinM &Pin);


	static ConnectStateM GetConnectState(const PinM &Pin);


	static void Measure(const PinM &Pin, const FloatS &Range, const FloatS &Resolution, FloatM &Result, const FloatM &SimulatedValue);


	static void SetMeasureSamples(const PinM &Pin, const UnsignedS &Samples);


	static UnsignedM GetMeasureSamples(const PinM &Pin);


	static FloatM GetMeasureRange(const PinM &Pin, FloatM SimulatedValue = 0.0);


	static FloatM GetMeasureResolution(const PinM &Pin);


	static void MeasurePower(const PinM &Pin, const FloatS &Level, FloatM &Result, const FloatM &SimulatedValue);
	static void MeasurePower(const PinM &Pin, const FloatS &Frequency, const FloatS &Level, FloatM &Result, const FloatM &SimulatedValue);


	static FloatM GetPowerFrequency(const PinM &Pin);


	static FloatM GetPowerLevel(const PinM &Pin);
};   // UTL_DMM

#define GPIB_EOS_TERMINATE 0x04
#define GPIB_EOS_END 0x08
#define GPIB_EOS_8BIT 0x10
#define GPIB_EOS_DEFAULT 0x14
#define GPIB_EOS_NEWLINE 0x0A

#define GPIB_MAX_ADDRESS 30


extern UTL_DMM DMM;         /* Instantiated class for "DMM." driver APIs */

} // namespace UTL

