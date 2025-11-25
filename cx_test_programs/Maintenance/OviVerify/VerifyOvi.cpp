/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 *
 * 12 May 2011 Armen Kharachtryan
 * Restored resolution parameter to all DVM setups.
 * Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
 * Fixed "missing delay before DVM measurement" bug using 10mS as default
 */

#include "VerifyOvi.h"
#include "LbSupport.h"

#ifndef WIN32
#endif

#include "DcvPmu.h"
#include "DcvMeter.h"
#define VSPEC       0.0005		// 0.05 percent
#define HA_VSPEC	0.0002		// 0.02 percent (high accuracy voltage version)
#define ISPEC       0.001		// 0.1 percent
#define SMALL_ISPEC 0.003		// 0.3 percent
#define BIG_ISPEC   0.0015      // 0.15 percent
#define VERIFY_RESOLUTION   2   // Number of times to check each pole.
#define AVERAGE_MEASURE_TIME    1.0/600.0    // a line cycle. (actually only 1/10th line cycle)
#define NUMBER_CHANNELS_PER_SLOT	8	

/* Global Variables */
static int  g_meterInitialized;

static const char * g_OviLoadString[] =
{
"44V Range",
"16V Range",
"8V Range",
"4V Range",
"2V Range",
"0V Range",
"1A Range",
"100mA Range",
"50mA Range",
"5mA Range",
"500uA Range",
"50uA Range",
"5uA Range"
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
		resolution = 1e-7; //1e-8;
		break;

	case VI_RANGE_5MA:
		/* 10mA Rng Mid Res 5.5 */
		measType  = DcvMeter::DCVM_CURRENT_DC;
		measRange = DcvMeter::DCVM_10_MILLI_I;
		resolution = 1e-6; //1e-7;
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
	default:
		return;
	}
	g_dcv_meter->set_meter_config(measType, measRange, measRate, resolution);
	tester->WaitmSec(10);

}; // end Set_Meter_Config()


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
				tester->DLogTestMessage(1, "Invalid channel number %d'.", channel);
                channel = 0;
            }
        if (ovi->IsVi16(slot))
            if (channel > VI16_PINS)
            {
				tester->DLogTestMessage(1, "Invalid channel number %d'.", channel);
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
			tester->DLogTestMessage(1, "Range '%s' does not translate to a VI current range.", rangeString);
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
			tester->DLogTestMessage(1, "Range '%s' does not translate to a VI current range.", rangeString);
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

bool VerifyForceVoltage (UINT slot)
{
	bool passFlag = true;
    char message[512];

    // Use parameter to determine looping.
	int testID;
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

    double	specMultiplier = GetSpecMultiplier(),
			VSpec = VSPEC;
	int Resolution = VERIFY_RESOLUTION;
	VI_CAL_MODE mode;

	ovi->GetVCalMode( slot, mode );

	if ( mode == VI_V_HI_ACCURACY ) {
		VSpec = HA_VSPEC;
		Resolution *= 2;
	}

   	const char * VerifyFVTestName = "OVI Force Voltage Verification";
    tester->DLogTestTitle (VerifyFVTestName);


    sba->ConnectDVMVoltage(CageForSlot(slot));
	for (int j = startRange ; j <= lastRange ; j++)
    {
        if ( !ovi->IsRangeValid(slot, (VI_RANGES) j)) {
			continue; // to next j - range loop
		}
        	for (int i = startChannel ; i <= lastChannel ; i++)
            { 
                double	maxRange = ovi->RangeMaximum( (VI_RANGES)j ),
						rangeSpec = maxRange * VSpec;

				ovi->SetRelays(slot, i, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
				WaitmSec(1);
							
				testID = (abs(OVI_AUTONUM))*8*(j-startRange+1);
				for (int k = -Resolution ; k <= Resolution ; k++)
        		{
		        	double	voltage = (maxRange * k) / Resolution,
							valueSpec = fabs(voltage) * VSpec,
							fullSpec = specMultiplier * (rangeSpec + valueSpec);

            		ovi->SetVoltage  (slot, i, voltage, 0.001, -0.001, VI_RANGE_5MA, (VI_RANGES) j, VI_HIBAND);
            		double HPV = g_dcv_meter->MeasureAverageVoltageDCSafe( 3, fabs(voltage)+fullSpec );
					sprintf(message,"%s volts %g", g_OviLoadString[j], voltage);

		            passFlag &= tester->DLog (testID, "VForce", HPV, voltage - fullSpec, voltage + fullSpec, U_V, message, slot, i);
					testID = OVI_AUTONUM;

                }

				ovi->SetRelays(slot, i, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
				WaitmSec(1);
            }

	}
    sba->DisconnectDVM();

	g_passFlag &= passFlag;
	return passFlag;
}

// This function's designed along with high accuracy VI calibration
// to collect voltage measurements in a loop (TestScape looping tool)
// over some long period of time (several hours). The data collected
// should be processed (in Excel) to get VI board and calibration
// accuracy and stability over long period of run time.
// Requested by	Chihiro Miyashita (Sony corporation)
void VerifyForceVoltage2( UINT slot, unsigned int port )
{
	char buf[64];
	const char *path = tester->GetModeVarString( "VI_VRF_LOG_PATH" );

	if ( !path )
		path = "C:";

	sprintf( buf, "%s\\Port%d.txt", path, port );

	FILE *out = fopen( buf, "a" );

	if ( out )
	{
		double temp = ovi->ReadTemperature( slot );
		time_t tm;

		time( &tm );
        char tb[32];
		fprintf( out, "\t%s\t%lf\n", ctime_r(&tm, tb), temp );

		sba->ConnectDVMVoltage(CageForSlot(slot));
		ovi->SetRelays(slot, port, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
		WaitmSec(1);

		for ( double voltage = -10.0;  voltage <= 10.0;  voltage += 1.0 )
		{
			ovi->SetVoltage( slot, port, voltage, 0.001, -0.001, VI_RANGE_5MA, VI_RANGE_16V, VI_HIBAND );
			double HPV = g_dcv_meter->MeasureAverageVoltageDCSafe( 3, 10.0 );
			fprintf( out, "%lf\t%lf\n", voltage, HPV );
		}

		fprintf( out, "\n" );
		fclose( out );

		ovi->SetRelays(slot, port, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
		sba->DisconnectDVM();
		WaitmSec(1);
	}
}


static double MeasureSmallCurrent(UINT slot, int pin, double current, VI_RANGES range)
{   // Measure current on 50uA and 5uA ranges.  Meter does not have the resolution.
//    ovi->SetCurrentRange(slot, pin, range);
    double averageSum = 0.0;
	WaitmSec(1); // Bob
    ovi->SetRelays(slot, pin, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
    int channels = ovi->ChannelCount(slot);
  	for (int i = 1 ; i <= channels ; i++)
    {
        if (i != pin)
        {
			WaitmSec(1); // Bob
            ovi->SetRelays(slot, i, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
			WaitmSec(1); // Bob
			ovi->SetCurrent(slot, pin, current, 1.0, -1.0, range, VI_RANGE_16V, VI_HIBAND);
            WaitmSec(6); // was 25 Bob
            averageSum -= ovi->MeasureAverageCurrent(slot, i, 32, AVERAGE_MEASURE_TIME / 32);
			ovi->SetCurrent(slot, pin, 0.0, 1.0, -1.0, range, VI_RANGE_16V, VI_HIBAND);
            ovi->SetRelays(slot, i, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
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
	WaitmSec(1);
    ovi->SetRelays(slot, pin, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
    int channels = ovi->ChannelCount(slot);
  	for (int i = 1 ; i <= channels ; i++)
    {
        if (i != pin)
        {
            ovi->SetRelays(slot, i, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
			WaitmSec(1);
			ovi->SetCurrent(slot, i, current, 0.5, -0.5, range, VI_RANGE_16V, VI_HIBAND);
            WaitmSec(6);
            averageSum -= ovi->MeasureAverageCurrent(slot, pin, 32, AVERAGE_MEASURE_TIME / 32);
			// SPR 109989 Force a small current to keep Voltage clamps from flailing per Bob Smith by Chuck Brooks 6/15/07
			ovi->SetCurrent(slot, i, 0.0, 0.5, -0.5, range, VI_RANGE_16V, VI_HIBAND);
			ovi->SetCurrent(slot, i, 5.0e-7, 0.5, -0.5, range, VI_RANGE_16V, VI_HIBAND);
            ovi->SetRelays(slot, i, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
			WaitmSec(1);
        }
    }

    ovi->SetRelays(slot, pin, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
    return averageSum / (channels - 1);
}

bool VerifyForceCurrent (UINT slot)
{
	BOOL passFlag = TRUE;
    double HPmeasured1;
    char comment[512];
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
	int testID;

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

    double specMultiplier = GetSpecMultiplier();
   	const char * VerifyFCTestName = "OVI Force Current Verification";
    tester->DLogTestTitle (VerifyFCTestName);

	BOOL factoryTestMode = tester->GetGParmBool("FactoryTestMode");

	// The 1A range has 4 extra measurement points
	// which are enabled by "FactoryTestMode".
	// The first 5 are kept as-is to match test the old testID's (for Cpk).
	double  verifyPoints1A[9]    = { -0.5, -0.25, 0.0, 0.25, 0.5, -0.75, 0.75, -1.0, 1.0 };
	double  verifyPointsOther[5] = { -1.0, -0.50, 0.0, 0.50, 1.0 };
	double *verifyArray; // Pointer to one of the above
	int     numPoints;   // the number of elements in the above arrays

	sba->ConnectDVMCurrent(CageForSlot(slot));
	for (int j = startRange ; j <= lastRange ; j++)
    { 
		if ( !ovi->IsRangeValid(slot, (VI_RANGES) j))
			continue; // to next j

        maxRange = ovi->RangeMaximum((VI_RANGES) j);
        rangeSpec = maxRange * ISPEC;

		if (j == VI_RANGE_1A) {
			verifyArray   = verifyPoints1A;
			numPoints     = (factoryTestMode) ? 9 : 5;
		}
		else { // all other ranges
			verifyArray   = verifyPointsOther;
			numPoints     = 5;
		}	

		// This avoids high-current glitches if the meter range changes with current flowing.
		Set_Meter_Config((VI_RANGES) j);

        	for (int i = startChannel ; i <= lastChannel ; i++)
            {
				ovi->SetRelays(slot, i, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
				WaitmSec(1);

				testID = (abs(OVI_AUTONUM))*8*(j-startRange+1);
        		for (int k = 0, count = 1 ; k < numPoints ; k++, count++)
    	    	{
    		    	current = maxRange * verifyArray[k];
                    posCurrent = current;
                    if (posCurrent < 0.0)
                        posCurrent = - posCurrent;
                    valueSpec = posCurrent * ISPEC;
            		if (j == OVI_RANGE_1A || j == VI_RANGE_100MA)
                        valueSpec = posCurrent * BIG_ISPEC;
                    if (j == VI_RANGE_500UA)
                        valueSpec = posCurrent * SMALL_ISPEC;
    
					ovi->SetCurrent(slot, i, current, 16.0, -16.0, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
					WaitmSec(25);
           	    	g_dcv_meter->make_meter_measurement(HPmeasured1);
					ovi->SetCurrent(slot, i, 0.0, 16.0, -16.0, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
					if (posCurrent > 0.5) {
						WaitmSec(50); // for 33% duty cycle restriction
					}
    
                    fullSpec = rangeSpec + valueSpec;
                    fullSpec *= specMultiplier;

					sprintf(comment,"%s current %g", g_OviLoadString[j], current);
			        passFlag &= tester->DLog (testID, "IForce", HPmeasured1, current - fullSpec, current + fullSpec, U_A, comment, slot, i);
					testID = OVI_AUTONUM;
                }
				ovi->SetRelays(slot, i, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
				WaitmSec(1);
            }
    }
    sba->DisconnectDVM();

	g_passFlag &= passFlag;
	return passFlag;
}

bool VerifySmallForceCurrent (UINT slot)
{
	BOOL passFlag = TRUE;
    double measured;
    char comment[512];
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
	int testID;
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

    int channels = ovi->ChannelCount(slot);
    double specMultiplier = GetSpecMultiplier();

   	const char * VerifySFCTestName = "OVI Small Force Current Verification";
    tester->DLogTestTitle (VerifySFCTestName);

    int i,j,k;
    for (j = startRange ; j <= lastRange ; j++)
    { 
		if ( !ovi->IsRangeValid(slot, (VI_RANGES) j))
			continue; // to next j - range loop

        maxRange = ovi->RangeMaximum((VI_RANGES) j);
        rangeSpec = maxRange * ISPEC;
		for (i = 1 ; i <= channels ; i++) {
			ovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (VI_RANGES)j, VI_RANGE_AUTO, VI_HIBAND);
		}

            for (i = startChannel ; i <= lastChannel ; i++)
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
		    if (k == -VERIFY_RESOLUTION)
			testID = (abs(OVI_AUTONUM))*8*(j-startRange+1);
		    else
			testID = OVI_AUTONUM;
		    passFlag &= tester->DLog (testID, "IForce", measured, current - fullSpec, current + fullSpec, U_A, comment, slot, i);

                }
               	ovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (VI_RANGES)j, VI_RANGE_AUTO, VI_HIBAND);
            }
    }

	g_passFlag &= passFlag;
	return passFlag;
}

bool VerifyMeasureVoltage (UINT slot)
{
	BOOL passFlag = TRUE;
    char comment[512];
	// Use parameter to determine looping.
	int testID;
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

    double	specMultiplier = GetSpecMultiplier(),
			VSpec = VSPEC;
	int Resolution = VERIFY_RESOLUTION;
	VI_CAL_MODE mode;

	ovi->GetVCalMode( slot, mode );

	if ( mode == VI_V_HI_ACCURACY ) {
		VSpec = HA_VSPEC;
		Resolution *= 2;
	}

	const char * VerifyMVTestName = "OVI Measure Voltage Verification";
	tester->DLogTestTitle (VerifyMVTestName);

	sba->ConnectDVMVoltage(CageForSlot(slot));
	for (int j = startRange ; j <= lastRange ; j++)
	{
		if (ovi->IsMVRangeValid(slot, (VI_RANGES) j))
		{
			for (int i = startChannel ; i <= lastChannel ; i++)
			{ 
				double	maxRange = ovi->MVRangeMaximum( (VI_RANGES)j ),
						rangeSpec = maxRange * VSpec;

				ovi->SetCurrentRange(slot, i, OVI_RANGE_5MA, (VI_RANGES) j);
				
				ovi->SetRelays(slot, i, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
				WaitmSec(1);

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
					ovi->MeasureVoltage (slot, i, &OVIV, 1, 1);

					sprintf(comment,"%s volts %g", g_OviLoadString[j], voltage);

					if (k == -Resolution) 
						testID = (abs(OVI_AUTONUM))*8*(j-startRange+1);
					else
						testID = OVI_AUTONUM;

					passFlag &= tester->DLog (testID, "VMeas Difference", OVIV - HPV, -fullSpec, fullSpec, U_V, comment, slot, i);

				}

				ovi->SetVoltage  (slot, i, 0.0, 0.001, -0.001, OVI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
				ovi->SetRelays(slot, i, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
				WaitmSec(1);
			}
		}
	}
	sba->DisconnectDVM();

	g_passFlag &= passFlag;
	return passFlag;
}


bool VerifyMeasureCurrent (UINT slot)
{
	BOOL passFlag = TRUE;
    char comment[512];
    double HPmeasured, HP_sum, Ovi_sum;
    double measured, idiff;
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
	int averageSet;
	int L;
	int testID;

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

    double specMultiplier = GetSpecMultiplier();
   	const char * VerifyMCTestName = "OVI Measure Current Verification";
    tester->DLogTestTitle (VerifyMCTestName);

	BOOL factoryTestMode = tester->GetGParmBool("FactoryTestMode");

	// The 1A range has 2 extra measurement points
	// which are enabled by "FactoryTestMode".
	// The first 5 are kept as-is to match test the old testID's (for Cpk).
	double  verifyPoints1A[7]    = { -0.75, -0.375, 0.0, 0.375, 0.75, -1.00, 1.00 };
	double  verifyPointsOther[5] = { -1.00, -0.500, 0.0, 0.500, 1.00 };
	double *verifyArray; // Pointer to one of the above
	int     numPoints;   // the number of elements in the above arrays

	sba->ConnectDVMCurrent(CageForSlot(slot));
	for (int j = startRange ; j <= lastRange ; j++)
    {
        if ( !ovi->IsRangeValid(slot, (VI_RANGES) j))
			continue; // to next j

        maxRange = ovi->RangeMaximum((VI_RANGES) j);
        rangeSpec = maxRange * ISPEC;

		// The raw_tolerance computation keeps the limits on the 1A range consistent with previous versions,
		// allowing Cpk comparisons.
		double raw_tolerance;
		if (j == VI_RANGE_1A) {
			verifyArray   = verifyPoints1A;
			numPoints     = (factoryTestMode) ? 7 : 5;
			raw_tolerance = 0.75 * maxRange/2.0;
			averageSet    = 2;
		}
		else { // all other ranges
			verifyArray   = verifyPointsOther;
			numPoints     = 5;
			raw_tolerance = maxRange/2.0;
			averageSet    = 30;
		}	

		// This avoids high-current glitches if the meter range changes with current flowing.
		Set_Meter_Config((VI_RANGES) j);

            for (int i = startChannel ; i <= lastChannel ; i++)
            {
				ovi->SetRelays(slot, i, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
				WaitmSec(1);
        		for (int k = 0, count = 1 ; k < numPoints ; k++, count++)
    	    	{
    		    	current = maxRange * verifyArray[k];
                    posCurrent = current;
                    if (posCurrent < 0.0)
                        posCurrent = - posCurrent;
                    valueSpec = posCurrent * ISPEC;
            		if (j == OVI_RANGE_1A || j == VI_RANGE_100MA)
                        valueSpec = posCurrent * BIG_ISPEC;
                    if (j == VI_RANGE_500UA)
                        valueSpec = posCurrent * SMALL_ISPEC;
                        
                    ovi->SetCurrent(slot, i, current, 16.0, -16.0, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
					sprintf(comment,"%s current %g", g_OviLoadString[j], current);
					HP_sum = 0.0;
					Ovi_sum = 0.0;
					for (L = 0; L < 2; L++) 
					{
						g_dcv_meter->make_meter_measurement(HPmeasured);
						measured = ovi->MeasureAverageCurrent(slot, i, averageSet, AVERAGE_MEASURE_TIME / 32);

						testID = (abs(OVI_AUTONUM))*50*(j-startRange+1) + count*100000;
						if (L == 0)
						{
							passFlag &= tester->DLog (k == 0 ? testID :OVI_AUTONUM,"1st Meter Measurement", HPmeasured, current-raw_tolerance, current+raw_tolerance, U_A, comment, slot, i);
							passFlag &= tester->DLog (OVI_AUTONUM,"1st OVI Measurement", measured, current-raw_tolerance, current+raw_tolerance, U_A, comment, slot, i);
						}
						else
						{
							passFlag &= tester->DLog (OVI_AUTONUM ,"2nd Meter Measurement", HPmeasured, current-raw_tolerance, current+raw_tolerance, U_A, comment, slot, i);
							passFlag &= tester->DLog (OVI_AUTONUM,"2nd OVI Measurement", measured, current-raw_tolerance, current+raw_tolerance, U_A, comment, slot, i);
						}
						HP_sum += HPmeasured;
						Ovi_sum += measured;
					}
					HPmeasured = HP_sum/2; 
					measured = Ovi_sum/2;
					idiff = measured - HPmeasured;
                    fullSpec = rangeSpec + valueSpec;
                    fullSpec *= specMultiplier;

			       	passFlag &= tester->DLog (OVI_AUTONUM, "IMeas Difference", idiff, -fullSpec, fullSpec, U_A, comment, slot, i);

                }
    			ovi->SetCurrent(slot, i, 0.0, 16.0, -16.0, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
				ovi->SetRelays(slot, i, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
				WaitmSec(1);
            }
    }
    sba->DisconnectDVM();

	g_passFlag &= passFlag;
	return passFlag;
}

bool VerifySmallMeasureCurrent (UINT slot)
{
	BOOL passFlag = TRUE;
    char comment[512];
    double measured, idiff;
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
	int testID;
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

    int channels = ovi->ChannelCount(slot);
    double specMultiplier = GetSpecMultiplier();
  	const char * VerifySMCTestName = "OVI Small Measure Current Verification";
    tester->DLogTestTitle (VerifySMCTestName);

    for (int j = startRange ; j <= lastRange ; j++)
    {
        if ( !ovi->IsRangeValid(slot, (VI_RANGES) j))
			continue; // to next j

        maxRange = ovi->RangeMaximum((VI_RANGES) j);
        rangeSpec = maxRange * ISPEC;
   	 
		for (int i = startChannel ; i <= lastChannel ; i++)
		{
        	for (int k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
	        {
		    current = (maxRange * k) / VERIFY_RESOLUTION;
		    current *= 0.98;   //  Bob Smith experiment
                    posCurrent = current;
                    if (posCurrent < 0.0)
                        posCurrent = - posCurrent;
                    valueSpec = posCurrent * SMALL_ISPEC;
                    for (int ii = 1 ; ii <= channels ; ii++)
                    {
                    	if (ii != i)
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
		    if (k == -VERIFY_RESOLUTION)
			testID = (abs(OVI_AUTONUM))*8*(j-startRange+1);
		    else
			testID = OVI_AUTONUM;
		    passFlag &= tester->DLog (testID, "IMeas Difference", idiff, -fullSpec, fullSpec, U_A, comment, slot, i);
                }
               	ovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (VI_RANGES)j, VI_RANGE_AUTO, VI_HIBAND);
				ovi->SetRelays(slot, i, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
				WaitmSec(1);
            }
    }

	g_passFlag &= passFlag;
	return passFlag;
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
				tester->DLogTestMessage(1, "Invalid channel number %d'.", channel);
                channel = 0;
            }
        if (ovi->IsVi16(slot))
            if (channel > VI16_PINS)
            {
				tester->DLogTestMessage(1, "Invalid channel number %d'.", channel);
                channel = 0;
            }
        if (channel < 0)
            channel = 0;
    }
    return channel;
}

bool VerifyDifferentialMeasure (UINT slot)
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

    const char * VerifyMDVTestName = "OVI Measure Differential Voltage Verification";
    tester->DLogTestTitle (VerifyMDVTestName);


    for (int k = startRange ; k <= lastRange ; k++)
    {
        if ( !ovi->IsRangeValid(slot, (VI_RANGES) k)) {
            continue; // to next k
        }

        for (int i = startChannel1 ; i <= lastChannel1 ; i++)
            for (int j = startChannel2 ; j <= lastChannel2 ; j++)
                if (i != j)
                {
                    sprintf (comment, "Channels %d and %d.", i, j);
                    v1 = ovi->RangeMaximum((VI_RANGES) k);
                    v2 = v1 - 2.0;
                    ovi->SetVoltage  (slot, i, v1, 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
                    ovi->SetVoltage  (slot, j, v2, 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
                    WaitmSec (3);
                    result = ovi->MeasureDifferential (slot, i, j);
                    passFlag &= tester->DLog (abs(OVI_AUTONUM), "VMeas Differential", result, 1.978, 2.022, U_V, comment, slot, i);

                    v1 = - ovi->RangeMaximum((VI_RANGES) k);
                    v2 = v1 + 2.0;
                    ovi->SetVoltage  (slot, i, v1, 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
                    ovi->SetVoltage  (slot, j, v2, 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
                    WaitmSec (3);
                    result = ovi->MeasureDifferential (slot, i, j);
                    passFlag &= tester->DLog (OVI_AUTONUM, "VMeas Differential", result, -2.022, -1.978, U_V, comment, slot, i);
                }
    }

    g_passFlag &= passFlag;
    return passFlag;
}

bool VerifyCalTemperature     (UINT slot)
{
    tester->DLogTestTitle("OVI Temperature Check");
    StiViBoard* Board = (StiViBoard*) ovi->GetBoard(slot);
	bool passFlag = true;

    if (Board) {
   		double Cal_temperature = Board->GetLastCalTemperature();
   		double Vrf_temperature = sba->ReadTemperature(slot);
   		double delta           = Vrf_temperature - Cal_temperature;
        char msg[128];
		snprintf(msg, sizeof(msg), "Cal temperature = %g C, Temperature now = %g C",
			Cal_temperature, Vrf_temperature);
		passFlag &= tester->DLog(OVI_AUTONUM, "Temperature change since Calibration",
			delta, -5.0, 5.0, U_deg_C, msg, slot, 0);
	}

	g_passFlag &= passFlag;
	return passFlag;
}

bool VerifyVoltageClamps     (UINT slot)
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
    const char * VerifyForceIMeasClampV = "OVI Test Force I Measure Clamp V";
    tester->DLogTestTitle (VerifyForceIMeasClampV);

    Set_Meter_Config(VI_RANGE_16V);
    sba->ConnectDVMVoltage(CageForSlot(slot));

    for (int i = startChannel ; i <= lastChannel ; i++)
    {
        ovi->SetRelays(slot, i, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
        WaitmSec(1);

        m_time = 5;
        sprintf(dlogName,"IForce ClampMeas +V 4 Percent");
        ovi->SetCurrent (slot, i, 0.0001, 0.64, -0.64, OVI_RANGE_5MA);
        
        WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
        passFlag &= tester->DLog (abs(OVI_AUTONUM), dlogName, HPmeasured1, 0.34, 0.94, U_V, 0, slot, i);
        sprintf(dlogName,"IForce ClampMeas -V 4 Percent");
        ovi->SetCurrent (slot, i, -0.0001, .64, -.64, OVI_RANGE_5MA);
        

        WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
        passFlag &= tester->DLog (OVI_AUTONUM, dlogName, HPmeasured1, -0.94, -0.34, U_V, 0, slot, i);
        m_time = 5;
        sprintf(dlogName,"IForce ClampMeas +V 50 Percent");
        ovi->SetCurrent (slot, i, 0.0001, 8.0, -8.0, OVI_RANGE_5MA);
        
        WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
        passFlag &= tester->DLog (OVI_AUTONUM, dlogName, HPmeasured1, 7.86, 8.46, U_V, 0, slot, i);

        sprintf(dlogName,"IForce ClampMeas -V 50 Percent");
        ovi->SetCurrent (slot, i, -0.0001, 8.0, -8.0, OVI_RANGE_5MA);
        
        WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
        passFlag &= tester->DLog (OVI_AUTONUM, dlogName, HPmeasured1, -8.46, -7.86, U_V, 0, slot, i);

        m_time = 8;
        sprintf(dlogName, "IForce ClampMeas +V 100 Percent");
        ovi->SetCurrent (slot, i, 0.0001, 16.0, -16.0, OVI_RANGE_5MA);
        
        WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
        passFlag &= tester->DLog (OVI_AUTONUM, dlogName, HPmeasured1, 16.02, 16.62, U_V, 0, slot, i);

        sprintf(dlogName, "IForce ClampMeas -V 100 Percent");
        ovi->SetCurrent (slot, i, -0.0001, 16.0, -16.0, OVI_RANGE_5MA);
        
        WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
        passFlag &= tester->DLog (OVI_AUTONUM, dlogName, HPmeasured1, -16.62, -16.02, U_V, 0, slot, i);

        ovi->SetRelays(slot, i, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
        WaitmSec(1);
    }
    sba->DisconnectDVM();

    g_passFlag &= passFlag;
    return passFlag;
}

bool VerifyCurrentClamps     (UINT slot)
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

    const char * VerifyFVMeasClampI = "OVI Test Force V Measure Clamp I";
    tester->DLogTestTitle (VerifyFVMeasClampI);

    Set_Meter_Config(VI_RANGE_5MA);
    sba->ConnectDVMCurrent(CageForSlot(slot));

    for (int i = startChannel ; i <= lastChannel ; i++)
    {
        ovi->SetRelays(slot, i, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
        WaitmSec(1);

        m_time = 5;
        sprintf(dlogName,"VForce ClampMeas +I 4 Percent");
        ovi->SetVoltage (slot, i, 0.7, 0.0002, -0.0002, OVI_RANGE_5MA);
        

        WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
        passFlag &= tester->DLog (abs(OVI_AUTONUM), dlogName, HPmeasured1, 0.00015, 0.00025, U_A, 0, slot, i);

        sprintf(dlogName,"VForce ClampMeas -I 4 Percent");
        ovi->SetVoltage (slot, i, -0.7, 0.0002, -0.0002, OVI_RANGE_5MA);
        
        WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
        passFlag &= tester->DLog (OVI_AUTONUM, dlogName, HPmeasured1,  -0.00025, -0.00015, U_A, 0, slot, i);

        m_time = 5;
        sprintf(dlogName,"VForce ClampMeas +I 50 Percent");
        ovi->SetVoltage (slot, i, 0.7, 0.0025, -0.0025, OVI_RANGE_5MA);
        
        WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
        passFlag &= tester->DLog (OVI_AUTONUM, dlogName, HPmeasured1, 0.00246, 0.00264, U_A, 0, slot, i);

        sprintf(dlogName,"VForce ClampMeas -I 50 Percent");
        ovi->SetVoltage (slot, i, -0.7, 0.0025, -0.0025, OVI_RANGE_5MA);
        
        WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
        passFlag &= tester->DLog (OVI_AUTONUM, dlogName, HPmeasured1, -0.00264, -0.00246, U_A, 0, slot, i);

        m_time = 8;
        sprintf(dlogName, "VForce ClampMeas +I 100 Percent");
        ovi->SetVoltage (slot, i, 0.7, 0.005, -0.005, OVI_RANGE_5MA);
        
        WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
        passFlag &= tester->DLog (OVI_AUTONUM, dlogName, HPmeasured1, 0.00501, 0.00519, U_A, 0, slot, i);

        sprintf(dlogName, "VForce ClampMeas -I 100 Percent");
        ovi->SetVoltage (slot, i, -0.7, 0.005, -0.005, OVI_RANGE_5MA);
        
        WaitmSec (m_time);
        g_dcv_meter->make_meter_measurement(HPmeasured1);
        passFlag &= tester->DLog (OVI_AUTONUM, dlogName, HPmeasured1, -0.00519, -0.00501, U_A, 0, slot, i);

        ovi->SetRelays(slot, i, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
        WaitmSec(1);
    }

    sba->DisconnectDVM();

    g_passFlag &= passFlag;
    return passFlag;
}

static int InitializeMeter (void)
{
	if (g_dcv_meter->meter_reset() == true)
	{
		//  1: OK, initialized and rear terminals connected
		// -1; Error, rear terminals not connected
		g_meterInitialized = (g_dcv_meter->rear_terminals_connected()) ? 1 : -1;
	} else
		g_meterInitialized = 0;
    return g_meterInitialized;
}

bool InitializeCalVerify(UINT slot) 
{
	char message[512];

	tester->DLogSetChansPerSlot(NUMBER_CHANNELS_PER_SLOT);
	//ovi->BoardInit( slot);
	
	ovi->GateOn(slot);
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
				// Abort is not a failure
    			sprintf(message, "DVM initialization : Cal/Verify requires DVM");
				tester->DLogTestMessage(1,message);
                return false;
			}
        }
	}

    tester->SetBin(1);
    tester->DisqualifyBin(1);

	const char* bType = (ovi->IsVi16(slot)) ? "VI16" : "OVI";
	StiFlashHeader eeprom; 
	STISTATUS readStatus = ovi->ReadEEPromHeader (slot, eeprom);
	if (readStatus == STISTATUS_OK)
	{
		LbLogHeader(slot, bType, eeprom);
	}
	else
	{
		char comment[512];
		sprintf (comment, "Slot %3d %-12s ID EEPROM NOT PROGRAMMED", slot, bType);
		tester->DLogTestMessage(1, comment);
	}

	ovi->ConnectLocalGroundSense(slot, VI_RELAY_CLOSE);

    return true;
}

void CleanupCalVerify(UINT slot) 
{
	ovi->ConnectLocalGroundSense(slot, VI_RELAY_OPEN);
	g_pmu->open_local_ground_sense(slot);

	ovi->GateOff(slot);
	
	ovi->BoardInit( slot);
	sba->BoardInit  (SbaSlotForCageSlot(slot));
}
