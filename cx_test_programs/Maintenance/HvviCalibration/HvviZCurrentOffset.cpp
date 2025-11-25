/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "TestExecApi.h"
#include "HvviCalibration.h"

#include "Hvvi/HvviIDriver.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

bool CalZCurrentOffset (UINT slot)
{
	char comment[512];
	double bandWidth = 20.9 KHz;

	BOOL passFlag = TRUE;
	double offset = 0.0;
	double fs_pos, fs_neg;
	double offsetLimit;
	int channels = hvvi->ChannelCount(slot);
	int i,j;

	tester->DLogTestTitle("Zero Current Offset");

   	for (i = 1 ; i <= channels ; i++)
	{
		ConnectVCalRelayToMeter (slot, i);
		HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);
		ConfigMeterMeasureVoltage (HVVI_RANGE_2P5V);
		hvvi->WaitForPulseReady(slot, i);
		for (j = HVVI_RANGE_5MA ; j <= HVVI_RANGE_5MA ; j++)
		{
			hvvi->RangeMaximum((HVVI_RANGES) j);
			if (hvvi->IsRangeValid(slot, (HVVI_RANGES) j))
			{
				snprintf(comment, sizeof(comment),"%s", GetRangeString((HVVI_RANGES) j));
				hvvi->SetIClamps (slot, i, 100.0, -100.0, (HVVI_RANGES) j);
				hvvi->SetVClamps (slot, i, 5.0, -5.0, HVVI_RANGE_100V);
				hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
				hvvi->GateOff(slot, i, HVVI_GATEOFF_LOW_Z);

				hvvi->WriteRegister (slot, PP_FORCE_GATE_DAC_BASE + ((i-1)*2),0x0000);
				hvvi->WaitWithSlotWrite(1000 * 2, slot);
				MeterMeasure ();//  Dummy measurement to stabilize.
				fs_pos = MeterMeasure ();
				hvvi->WriteRegister (slot, PP_FORCE_GATE_DAC_BASE + ((i-1)*2),0xFFFF);
				hvvi->WaitWithSlotWrite(1000 * 2, slot);
				MeterMeasure ();//  Dummy measurement to stabilize.
				fs_neg = MeterMeasure ();

				hvvi->WriteRegister (slot, PP_FORCE_GATE_DAC_BASE + ((i-1)*2),0x8000);
				hvvi->WaitWithSlotWrite(1000 * 2, slot);
				MeterMeasure ();//  Dummy measurement to stabilize.
				offset = MeterMeasure ();

				offsetLimit = 20 mV;
				passFlag &= tester->DLog ((j == HVVI_RANGE_5MA) ? abs(HVVICAL_AUTONUM) : HVVICAL_AUTONUM,"Low Z Voltage Offset", offset, -offsetLimit, offsetLimit,U_mV, comment, slot, i);

				// double unitsPerBit = (((50 mV) * 2.0) / (double)0xFFFF);
				double unitsPerBit = ((fs_pos - fs_neg) / (double)0xFFFF);

				// STEPREG is unsigned short, i.e. 16 bit
				// Using a signed 32-bit integer here allows the value
				// to overflow in both directions, so the "if" will work.
				signed int dacLong = static_cast<signed int> (offset / unitsPerBit);
				dacLong = dacLong + 32768;
				STEPREG dacValue = static_cast<STEPREG>(dacLong);
				if ( dacLong < 0 || dacLong > 0xFFFF )
				{
					dacValue = 0x8000;
				}

				// Using dacValue causes this to pass when it should fail
				// (bug fix: use dacLong)
				passFlag &= tester->DLog (HVVICAL_AUTONUM,"Low Z Dac Value", dacLong, 0x00000000, 0x0000FFFF, U_HEX32, comment, slot, i);
				hvvi->SetLowZOffset (slot, i, (HVVI_RANGES)j, dacValue);
			}
		}
		ConnectICalRelayToMeter (slot, i);
		HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);
		for (j = HVVI_RANGE_5MA ; j <= HVVI_RANGE_5MA ; j++)
		{
			hvvi->RangeMaximum((HVVI_RANGES) j);
			if (hvvi->IsRangeValid(slot, (HVVI_RANGES) j))
			{
				snprintf(comment, sizeof(comment),"%s", GetRangeString((HVVI_RANGES) j));
				hvvi->SetIClamps (slot, i, 100.0, -100.0, (HVVI_RANGES) j);
				hvvi->SetVClamps (slot, i, 5.0, -5.0, HVVI_RANGE_100V);
				hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
				hvvi->GateOff(slot, i, HVVI_GATEOFF_HIGH_Z);

				hvvi->WriteRegister (slot, PP_FORCE_GATE_DAC_BASE + ((i-1)*2),0x0000);
				hvvi->WaitWithSlotWrite(1000 * 2, slot);
				MeterMeasureCurrent ((HVVI_RANGES) j);//  Dummy measurement to stabilize.
				fs_pos = MeterMeasureCurrent ((HVVI_RANGES) j);
				hvvi->WriteRegister (slot, PP_FORCE_GATE_DAC_BASE + ((i-1)*2),0xFFFF);
				hvvi->WaitWithSlotWrite(1000 * 2, slot);
				MeterMeasure ();//  Dummy measurement to stabilize.
				fs_neg = MeterMeasure ();
				hvvi->WriteRegister (slot, PP_FORCE_GATE_DAC_BASE + ((i-1)*2),0x8000);
				hvvi->WaitWithSlotWrite(1000 * 2, slot);
				MeterMeasure ();//  Dummy measurement to stabilize.
				offset = MeterMeasure ();

				offsetLimit = hvvi->RangeMaximum((HVVI_RANGES) j) * 0.2;
				passFlag &= tester->DLog (HVVICAL_AUTONUM,"High Z Current Offset", offset, -offsetLimit, offsetLimit,U_uA, comment, slot, i);

				//double unitsPerBit = ((hvvi->RangeMaximum((HVVI_RANGES) j) * 2.0) / (double)0xFFFF);
				double unitsPerBit = ((fs_pos - fs_neg) / (double)0xFFFF);

				// STEPREG is unsigned short, i.e. 16 bit
				// Using a signed 32-bit integer here allows the value
				// to overflow in both directions, so the "if" will work.
				signed int dacLong = static_cast<signed int> (offset / unitsPerBit);
				dacLong = dacLong + 32768;
				STEPREG dacValue = static_cast<STEPREG>(dacLong);
				if ( dacLong < 0 || dacLong > 0xFFFF )
				{
					dacValue = 0x8000;
				}

				// Using dacValue causes this to pass when it should fail
				// (bug fix: use dacLong)
				passFlag &= tester->DLog (HVVICAL_AUTONUM,"High Z Dac Value", dacLong, 0x00000000, 0x0000FFFF, U_HEX32, comment, slot, i);
				hvvi->SetHighZOffset (slot, i, (HVVI_RANGES)j, dacValue);
			}
		}
		hvvi->GateOff(slot, i, HVVI_GATEOFF_LOW_Z);
		OpenCalRelay (slot, i);
	}
	g_passFlag &= passFlag;
	return passFlag;
}

