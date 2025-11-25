/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 *
 * 12 May 2011 Armen Kharachtryan
 * Restored resolution parameter to all DVM setups.
 * Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
 * Fixed "missing delay before DVM measurement" bug using 10mS as default
 */

#include "LbSupport.h"
#include "VerifyVi16.h"

#ifndef WIN32
#endif

#include "DcvMeter.h"

#define VSPEC       0.0005		// 0.05 percent
#define HA_VSPEC	0.0002		// 0.02 percent (high accuracy voltage version)
#define ISPEC       0.001		// 0.1 percent
#define SMALL_ISPEC 0.003		// 0.3 percent
#define BIG_ISPEC   0.0015      // 0.15 percent
#define VERIFY_RESOLUTION   2   // Number of times to check each pole.
#define AVERAGE_MEASURE_TIME    1.0/600.0    // a line cycle. (actually only 1/10th line cycle)


/* Global Variables */
static int g_meterInitialized;
bool g_passFlag;

static const char *g_OviLoadString[] =
{
"Voltage Range 44",
"Voltage Range 16",
"Voltage Range 8",
"Voltage Range 4",
"Voltage Range 2",
"Voltage Range 0",
"Current Range 1.0",
"Current Range 0.1",
"Current Range 0.05",
"Current Range 0.005",
"Current Range 0.0005",
"Current Range 0.00005",
"Current Range 0.000005"
};

//////////////////////////////////////////////////////////////////////
// Set_Meter_Config()
// This function computes the DVM settings based on the VI range,
// passes the information to the generic DVM (g_dcv_meter).
// It also waits 10mS for the DVM internal relays to change.
//
// Since the V_RANGE enum includes all ranges,
// a single function handles both Voltage and Current.
//
// Notes:
// * Assumes all measurements use the same Measure_Rate and resolution.

static void Set_Meter_Config(VI_RANGES range_enum)
{
	DcvMeter::Measure_Type   measType;
	DcvMeter::Measure_Range  measRange;
	DcvMeter::Measure_Rate   measRate  = DcvMeter::DCVM_FAST_RATE;
	double                   resolution;

	switch (range_enum) 
	{
	case VI_RANGE_8V:
	case VI_RANGE_4V:
	case VI_RANGE_2V:
		measType  = DcvMeter::DCVM_VOLTS_DC;
		measRange = DcvMeter::DCVM_10_V;
		resolution = 0.0001;
		break;

	case VI_RANGE_16V:
	case VI_RANGE_44V:
		measType  = DcvMeter::DCVM_VOLTS_DC;
		measRange = DcvMeter::DCVM_100_V;
		resolution = 0.001;
		break;

	case VI_RANGE_500UA:
	case VI_RANGE_50UA:
	case VI_RANGE_5UA:
		/* 10mA Rng High Res 6.5 */
		measType  = DcvMeter::DCVM_CURRENT_DC;
		measRange = DcvMeter::DCVM_10_MILLI_I;
		resolution = 1e-7; //1e-8
		break;

	case VI_RANGE_5MA:
		/* 10mA Rng Mid Res 5.5 */
		measType  = DcvMeter::DCVM_CURRENT_DC;
		measRange = DcvMeter::DCVM_10_MILLI_I;
		resolution = 1e-6; //1e-7
		measRate  = DcvMeter::DCVM_SLOW_RATE;
		break;

	case VI_RANGE_50MA:
	case VI_RANGE_100MA:
		/* 100mA Rng Mid Res 5.5 */
		measType  = DcvMeter::DCVM_CURRENT_DC;
		measRange = DcvMeter::DCVM_100_MILLI_I;
		resolution = 1e-6;
		break;

	case VI_RANGE_1A:
		/* 1A Rng Mid Res 5.5 */
		measType  = DcvMeter::DCVM_CURRENT_DC;
		measRange = DcvMeter::DCVM_1_I;
		resolution = 1e-5;
		break;

	// This diagnostic does not use these ranges;
	// they prevent compiler warnings "enum value not covered by switch"
	case VI_RANGE_0V:
	case VI_RANGE_AUTO:
		return;
	}
	g_dcv_meter->set_meter_config(measType, measRange, measRate, resolution);
	tester->WaitmSec(10);

}; // end Set_Meter_Config()

