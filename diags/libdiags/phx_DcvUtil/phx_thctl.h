#pragma once

#include "UnisonDriver.h"

class systemThctl
{
public:
	systemThctl()
	{};
	~systemThctl()
	{};

public:
	static void SetRelay(UnsignedS slot, StringS relayName, BoolS state);
	static void InitDCSubSystem(IntS slot);
	static void SetReferenceResistorMux(IntS slot, SYSDiagRefResistorS resistor);
	static void SetVoltageForceRelays(IntS slot, BoolS relayState);
	static void SetCurrentForceRelays(IntS slot, BoolS relayState);
	static void SetVoltageMeasureRelays(IntS slot, BoolS relayState);
	static void SetVoltagePolarity(IntS slot, FloatS polarity);
	static void ForceVoltageDAC(IntS slot, FloatS voltage, FloatS vrange);
	static void ForceCurrentDAC(IntS slot, FloatS current, FloatS irange);
	static void SetVoltageRange(IntS slot, FloatS vrange);
	static void SetVoltageForceConfig(IntS slot, FloatS voltage, FloatS vrange);
	static FloatS MeasureVoltage(IntS slot, FloatS sim = 0.0);
	static void MeasureSetup(IntS slot, IntS instance, IntS num_samples, FloatS sample_period, BoolS must_use_hw);
	static void ReadMeasured(IntS slot, IntS instance, IntS num_samples, FloatS1D &result, FloatS1D sim_value);
//	static StringS GetInstrumentNameForSlot(IntS slot);
	static void WriteRegister(UnsignedS regAddr, IntS slot, IntS segment, UnsignedS value);
	static BoolS CheckStatus(StringS statusItem, IntS slot, IntS segment, BoolS sim);
	static BoolS IsCalibrated(int slot);

};
