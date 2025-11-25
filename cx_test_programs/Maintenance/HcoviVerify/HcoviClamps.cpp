/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Voltage Clamp Check
// ========================================================================= 

#include "HcoviVerify.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::

#define LO_VCLAMP_SPEC 0.0
#define HI_VCLAMP_SPEC 0.32

bool VerifyVoltageClamps( UINT slot)
{
	// =========================================================================
	// This test will set the voltage clamps to a Percentage (25%, 50%, 75% and 
	// 100%)of the voltage range. It force current (100uA) and with no load
	// (open circuit). The voltage will be measured to ensure it is at the
	// Vclamp value.
	// ========================================================================= 
    char comment[512];
    double measured1;
    int m_time = 3;
	int channel;
	int per_range;
	double vclamp, vclampLo, vclampHi;
	double Pvclamp, Nvclamp;
	BOOL passFlag = TRUE;

    tester->DLogTestTitle("HCOVI Verify Voltage Clamps");

	hcovi->BoardInit( slot);
	milliSecDly(slot, 10);

		for ( channel = 1 ; channel <= 8 ; channel++)
			for ( per_range = 25 ; per_range <= 100 ; per_range= per_range + 25)
			{

				hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

				hcovi->GateOn( slot, channel);  

				sprintf(comment,"%d Percent of VClamp range +8V/-2V", per_range);
				vclamp = hcovi->RangeMaximum(HCOVI_RANGE_8V);

				/* Percent of range*/
				Pvclamp = vclamp * (float(per_range)/100.0);
				Nvclamp = -2.0 * (float(per_range)/100.0);

				hcovi->SetCurrent( slot, channel, 0.0001, Pvclamp, Nvclamp, HCOVI_RANGE_500UA);
				milliSecDly(slot, m_time);
				hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
				vclampLo = Pvclamp - LO_VCLAMP_SPEC;
				vclampHi = Pvclamp + HI_VCLAMP_SPEC;
	    		passFlag &= tester->DLog(per_range==25 ? abs(HCOVIVFY_AUTONUM) : HCOVIVFY_AUTONUM, "VClamps, Force I Measure V", measured1, vclampLo, vclampHi, U_V, comment, slot, channel);

				hcovi->SetCurrent( slot, channel, -0.0001, Pvclamp, Nvclamp, HCOVI_RANGE_500UA);
				milliSecDly(slot, m_time);
				hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
				vclampLo = Nvclamp + LO_VCLAMP_SPEC;
				vclampHi = Nvclamp - HI_VCLAMP_SPEC;
	    		passFlag &= tester->DLog(HCOVIVFY_AUTONUM, "VClamps, Force I Measure V", measured1, vclampHi, vclampLo, U_V, comment, slot, channel);

				hcovi->GateOff( slot, channel);
		}

	hcovi->BoardInit( slot);
	g_passFlag &= passFlag;
	return passFlag;
}

#define LO_ICLAMP_SPEC 0.0
#define HI_ICLAMP_SPEC 0.1

bool VerifyCurrentClamps ( UINT slot)
{
	// =========================================================================
	// This test will set the current clamps to a Percentage (5% and 100%)of the
	// current range. It force voltage (0.5V) and with no load (connected to GND
	// via CalBus and the SBA board). 
	// The current will be measured to ensure it is at the Iclamp value.
	// ========================================================================= 
    char comment[512];
    double measured1;
    int m_time = 3;
	int channel;
	int units;
	int irange;
	int per_range;
	double iclamp, iclampNom, iclampHi, iclampLo;
	BOOL passFlag = TRUE;
	UINT sbaSlot = SbaSlotForCageSlot(slot);
	
    tester->DLogTestTitle("HCOVI Verify Current Clamps");

	sba->BoardInit(sbaSlot);
	hcovi->BoardInit( slot);
	WaitmSec (10);

		/* connect the channel to GND via the CAL bus. */
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K4
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE); //SSBA relay K10
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //SSBA relay K8
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE); //SSBA relay K14

		for ( channel = 1 ; channel <= 8 ; channel++)
        {

			hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			/* connect the channel to GND via the CAL bus. */
			hcovi->SetRelays( slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
			irange = HCOVI_RANGE_1A;    // Changed for -01, Only one Iclamp range 1A
            units = (STI_UNITS)U_A;
			for ( per_range = 10 ; per_range <= 50 ; per_range= per_range + 10)
			{
				hcovi->GateOn( slot, channel);  

				sprintf(comment,"%d Percent of IClamp %s", per_range, GetRangeString((HCOVI_RANGES)irange));
				iclamp = hcovi->RangeMaximum((HCOVI_RANGES)irange);

				iclampNom = iclamp * (float(per_range)/100.0);
				iclampLo = iclampNom - LO_ICLAMP_SPEC;
				iclampHi = iclampNom + HI_ICLAMP_SPEC;


				hcovi->SetVoltage( slot, channel, 3.0, iclampNom, -iclampNom, (HCOVI_RANGES)irange, HCOVI_RANGE_8V); // cjb SPR 128552 Vclamp from 2.0 to 3.0
				WaitmSec (m_time);
				hcovi->MeasureCurrent( slot, channel, &measured1, 1, 10e-6);
	    		passFlag &= tester->DLog(per_range==10 ? abs(HCOVIVFY_AUTONUM) : HCOVIVFY_AUTONUM, "IClamps, Force V Measure I", measured1, iclampLo, iclampHi, ((STI_UNITS)units), comment, slot, channel);

				hcovi->SetVoltage( slot, channel, -3.0, iclampNom, -iclampNom, (HCOVI_RANGES)irange, HCOVI_RANGE_8V);// cjb SPR 128552 Vclamp from -2.0 to -3.0
				WaitmSec (m_time);
				hcovi->MeasureCurrent( slot, channel, &measured1, 1, 10e-6);
	    		passFlag &= tester->DLog(HCOVIVFY_AUTONUM, "IClamps, Force V Measure I", measured1, -iclampHi, -iclampLo, ((STI_UNITS)units), comment, slot, channel);

				hcovi->GateOff( slot, channel);
			}

			WaitmSec (m_time);

			/* disconnect the channel from GND and the CAL bus. */
			hcovi->SetRelays( slot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
		}

		/* disconnect the channel from GND and the CAL bus. */
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN); //SSBA relay K4
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K10
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K8
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN); //SSBA relay K14


	hcovi->BoardInit( slot);
	sba->BoardInit(sbaSlot);
	g_passFlag &= passFlag;
	return passFlag;
}