static void ConnectVCalRelayToMeter (UINT slot, UINT pin)
{
    sba->ConnectDVMVoltage(slot);
    ovi->SetRelays(slot, pin, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	WaitmSec(1);
}

static void ConnectICalRelayToMeter (UINT slot, UINT pin)
{
    sba->ConnectDVMCurrent(slot);
    ovi->SetRelays(slot, pin, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	WaitmSec(1);
}

static void OpenCalRelay (UINT slot, UINT pin)
{
    ovi->SetRelays(slot, pin, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
    sba->DisconnectDVM();
	WaitmSec(1);
}

static double GetSpecMultiplier()
{
    double multiplier = 1.0;
    double enteredMultiplier = tester->GetGParmFloat("SpecMultiplier");
    if (enteredMultiplier != INVALID_FLOAT)
        multiplier = enteredMultiplier;
    return multiplier;
}

static int GetChannelParameter(UINT slot)
{
//------------------------------------------------------------------------------------------------
// First look at Test Function's channel parameter.  
// If it is not set, then look at global channel parameter.
//------------------------------------------------------------------------------------------------
    int channel = 0;
    channel = tester->GetParmInt("Channel");
    if (channel == 0)
        channel = tester->GetGParmInt("Channel");
    if (channel != 0)
    {
        if (ovi->IsOvi(slot))
            if (channel > OVI_PINS)
            {
                tester->DLogTestMessage(1, "Invalid channel number (%d)", channel);
                channel = 0;
            }
        if (ovi->IsVi16(slot))
            if (channel > VI16_PINS)
            {
                tester->DLogTestMessage(1, "Invalid channel number (%d)", channel);
                channel = 0;
            }
        if (channel < 0)
            channel = 0;
    }
    return channel;
}

static int GetVRangeParameter(UINT slot)
{
    int range = -1;
    const char* rangeString = tester->GetParmString("Range");
    range = ovi->GetRangeFromString(rangeString);
    if (range >= 0)
    {
        if (! ovi->IsVRangeValid(slot, (VI_RANGES) range))
        {
            tester->DLogTestMessage(1, "Range '%s' does not translate to a VI voltage range.", rangeString);
            range = -1;
        }
    }
    return range;
}

static int GetHIRangeParameter(UINT slot)
{
    int range = -1;
    const char* rangeString = tester->GetParmString("Range");
    range = ovi->GetRangeFromString(rangeString);
    if (range >= 0)
    {
        if (! ovi->IsIRangeValid(slot, (VI_RANGES) range))
        {
            tester->DLogTestMessage(1, "Range '%s' does not translate to a VI voltage range.", rangeString);
            range = -1;
        }
        else if (range >= VI_RANGE_50UA) 
        {
            tester->DLogTestMessage(1, "Range '%s' is to small for this test.", rangeString);
            range = -1;
        }
    }
    return range;
}

static int GetSIRangeParameter(UINT slot)
{
    int range = -1;
    const char* rangeString = tester->GetParmString("Range");
    range = ovi->GetRangeFromString(rangeString);
    if (range >= 0)
    {
        if (! ovi->IsIRangeValid(slot, (VI_RANGES) range))
        {
            tester->DLogTestMessage(1, "Range '%s' does not translate to a VI voltage range.", rangeString);
            range = -1;
        }
        else if (range < VI_RANGE_50UA) 
        {
            tester->DLogTestMessage(1, "Range '%s' is to large for this test.", rangeString);
            range = -1;
        }
    }
    return range;
}

CCV_STATE VerifyForceVoltage (UINT slot)
{
	BOOL passFlag = TRUE;
    char message[512];
    // Use parameter to determine looping.
    int startChannel = 1;
    int lastChannel  = ovi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = VI_RANGE_16V;
    int lastRange  = VI_RANGE_2V;
    int rangeParm  = GetVRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;
    const char* ForceV = "VI16 Verify Force Voltage";
    int newTestId;

    double	specMultiplier = GetSpecMultiplier(),
		VSpec = VSPEC;
    int Resolution = VERIFY_RESOLUTION;
    VI_CAL_MODE mode;

    ovi->GetVCalMode( slot, mode );

    if ( mode == VI_V_HI_ACCURACY ) {
	VSpec = HA_VSPEC;
	Resolution *= 2;
    }

    tester->DLogTestTitle(ForceV);

    for (int j = startRange ; j <= lastRange ; j++)
    {
        if (ovi->IsRangeValid(slot, (VI_RANGES) j))
	{
            for (int i = startChannel ; i <= lastChannel ; i++)
            { 
                double	maxRange = ovi->RangeMaximum( (VI_RANGES)j ),
			rangeSpec = maxRange * VSpec;

		ConnectVCalRelayToMeter( slot, i );
        		
		for (int k = -Resolution ; k <= Resolution ; k++)
        	{
		        double	voltage = (maxRange * k) / Resolution,
				valueSpec = fabs(voltage) * VSpec,
				fullSpec = specMultiplier * (rangeSpec + valueSpec);

            		ovi->SetVoltage  (slot, i, voltage, 0.001, -0.001, VI_RANGE_5MA, (VI_RANGES) j, VI_HIBAND);
			double HPV = g_dcv_meter->MeasureAverageVoltageDCSafe( 3, fabs(voltage)+fullSpec );
			sprintf(message,"%s volts %g", g_OviLoadString[j], voltage);
                        newTestId = ((k + 2) + (j * 5) + (2 * Resolution * (lastRange + 1)) + 1) * VI16VRF_AUTONUM;
		        passFlag &= tester->DLog ((k == -Resolution) ? (abs(newTestId)) : VI16VRF_AUTONUM," Force Voltage", HPV, 
			            voltage - fullSpec, voltage + fullSpec, U_V, message, slot, i);
                }

                OpenCalRelay (slot, i);
            }
	}
    }

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

static double MeasureSmallCurrent(UINT slot, int pin, double current, VI_RANGES range)
{   // Measure current on 50uA and 5uA ranges.  Meter does not have the resolution.
//    ovi->SetCurrentRange(slot, pin, range);
    double averageSum = 0.0;
    USHORT ab_data;
    WaitmSec(1); // Bob
    ovi->SetRelays(slot, pin, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
    int channels = ovi->ChannelCount(slot);
    for (int i = 1 ; i <= channels ; i++)
    {
        if (i != pin)
        {
	    WaitmSec(1); // Bob
            ovi->SetRelays(slot, i, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	    // ovi->ReadRegister ( slot, ANALOG_BUS_RELAYS, &ab_data);
	    ovi->ReadRegister ( slot, 0x004C, &ab_data);
	    ovi->WriteRegister ( slot, 0x004C, 0x004F);
	    WaitmSec(1); // Bob
	    ovi->SetCurrent(slot, pin, current, 1.0, -1.0, range, VI_RANGE_16V, VI_HIBAND);
            WaitmSec(6); // was 25 Bob
            averageSum -= ovi->MeasureAverageCurrent(slot, i, 32, AVERAGE_MEASURE_TIME / 32);
	    ovi->SetCurrent(slot, pin, 0.0, 1.0, -1.0, range, VI_RANGE_16V, VI_HIBAND);
            ovi->SetRelays(slot, i, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	    ovi->WriteRegister ( slot, 0x004C, ab_data); 
	    WaitmSec(1); // Bob
        }
    }

    ovi->SetRelays(slot, pin, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
    return averageSum / (channels - 1);
}


static double MeasureSmallI_One_Chan(UINT slot, int pin, double current, VI_RANGES range)
{   // Measure current on 50uA and 5uA ranges.  Meter does not have the resolution.
//    ovi->SetCurrentRange(slot, pin, range);
//  all measures on the same pin

    double averageSum = 0.0;
    USHORT ab_data;
    WaitmSec(1);
    ovi->SetRelays(slot, pin, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
    int channels = ovi->ChannelCount(slot);
    for (int i = 1 ; i <= channels ; i++)
    {
        if (i != pin)
        {
            ovi->SetRelays(slot, i, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	    // ovi->ReadRegister ( slot, ANALOG_BUS_RELAYS, &ab_data);
	    ovi->ReadRegister ( slot, 0x004C, &ab_data);
	    ovi->WriteRegister ( slot, 0x004C, 0x004F);
	    WaitmSec(1);
	    ovi->SetCurrent(slot, i, current, 0.5, -0.5, range, VI_RANGE_16V, VI_HIBAND);
            WaitmSec(6);
            averageSum -= ovi->MeasureAverageCurrent(slot, pin, 32, AVERAGE_MEASURE_TIME / 32);
	    // SPR 109989 Force a small current to keep Voltage clamps from flailing per Bob Smith by Chuck Brooks 6/15/07
	    // ovi->SetCurrent(slot, i, 0.0, 0.5, -0.5, range, VI_RANGE_16V, VI_HIBAND);
	    ovi->SetCurrent(slot, i, 5.0e-7, 0.5, -0.5, range, VI_RANGE_16V, VI_HIBAND);
            ovi->SetRelays(slot, i, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	    ovi->WriteRegister ( slot, 0x004C, ab_data); 
	    WaitmSec(1);
        }
    }

    ovi->SetRelays(slot, pin, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
    return averageSum / (channels - 1);
}

// Determine if a == b within a certain degreee of precision.  Allows for
// rounding error when checking for equality.
static bool fpequal(double a, double b, double precision)
{
	if (fabs(a-b) < precision) {
		return true;
	}
	else {
		return false;
	}
}

CCV_STATE VerifyForceCurrent (UINT slot)
{
    BOOL passFlag = TRUE;
    double HPmeasured1;
    char comment[512];
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
    STI_UNITS units;
    int newTestId;

    // Use parameter to determine looping.
    int startChannel = 1;
    int lastChannel  = ovi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = VI_RANGE_1A;
    int lastRange  = VI_RANGE_500UA;
    int rangeParm  = GetHIRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;
    const char* ForceI = "VI16 Force Current Verification";

    double specMultiplier = GetSpecMultiplier();

    tester->DLogTestTitle(ForceI);
    for (int j = startRange ; j <= lastRange ; j++)
    { 
	units = U_A;
        maxRange = ovi->RangeMaximum((VI_RANGES) j);
        rangeSpec = maxRange * ISPEC;
    	if (j == OVI_RANGE_1A)
    	    maxRange /= 2;
	if (j > OVI_RANGE_1A)
	    units = U_mA;
	if (j == VI_RANGE_500UA)
            units = U_uA;

        if (ovi->IsRangeValid(slot, (VI_RANGES) j))
	{
            Set_Meter_Config((VI_RANGES) j);
            for (int i = startChannel ; i <= lastChannel ; i++)
            {
    	    	ConnectICalRelayToMeter (slot, i); 
        	for (int k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
    	    	{
    		    current = (maxRange * k) / VERIFY_RESOLUTION;
                    posCurrent = current;
                    if (posCurrent < 0.0)
                        posCurrent = - posCurrent;
                    valueSpec = posCurrent * ISPEC;
            	    if (j == OVI_RANGE_1A || j == VI_RANGE_100MA)
                        valueSpec = posCurrent * BIG_ISPEC;
                    if (j == VI_RANGE_500UA)
                        valueSpec = posCurrent * SMALL_ISPEC;

                    ovi->SetCurrent(slot, i, current, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
                    // SPR164663:  additional delay on low current ranges.
                    ovi->WaitmSec(10);
                    if (j == VI_RANGE_5MA) {
                        ovi->WaitmSec(10);
                    }
                    else if (j == VI_RANGE_500UA) {
                        ovi->WaitmSec(20);
                    }
                    g_dcv_meter->make_meter_measurement(HPmeasured1);
                    sprintf(comment,"%s current %g", g_OviLoadString[j], current);

                    fullSpec = rangeSpec + valueSpec;
                    fullSpec *= specMultiplier;
                    newTestId = ((k + 2) + ((j - startRange) * (lastRange + 1)) + (2 * VERIFY_RESOLUTION * (lastRange + 1)) + 1) * VI16VRF_AUTONUM;
    		    passFlag &= tester->DLog ((k == -VERIFY_RESOLUTION) ? (abs(newTestId)) : VI16VRF_AUTONUM," Force Current", HPmeasured1, 
    				current - fullSpec, current + fullSpec, units, comment, slot, i);
                }
    		ovi->SetCurrent(slot, i, 0.0, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
    	        OpenCalRelay (slot, i);
            }
	}
    }

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE VerifySmallForceCurrent (UINT slot)
{
    BOOL passFlag = TRUE;
    double measured;
    char comment[512];
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
    // Use parameter to determine looping.
    int startChannel = 1;
    int lastChannel  = ovi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = VI_RANGE_50UA;
    int lastRange  = VI_RANGE_5UA;
    int rangeParm  = GetSIRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;
    const char* ForceSmallI = "VI16 Small Force Current Verification";
    int newTestId;

    int channels = ovi->ChannelCount(slot);
    double specMultiplier = GetSpecMultiplier();
    tester->DLogTestTitle(ForceSmallI);

    int i;
    int j,k;
    for (j = startRange ; j <= lastRange ; j++)
    { 
        maxRange = ovi->RangeMaximum((VI_RANGES) j);
        rangeSpec = maxRange * ISPEC;
        for (i = 1 ; i <= channels ; i++)
            ovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (VI_RANGES)j, VI_RANGE_AUTO, VI_HIBAND);

        if (ovi->IsRangeValid(slot, (VI_RANGES) j))
		{
            for (int i = startChannel ; i <= lastChannel ; i++)
            {
    	    	for (k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
	    	{
		    current = (maxRange * k) / VERIFY_RESOLUTION;
		    current *= 0.98;   //  Bob Smith experiment
                    posCurrent = current;
                    if (posCurrent < 0.0)
                        posCurrent = - posCurrent;
                    valueSpec = posCurrent * SMALL_ISPEC;

                    ovi->SetCurrent(slot, i, 0.0, 1.0, -1.0, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
                    measured = MeasureSmallCurrent (slot, i, current, (VI_RANGES) j);
	            sprintf(comment,"%s current %g", g_OviLoadString[j], current);

                    fullSpec = rangeSpec + valueSpec;
                    fullSpec *= specMultiplier;
                    newTestId = ((k + 2) + ((j - startRange) * (lastRange + 1)) + (2 * VERIFY_RESOLUTION * (lastRange + 1)) + 1) * VI16VRF_AUTONUM;
    		    passFlag &= tester->DLog ((k == -VERIFY_RESOLUTION) ? (abs(newTestId)) : VI16VRF_AUTONUM," Force Current", measured, 
				current - fullSpec, current + fullSpec, U_uA, comment, slot, i);
                }
               	ovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (VI_RANGES)j, VI_RANGE_AUTO, VI_HIBAND);
	        OpenCalRelay (slot, i);
            }
        }
    }

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE VerifyMeasureVoltage (UINT slot)
{
    BOOL passFlag = TRUE;
    char comment[512];
    // Use parameter to determine looping.
    int startChannel = 1;
    int lastChannel  = ovi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = VI_RANGE_16V;
    int lastRange  = VI_RANGE_2V;
    int rangeParm  = GetVRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;
    const char* MeasureV = "VI16 Verify Measure Voltage";
    int newTestId;

    double	specMultiplier = GetSpecMultiplier(),
		VSpec = VSPEC;
    int Resolution = VERIFY_RESOLUTION;
    VI_CAL_MODE mode;

    ovi->GetVCalMode( slot, mode );

    if ( mode == VI_V_HI_ACCURACY ) {
	VSpec = HA_VSPEC;
	Resolution *= 2;
    }

    tester->DLogTestTitle(MeasureV);

    for (int j = startRange ; j <= lastRange ; j++)
    {
        if (ovi->IsMVRangeValid(slot, (VI_RANGES) j))
	{
            for (int i = startChannel ; i <= lastChannel ; i++)
            { 
                double	maxRange = ovi->MVRangeMaximum( (VI_RANGES)j ),
			rangeSpec = maxRange * VSpec;

                ovi->SetCurrentRange(slot, i, OVI_RANGE_5MA, (VI_RANGES) j);
		        
		ConnectVCalRelayToMeter (slot, i);

        	for (int k = -Resolution ; k <= Resolution ; k++)
		{
		    double	voltage = (maxRange * k) / Resolution,
				valueSpec = fabs(voltage) * VSpec,
				fullSpec = specMultiplier * (rangeSpec + valueSpec),
				OVIV = 0.0;

                    if (j == VI_RANGE_2V)
                        valueSpec *= 0.2;

            	    ovi->SetVoltage  (slot, i, voltage, 0.001, -0.001, OVI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
		    double HPV = g_dcv_meter->MeasureAverageVoltageDCSafe( 3, fabs(voltage)+fullSpec );
        	    // ovi->MeasureVoltage (slot, i, &OVIV, 1, 1);
		    OVIV = ovi->MeasureAverageVoltage( slot, i, 10, 7e-6);
		    sprintf(comment,"%s volts %g", g_OviLoadString[j], voltage);
                    newTestId = ((k + 2) + ((j - startRange) * (lastRange + 1)) + (2 * Resolution * (lastRange + 2)) + 1) * VI16VRF_AUTONUM;
		    passFlag &= tester->DLog ((k == -Resolution) ? (abs(newTestId)) : VI16VRF_AUTONUM," Measure Voltage Difference", OVIV - HPV, 
				-fullSpec, fullSpec, U_V, comment, slot, i);
        	}

        	ovi->SetVoltage  (slot, i, 0.0, 0.001, -0.001, OVI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
                OpenCalRelay (slot, i);
            }
	}
    }

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE VerifyMeasureCurrent (UINT slot)
{
    BOOL passFlag = TRUE;
    char comment[512];
    double HPmeasured;
    double measured, idiff;
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
    int averageSet;
    int newTestId;

    // Use parameter to determine looping.
    int startChannel = 1;
    int lastChannel  = ovi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = VI_RANGE_1A;
    int lastRange  = VI_RANGE_500UA;
    int rangeParm  = GetHIRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;
    const char* MeasureI = "VI16 Verify Measure Current";

    double specMultiplier = GetSpecMultiplier();
    tester->DLogTestTitle(MeasureI);

    for (int j = startRange ; j <= lastRange ; j++)
    {
        maxRange = ovi->RangeMaximum((VI_RANGES) j);
        rangeSpec = maxRange * ISPEC;
	averageSet = 60;
	if (j == VI_RANGE_1A)
		averageSet = 2;
        if (ovi->IsRangeValid(slot, (VI_RANGES) j))
	{
            Set_Meter_Config((VI_RANGES) j);
            for (int i = startChannel ; i <= lastChannel ; i++)
            {
    	       	ConnectICalRelayToMeter (slot, i); 
        	for (int k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
    	    	{
    		    current = (maxRange * k) / VERIFY_RESOLUTION;
                    posCurrent = current;
                    if (posCurrent < 0.0)
                        posCurrent = - posCurrent;
                    valueSpec = posCurrent * ISPEC;
            	    if (j == OVI_RANGE_1A || j == VI_RANGE_100MA)
                        valueSpec = posCurrent * BIG_ISPEC;
                    if (j == VI_RANGE_500UA)
                        valueSpec = posCurrent * SMALL_ISPEC;

                    ovi->SetCurrent(slot, i, 0.0, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
                    ovi->WaitmSec(10);
                    // SPR 164663:  For measuring zero current on the 50mA and
                    // 500uA ranges, open the calbus relay and measure with
                    // the ADC only.  Open relay means zero current.
                    if ( ((j == VI_RANGE_5MA) || (j == VI_RANGE_500UA)) && fpequal(current, 0.0, 1.0e-12) ) {
                        OpenCalRelay (slot, i);
                    }
                    else {
                        ConnectICalRelayToMeter (slot, i); 
                    }
                    ovi->WaitmSec(10);
                    ovi->SetCurrent(slot, i, current, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
                    //ovi->WaitmSec(10);
                    // SPR164663:  additional delay on low current ranges.
                    if ( (j == VI_RANGE_5MA) ) {
                        ovi->WaitmSec(10);
                    }
                    else if ( (j == VI_RANGE_500UA) ) {
                        ovi->WaitmSec(20);
                    }
                    if (((j == VI_RANGE_5MA) || (j == VI_RANGE_500UA)) && fpequal(current, 0.0, 1.0e-12) ) {
                        HPmeasured = 0.0;
                        averageSet = 300;
                        // Calibration forces 0V (as opposed to zero current),
                        // so verify must do the same, to get the most
                        // accurate measurement.
                        ovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
                        ovi->WaitmSec(5);
                    }
                    else {
                    g_dcv_meter->make_meter_measurement(HPmeasured);
                        averageSet = 60;
                    }
                    measured = ovi->MeasureAverageCurrent(slot, i, averageSet, AVERAGE_MEASURE_TIME / 32);
                    idiff = measured - HPmeasured;
                    sprintf(comment,"%s current %g", g_OviLoadString[j], current);
                    fullSpec = rangeSpec + valueSpec;
                    fullSpec *= specMultiplier;
                    newTestId = ((k + 2) + ((j - startRange) * (lastRange + 1)) + (2 * VERIFY_RESOLUTION * (lastRange + 1)) + 1) * VI16VRF_AUTONUM;
		    passFlag &= tester->DLog ((k == -VERIFY_RESOLUTION) ? (abs(newTestId)) : VI16VRF_AUTONUM," Measure Current Difference",
                                              idiff, - fullSpec, fullSpec, (j == VI_RANGE_500UA) ? U_uA : U_mA, comment, slot, i);
                }
    		ovi->SetCurrent(slot, i, 0.0, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
    		OpenCalRelay (slot, i);
            }
		}
    }

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE VerifySmallMeasureCurrent (UINT slot)
{
    BOOL passFlag = TRUE;
    char comment[512];
    double measured, idiff;
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
    // Use parameter to determine looping.
    int startChannel = 1;
    int lastChannel  = ovi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = VI_RANGE_50UA;
    int lastRange  = VI_RANGE_5UA;
    int rangeParm  = GetSIRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;
    const char* MeasureSmallI = "VI16 Small Measure Current Verification";
    int newTestId;

    unsigned int channels = ovi->ChannelCount(slot);
    double specMultiplier = GetSpecMultiplier();
    tester->DLogTestTitle(MeasureSmallI);

    for (int j = startRange ; j <= lastRange ; j++)
    {
        maxRange = ovi->RangeMaximum((VI_RANGES) j);
        rangeSpec = maxRange * ISPEC;
   	 
        if (ovi->IsRangeValid(slot, (VI_RANGES) j))
            for (int i = startChannel ; i <= lastChannel ; i++)
            {
        	for (int k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
	        {
		    current = (maxRange * k) / VERIFY_RESOLUTION;
		    current *= 0.98;  //  Bob Smith experiment
       		    posCurrent = current;
                    if (posCurrent < 0.0)
                        posCurrent = - posCurrent;
                    valueSpec = posCurrent * SMALL_ISPEC;
                    for (unsigned int ii = 1 ; ii <= channels ; ii++)
                    {
                    	if (ii != ((unsigned int) i))
                    	{
				// SPR 109989 Force a small current to keep Voltage clamps from flailing per Bob Smith by Chuck Brooks 6/15/07
				// ovi->SetCurrent(slot, ii, 0.0, 0.5, -0.5, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
				ovi->SetCurrent(slot, ii, 5.0e-7, 0.5, -0.5, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
                    	}
                    }
                    
                    ovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (VI_RANGES)j, VI_RANGE_AUTO, VI_HIBAND);
	    	    measured = MeasureSmallI_One_Chan (slot, i, current, (VI_RANGES) j);
                    idiff = current - measured;
	            sprintf(comment,"%s current %g", g_OviLoadString[j], current);
                    fullSpec = rangeSpec + valueSpec;
                    fullSpec *= specMultiplier;
                    newTestId = ((k + 2) + ((j - startRange) * (lastRange + 1)) + (2 * VERIFY_RESOLUTION * (lastRange + 1)) + 1) * VI16VRF_AUTONUM;
    		    passFlag &= tester->DLog ((k == -VERIFY_RESOLUTION) ? (abs(newTestId)) : VI16VRF_AUTONUM," Measure Current Difference", idiff, 
	    			- fullSpec, fullSpec, U_uA, comment, slot, i);
                }
               	ovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (VI_RANGES)j, VI_RANGE_AUTO, VI_HIBAND);
    		OpenCalRelay (slot, i);
            }
    }

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

static int GetDiffChannelParameter(UINT slot, BOOL second)
{
    int channel = 0;
    if (second)
        channel = tester->GetParmInt("Channel2");
    else
        channel = tester->GetParmInt("Channel1");
    if (channel != 0)
    {
        if (ovi->IsOvi(slot))
            if (channel > OVI_PINS)
            {
                tester->DLogTestMessage(1, "Invalid channel number (%d)", channel);
                channel = 0;
            }
        if (ovi->IsVi16(slot))
            if (channel > VI16_PINS)
            {
                tester->DLogTestMessage(1, "Invalid channel number (%d)", channel);
                channel = 0;
            }
        if (channel < 0)
            channel = 0;
    }
    return channel;
}

CCV_STATE VerifyDifferentialMeasure (UINT slot)
{
    BOOL passFlag = TRUE;
    double result, v1, v2;
    char comment[512];
    // Use parameter to determine looping.
    int startChannel1 = 1;
    int lastChannel1  = ovi->ChannelCount(slot);
    int channelParm  = GetDiffChannelParameter(slot, FALSE);
    if (channelParm)
        startChannel1 = lastChannel1 = channelParm;
    int startChannel2 = 1;
    int lastChannel2  = ovi->ChannelCount(slot);
    channelParm  = GetDiffChannelParameter(slot, TRUE);
    if (channelParm)
        startChannel2 = lastChannel2 = channelParm;
    int startRange = VI_RANGE_16V;
    int lastRange  = VI_RANGE_2V;
    int rangeParm  = GetVRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;
    const char* DiffMeasureTest = "VI16 Differential Measure Verification";
    int newTestId;

    tester->DLogTestTitle(DiffMeasureTest);

    for (int k = startRange ; k <= lastRange ; k++)
    {
        if (ovi->IsRangeValid(slot, (VI_RANGES) k))
	{
            for (int i = startChannel1 ; i <= lastChannel1 ; i++)
	    {
                for (int j = startChannel2 ; j <= lastChannel2 ; j++)
		{
                    if (i != j)
                    {
                        sprintf (comment, "Channels %d and %d.", i, j);
                        v1 = ovi->RangeMaximum((VI_RANGES) k);
                        v2 = v1 - 2.0;
                    	ovi->SetVoltage  (slot, i, v1, 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
                    	ovi->SetVoltage  (slot, j, v2, 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
            	        WaitmSec (3);
                    	// result = ovi->MeasureDifferential (slot, i, j);
			result = ovi->MeasureAverageDifferential( slot, i, j, 5);
                        newTestId = ((k * 32) + (2 * i) + (lastChannel1 * lastChannel2) + 1) * VI16VRF_AUTONUM;
                    	passFlag &=tester->DLog(abs(newTestId)," Measure Differential", result, 1.978, 2.022, U_V, comment, slot, j);

                        v1 = - ovi->RangeMaximum((VI_RANGES) k);
                        v2 = v1 + 2.0;
                	ovi->SetVoltage  (slot, i, v1, 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
                    	ovi->SetVoltage  (slot, j, v2, 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
                    	WaitmSec (3);
                    	// result = ovi->MeasureDifferential (slot, i, j);
			result = ovi->MeasureAverageDifferential( slot, i, j, 5);
                    	passFlag &=tester->DLog(VI16VRF_AUTONUM," Measure Differential", result, -2.022, -1.978, U_V, comment, slot, j);
                    }
		}
	    }
	}
    }

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE VerifyVoltageClamps     (UINT slot)
{
    double HPmeasured1;
    int m_time;
    char dlogName[512];

    int startChannel = 1;
    int lastChannel  = ovi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    m_time = 5;
    BOOL passFlag = TRUE;
    const char* VClamps = "VI16 Voltage Clamps Verification";

    tester->DLogTestTitle(VClamps);

    Set_Meter_Config(VI_RANGE_16V);
    for (int i = startChannel ; i <= lastChannel ; i++)
    {
	ConnectVCalRelayToMeter (slot, i);

	m_time = 5;
        sprintf(dlogName," Test Force I Measure Clamp +V 4 Percent");
        ovi->SetCurrent (slot, i, 0.0001, 0.64, -0.64, OVI_RANGE_5MA);
    	WaitmSec (m_time);
	g_dcv_meter->make_meter_measurement(HPmeasured1);
	passFlag &= tester->DLog(abs(VI16VRF_AUTONUM), dlogName, HPmeasured1, 0.34, 0.94, U_V, "", slot, i);

	sprintf(dlogName," Test Force I Measure Clamp -V 4 Percent");
        ovi->SetCurrent (slot, i, -0.0001, .64, -.64, OVI_RANGE_5MA);
	WaitmSec (m_time);
	g_dcv_meter->make_meter_measurement(HPmeasured1);
    	passFlag &= tester->DLog(VI16VRF_AUTONUM, dlogName, HPmeasured1, -0.94, -0.34, U_V, "", slot, i);

	m_time = 5;
        sprintf(dlogName," Test Force I Measure Clamp +V 50 Percent");
        	ovi->SetCurrent (slot, i, 0.0001, 8.0, -8.0, OVI_RANGE_5MA);
    	WaitmSec (m_time);
	g_dcv_meter->make_meter_measurement(HPmeasured1);
	passFlag &= tester->DLog(VI16VRF_AUTONUM, dlogName, HPmeasured1, 7.86, 8.6, U_V, "", slot, i);

	sprintf(dlogName," Test Force I Measure Clamp -V 50 Percent");
        ovi->SetCurrent (slot, i, -0.0001, 8.0, -8.0, OVI_RANGE_5MA);
	WaitmSec (m_time);
	g_dcv_meter->make_meter_measurement(HPmeasured1);
    	passFlag &= tester->DLog(VI16VRF_AUTONUM, dlogName, HPmeasured1, -8.6, -7.86, U_V, "", slot, i);

	m_time = 8;
        sprintf(dlogName, " Test Force I Measure Clamp +V 100 Percent");
        ovi->SetCurrent (slot, i, 0.0001, 16.0, -16.0, OVI_RANGE_5MA);
	WaitmSec (m_time);
	g_dcv_meter->make_meter_measurement(HPmeasured1);
	passFlag &= tester->DLog(VI16VRF_AUTONUM, dlogName, HPmeasured1, 16.02, 16.9, U_V, "", slot, i);

	sprintf(dlogName, " Test Force I Measure Clamp -V 100 Percent");
        ovi->SetCurrent (slot, i, -0.0001, 16.0, -16.0, OVI_RANGE_5MA);
    	WaitmSec (m_time);
	g_dcv_meter->make_meter_measurement(HPmeasured1);
	passFlag &= tester->DLog(VI16VRF_AUTONUM, dlogName, HPmeasured1, -16.9, -16.02, U_V, "", slot, i);

	OpenCalRelay (slot, i);
    }

    g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE VerifyCurrentClamps     (UINT slot)
{
    double HPmeasured1;
    int m_time;
    char dlogName[512];

    int startChannel = 1;
    int lastChannel  = ovi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    m_time = 5;
    BOOL passFlag = TRUE;
    const char* IClamps = "VI16 Current Clamps Verification";

    tester->DLogTestTitle(IClamps);

    Set_Meter_Config(VI_RANGE_5MA);
    for (int i = startChannel ; i <= lastChannel ; i++)
    {
	ConnectICalRelayToMeter (slot, i);

	m_time = 5;
        sprintf(dlogName," Test Force V Measure Clamp +I 4 Percent");
        ovi->SetVoltage (slot, i, 0.7, 0.0002, -0.0002, OVI_RANGE_5MA);
    	WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
	passFlag &= tester->DLog(abs(VI16VRF_AUTONUM), dlogName, HPmeasured1, 0.00015, 0.00025, U_mA, "", slot, i);

	sprintf(dlogName," Test Force V Measure Clamp -I 4 Percent");
        ovi->SetVoltage (slot, i, -0.7, 0.0002, -0.0002, OVI_RANGE_5MA);
	WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
    	passFlag &= tester->DLog(VI16VRF_AUTONUM, dlogName, HPmeasured1, -0.00025, -0.00015, U_mA, "", slot, i);

	m_time = 5;
        sprintf(dlogName," Test Force V Measure Clamp +I 50 Percent");
        ovi->SetVoltage (slot, i, 0.7, 0.0025, -0.0025, OVI_RANGE_5MA);
    	WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
	passFlag &= tester->DLog(VI16VRF_AUTONUM, dlogName, HPmeasured1, 0.00246, 0.00264, U_mA, "", slot, i);

	sprintf(dlogName," Test Force V Measure Clamp -I 50 Percent");
        ovi->SetVoltage (slot, i, -0.7, 0.0025, -0.0025, OVI_RANGE_5MA);
	WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
    	passFlag &= tester->DLog(VI16VRF_AUTONUM, dlogName, HPmeasured1, -0.00264, -0.00246, U_mA, "", slot, i);

	m_time = 8;
        sprintf(dlogName, " Test Force V Measure Clamp +I 100 Percent");
        ovi->SetVoltage (slot, i, 0.7, 0.005, -0.005, OVI_RANGE_5MA);
	WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
	passFlag &= tester->DLog(VI16VRF_AUTONUM, dlogName, HPmeasured1, 0.00501, 0.00519, U_mA, "", slot, i);

	sprintf(dlogName, " Test Force V Measure Clamp -I 100 Percent");
        ovi->SetVoltage (slot, i, -0.7, 0.005, -0.005, OVI_RANGE_5MA);
    	WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
	passFlag &= tester->DLog(VI16VRF_AUTONUM, dlogName, HPmeasured1, -0.005355, -0.004845, U_mA, "", slot, i);

	OpenCalRelay (slot, i);
    }

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE VerifyCalTemperature(UINT slot)
{
    tester->DLogTestTitle("VI16 Verify Cal Temperature");
    StiViBoard* Board = (StiViBoard*) ovi->GetBoard(slot);

	bool passFlag = true;
    if (Board) {
   		double Cal_temperature = Board->GetLastCalTemperature();
   		double Vrf_temperature = sba->ReadTemperature(slot);
   		double delta           = Vrf_temperature - Cal_temperature;
        char msg[128];
		snprintf(msg, sizeof(msg), "Cal temperature = %g C, Temperature now = %g C",
			Cal_temperature, Vrf_temperature);
		passFlag &= tester->DLog(AUTONUM, "Temperature change since Calibration",
			delta, -5.0, 5.0, U_deg_C, msg, slot, 0);
	}
	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

static int InitializeMeter (void)
{
    if (g_dcv_meter->meter_reset() == true)
    {
        //  1: OK, initialized and rear terminals connected
        // -1; Error, rear terminals not connected
        g_meterInitialized = (g_dcv_meter->rear_terminals_connected()) ? 1 : -1;
    }
    else
    {
        g_meterInitialized = 0;
    }

    return g_meterInitialized;
}

bool InitializeCalVerify(UINT slot)
{
	if ( !g_loadboard_and_power_ok) {
		return false;
	}

    ovi->BoardInit(slot);
    ovi->GateOn(slot);
    g_passFlag = TRUE;

    while (InitializeMeter() != 1)
    {
        if (! tester->IsEmulating() && g_meterInitialized != 1)
        {
    	    const char* msgDVMNotFound = "Digital Volt Meter not found on GPIB.\nVerification cannot continue until the DVM is attached to GPIB.\nAttach DVM to continue.";
	    const char* msgDVMFrontTerminals = "DVM Front Terminals Connected.\nVerification cannot continue until rear terminals are connected.\nConnect rear terminals to continue.";
            int prompt = PBR_OK;
    	    if (g_meterInitialized == -1) 
	    	prompt = tester->PromptBox(msgDVMFrontTerminals,PB_OKCANCEL);
	    else
		prompt = tester->PromptBox(msgDVMNotFound,PB_OKCANCEL);

            if (prompt == PBR_CANCEL)
	    {
				tester->DLogFailMessage(slot, 0, AUTONUM, "DVM initialization", "Cal/Verify requires DVM");
                return false;
	    }
        }
    }

    tester->SetBin(1);
    tester->DisqualifyBin(1);
    StiFlashHeader	eeprom; 
    ovi->ReadEEPromHeader(slot,eeprom);
    if (ovi->IsVi16(slot))
        LbLogHeader(slot, "VI16", eeprom);
    else
        LbLogHeader(slot, "OVI", eeprom);
    ovi->ConnectLocalGroundSense(slot, VI_RELAY_CLOSE);
    return true;
}

void CleanupCalVerify(UINT slot)
{
    ovi->ConnectLocalGroundSense(slot, VI_RELAY_OPEN);
    ovi->GateOff(slot);
    ovi->BoardInit(slot);
}

