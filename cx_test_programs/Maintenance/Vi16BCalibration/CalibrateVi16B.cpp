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
#include "Vi16BCalibration.h"


#ifndef WIN32
#endif

#include "DcvMeter.h"
#include <algorithm>
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

#define VSPEC       0.0005		// 0.05 percent
#define ISPEC       0.001		// 0.1 percent
#define SMALL_ISPEC 0.003		// 0.3 percent
#define BIG_ISPEC   0.0015      // 0.15 percent
#define VERIFY_RESOLUTION   2   // Number of times to check each pole.
#define AVERAGE_MEASURE_TIME    1.0/600.0    // a line cycle. (actually only 1/10th line cycle)

#define MAX_NEG_VOLTS 4.0


/* Global Variables */
//static int gpib_id;
static int g_meterInitialized;
       bool g_passFlag;

typedef struct
{
      double imOffsets[VI16_PINS];
} IMEAS_OFFSETS;

//SPR 145387 - Create slot-based arrays to store offsets.  This became
//an issue when this diag started running in Unison as each task is
//looped over all slots so having just a pin-based array means the last
//slot's data is used for all slots in the next task.
static std::map<int, IMEAS_OFFSETS> g_fiveuAmpOffsets;
static std::map<int, IMEAS_OFFSETS> g_fiftyuAmpOffsets;

static const char* g_vi16BMode[2] = {"Normal", "Extended"};
bool	ResetTestID = false; // Use only to reset Test-ID, Sshah, 6/24/08. 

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

static double CalculateGain (double range, double averageDiff)
{
    double gain = 1.0;
    if (averageDiff != 0)
		gain = range / averageDiff;
    return gain;
}

static void InitCalMode( int slot )
{
	BOOL bHiAcc = tester->GetModeVarBool( "VI_CAL_V_HI_ACCURACY" );

	if ( bHiAcc )
		ovi->SetVCalMode( slot, VI_V_HI_ACCURACY );
	else
		ovi->SetVCalMode( slot, VI_V_STD_ACCURACY );


	unsigned int num_p = tester->GetModeVarInt( "VI_CAL_PNTS_NUM" );
	char var_name[32];
	DoubleArr cp;

	if ( num_p > 1 ) {	// read calibration points from mode variables

		cp.resize( num_p );

		for ( unsigned int i = 0;  i < num_p;  i++ ) {
			snprintf( var_name, sizeof(var_name), "VI_CAL_PNT%d", i+1 );
			cp[i] = tester->GetModeVarFloat( var_name );
		}
	} else {		// set calibration points array to default value

		double calpts[] = {-16.0, -9.0, -4.0, 0.0, 4.0, 9.0, 16.0};
		num_p = sizeof(calpts)/sizeof(calpts[0]);

		cp.resize( num_p );

		for ( unsigned int i = 0;  i < num_p;  i++ )
			cp[i] = calpts[i];
	}

	ovi->SetVCalPnts( slot, cp );
}

CCV_STATE CalBForceVoltage (UINT slot)
{
    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest = TRUE;
	BOOL Fpass = TRUE;
	char comment[512];
	unsigned int channels = ovi->ChannelCount(slot);
	double	HPmeasured1, HPmeasured2, maxRange,
			offset = 0.0,
			gain = 1.0;
	Plot2D FrcCal(2);
	tester->DLogTestTitle("VI16BCAL Force Voltage Calibration");
	ResetTestID = true;

	// SPR 127081
    int	test_count = 0;

    for (int k = 0 ; k < 2 ; k++)
	{
        ovi->GateOff(slot);
        ovi->SetVi16BExtended(slot, k);
        ovi->GateOn(slot);
		for (int j = VI_RANGE_44V ; j < VI_RANGE_0V ; j++)
		{
			if (ovi->IsRangeValid(slot, (VI_RANGES) j))
			{
				Set_Meter_Config((VI_RANGES) j);
    			for (UINT i = 1 ; i <= channels ; i++)
				{
					// Clear calibration values;
					maxRange = ovi->RangeMaximum((VI_RANGES) j);
					snprintf(comment, sizeof(comment), "%s, %s mode", g_OviLoadString[j], g_vi16BMode[k]);
        			ConnectVCalRelayToMeter (slot, i);
        			ovi->SetVoltage  (slot, i, 0.0, 0.001, -0.001, OVI_RANGE_5MA, (VI_RANGES) j, VI_HIBAND);
					ovi->WaitmSec(10); // Settling time for SetVoltage
					g_dcv_meter->make_meter_measurement(HPmeasured1);
        			offset = HPmeasured1;

        			ovi->SetVoltage  (slot, i, maxRange, 0.001, -0.001, OVI_RANGE_5MA, (VI_RANGES) j, VI_HIBAND);
					ovi->WaitmSec(10);
					g_dcv_meter->make_meter_measurement(HPmeasured1);

        			ovi->SetVoltage  (slot, i, -MAX_NEG_VOLTS, 0.001, -0.001, OVI_RANGE_5MA, (VI_RANGES) j, VI_HIBAND);
					ovi->WaitmSec(10);
					g_dcv_meter->make_meter_measurement(HPmeasured2);
					gain = CalculateGain (maxRange + MAX_NEG_VOLTS, HPmeasured1 - HPmeasured2);

					//Set Calibration values.
					ovi->SetForceGain  (slot, i, (VI_RANGES) j, gain);
					ovi->SetForceOffset(slot, i, (VI_RANGES) j, offset);
					OpenCalRelay (slot, i);

					if (!enableOverRangeTest)
					{
						Fpass &= tester->DLog ((ResetTestID) ? abs(VI16BCAL_AUTONUM) : VI16BCAL_AUTONUM,"Force Voltage Gain", gain, 0.9, 1.1,U_V, comment, slot, i);
					}
					else
					{
						Fpass &= tester->DLog (abs(VI16BCAL_AUTONUM) * (test_count * 2 + 1),"Force Voltage Gain", gain, 0.9, 1.1,U_V, comment, slot, i);
					}
        			Fpass &= tester->DLog (VI16BCAL_AUTONUM,"Force Voltage Offset", offset, -0.08, 0.08,U_V, comment, slot, i);

					// SPR 127081 begin
					if (enableOverRangeTest)
					{
						//*******************************************************************
						//*  For the ideal case of force voltage
						//*  The DAC value for +(max_voltage_for_the range)	===> 0xFFFF
						//*  The DAC value of positive one LSB				===> 0x8001
						//*  The DAC value for 0 							===> 0x8000
						//*  The DAC value of negative one LSB				===> 0x7FFF
						//*  The DAC value for -(max_voltage_for the_range)	===> 0x0000
						//*
						//*  The equation is derived from device driver ForceDac() of
						//*  /vobs/test_scape/Source/IDrivers/Ovi/OviIDriver.cpp.
						//*  The code must be updated, if the device driver changes the equation.
						//******************************************************************
						double Umax_rng    = ovi->RangeMaximum( (VI_RANGES)j );
						double resolution  = (Umax_rng * 2) / ((double)0xFFFF);  

						// For +(max_voltage_for_the_range)
						double set_val     = (Umax_rng - offset) * gain;
						int    count       = (int)(set_val / resolution);
						int    dac_count   = count + 32768;

						Fpass &= tester->DLog (abs(VI16BCAL_AUTONUM) * (test_count * 2 + 251) ,"DAC value for range maximum", dac_count, 0, 65535, U_NULL, g_OviLoadString[j], slot, i);

						// For -(max_voltage_for_the_range)
						set_val   = (-MAX_NEG_VOLTS - offset) * gain;
						count     = (int)(set_val / resolution);
						dac_count = count + 32768;

						Fpass &= tester->DLog (VI16BCAL_AUTONUM,"DAC value for range minimum", dac_count, 0, 65535, U_NULL, g_OviLoadString[j], slot, i);

						test_count++;
					}
					// SPR 127081 end
					
        			ovi->SetVoltage  (slot, i, 0.0, 0.0025, -0.0025, OVI_RANGE_5MA, (VI_RANGES) j, VI_HIBAND);

					FrcCal[0].x = -16.0;
					FrcCal[0].y = gain * (FrcCal[0].x - offset);

					FrcCal[1].x = 16.0;
					FrcCal[1].y = gain * (FrcCal[1].x - offset);

					ovi->AssignUForceCalPoints( slot, i, (VI_RANGES)j, FrcCal );
					ResetTestID = false;
        		}
			}
		}
	}

    ovi->GateOff(slot);
    ovi->SetVi16BExtended(slot, FALSE);
    ovi->GateOn(slot);
	g_passFlag &= Fpass;
	return Fpass ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE CalBMeasureVoltage (UINT slot)
{
    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest = TRUE;
	BOOL Mpass = TRUE;
	char comment[512];
	unsigned int channels = ovi->ChannelCount(slot);

	double	measured1, measured2, maxRange, maxNeg,
			HPmeasured1, HPmeasured2,
			offset = 0.0,
			gain = 1.0;
	Plot2D MsrCal( 2 );
	tester->DLogTestTitle("VI16BCAL Measure Voltage Calibration");
	ResetTestID = true;

	// SPR 127081
    int	test_count = 0;

    for (int k = 0 ; k < 2 ; k++)
	{
        ovi->GateOff(slot);
        ovi->SetVi16BExtended(slot, k);
        ovi->GateOn(slot);
		for (int j = VI_RANGE_44V ; j < VI_RANGE_0V ; j++)
		{
			if (ovi->IsMVRangeValid(slot, (VI_RANGES) j))
			{
				Set_Meter_Config((VI_RANGES) j);
    			for (UINT i = 1 ; i <= channels ; i++)
				{ 
					// Calibration relays and HP.
					ovi->SetCurrentRange(slot, i, VI_RANGE_5MA, (VI_RANGES) j);
					maxRange = ovi->MVRangeMaximum((VI_RANGES) j);
					snprintf(comment, sizeof(comment), "%s, %s mode", g_OviLoadString[j], g_vi16BMode[k]);
        			ConnectVCalRelayToMeter (slot, i);
					VI_RANGES setRange = (VI_RANGES) j;
                    maxNeg = MAX_NEG_VOLTS;
//					if (setRange == VI_RANGE_8V)
//						setRange =  VI_RANGE_16V;
					if (setRange == VI_RANGE_2V)
                    {
						setRange =  VI_RANGE_4V;
                        maxNeg = 2.0;
                    }
        			/*  measure V */
        			ovi->SetVoltage  (slot, i, 0.0, 0.0025, -0.0025, VI_RANGE_5MA, setRange, VI_HIBAND);
					ovi->WaitmSec(10); // Settling time for SetVoltage
					g_dcv_meter->make_meter_measurement(HPmeasured1);
					measured1 = ovi->MeasureAverageVoltage( slot, i, 1000, 7e-6);

        			offset = measured1 - HPmeasured1;
        			
        			ovi->SetVoltage  (slot, i, maxRange, 0.0025, -0.0025, VI_RANGE_5MA, setRange, VI_HIBAND);
					ovi->WaitmSec(10);
					g_dcv_meter->make_meter_measurement(HPmeasured1);
					measured1 = ovi->MeasureAverageVoltage( slot, i, 1000, 7e-6);
        
        			ovi->SetVoltage  (slot, i, -maxNeg, 0.0025, -0.0025, VI_RANGE_5MA, setRange, VI_HIBAND);
					ovi->WaitmSec(10);
					g_dcv_meter->make_meter_measurement(HPmeasured2);
					measured2 = ovi->MeasureAverageVoltage( slot, i, 1000, 7e-6);
					gain = CalculateGain (HPmeasured1 - HPmeasured2, measured1 - measured2);
        
					ovi->SetMeasureGain  (slot, i, (VI_RANGES) j, gain);
					ovi->SetMeasureOffset(slot, i, (VI_RANGES) j, offset);
        
					if (!enableOverRangeTest)
					{
						Mpass &= tester->DLog ((ResetTestID) ? abs(VI16BCAL_AUTONUM) : VI16BCAL_AUTONUM,"Measure Voltage Gain", gain, 0.9, 1.2,U_V, comment, slot, i);
					}
					else
					{
						Mpass &= tester->DLog (abs(VI16BCAL_AUTONUM) * (test_count * 2 + 1),"Measure Voltage Gain", gain, 0.9, 1.2,U_V, comment, slot, i);
					}
        			Mpass &= tester->DLog (VI16BCAL_AUTONUM,"Measure Voltage Offset", offset, -0.08, 0.08,U_V, comment, slot, i);
        		
					// SPR 127081 begin
					if (enableOverRangeTest)
					{
						//*******************************************************************
						//*  For the ideal case of measure voltage
						//*  The ADC value for +(max_voltage_for_the range)	===> 0x7FFF
						//*  The ADC value of positive one LSB				===> 0x0001
						//*  The ADC value for 0 							===> 0x0000
						//*  The ADC value of negative one LSB				===> 0xFFFF
						//*  The ADC value for -(max_voltage_for the_range)	===> 0x8000
						//*
						//*  The equation is derived from device driver ScaleVoltageFifoValue() of
						//*  /vobs/test_scape/Source/IDrivers/Ovi/OviIDriver.cpp.
						//*  The code must be updated, if the device driver changes the equation.
						//******************************************************************
						double res_max;
						double Umax_rng   = ovi->MVRangeMaximum( (VI_RANGES)j );

						if (setRange == VI_RANGE_2V)
						{
							res_max   = ovi->MVRangeMaximum(setRange);
						}
					    else
						{
							res_max   = Umax_rng;
						}

						double resolution = (res_max * 2) / ((double)0xFFFF);  
						// for +(max_voltage_for_the range)
						double set_val    = (Umax_rng / gain) + offset;
						int    count      = (int)(set_val / resolution);

						// In order to make the checking condition simple,
						// (ADC count + 32768) will offset all the negative count
						int    chk_count  = count + 32768;

						Mpass &= tester->DLog (abs(VI16BCAL_AUTONUM) * (test_count * 2 + 301),"ADC value for range maximum", chk_count, 1, 65534, U_NULL, g_OviLoadString[j], slot, i);

						// for +(min_voltage_for_the range)
						set_val   = (-maxNeg / gain) + offset;
						count     = (int)(set_val / resolution);
						chk_count = count + 32768;

						Mpass &= tester->DLog (VI16BCAL_AUTONUM,"ADC value for range minimum", chk_count, 1, 65534, U_NULL, g_OviLoadString[j], slot, i);

						test_count++;
					}
					// SPR 127081 end

        			ovi->SetVoltage  (slot, i, 0.0, 0.0025, -0.0025, OVI_RANGE_5MA, setRange, VI_HIBAND);
					
					MsrCal[0].x = -16.0;
					MsrCal[0].y = gain * (MsrCal[0].x - offset);

					MsrCal[1].x = 16.0;
					MsrCal[1].y = gain * (MsrCal[1].x - offset);

					ovi->AssignUMeasureCalPoints( slot, i, (VI_RANGES)j, MsrCal );

					OpenCalRelay (slot, i);
					ResetTestID = false;
				}
			}
		}
	}

	g_passFlag &= Mpass;
	return Mpass ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE CalBForceCurrent (UINT slot)
{
	double HPmeasured1, HPmeasured2;
    double measured, maxRange;
	char comment[512];
	double gain5mA[VI16_PINS];
    
	//initalize gain5mA
	for(int i = 0 ; i < VI16_PINS ; ++i)
		gain5mA[i] = 0.0;
	
    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest = TRUE;
	BOOL passFlag = TRUE;
    double offset = 0.0;
    double gain = 1.0;
	double ilim;
	int measurePin;
    int channels = ovi->ChannelCount(slot);
    tester->DLogTestTitle("VI16BCAL Force Current Calibration");
	ResetTestID = true;

	// SPR 127081
	int	test_count = 0;

    for (int k = 0 ; k < 2 ; k++)
	{
        ovi->GateOff(slot);
        ovi->SetVi16BExtended(slot, k);
        ovi->GateOn(slot);
		for (int j = OVI_RANGE_1A ; j < VI_RANGE_MAX ; j++)
        {
            maxRange = ovi->RangeMaximum((VI_RANGES) j);
            if (k == 1 && maxRange > 50 mA)
                maxRange = 50 mA;
            if (ovi->IsRangeValid(slot, (VI_RANGES) j))
			{
				Set_Meter_Config((VI_RANGES) j);
            	for (int i = 1 ; i <= channels ; i++)
            	{
                    snprintf(comment, sizeof(comment), "%s, %s mode", g_OviLoadString[j], g_vi16BMode[k]);
                    if (j < OVI_RANGE_50UA)
                    {
            			ConnectICalRelayToMeter (slot, i); 
        	            ovi->SetCurrent(slot, i, 0.0, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
						ovi->WaitmSec(10); // Settling time for SetVoltage
						g_dcv_meter->make_meter_measurement(HPmeasured1);
        			    offset = HPmeasured1;		
        
            	        ovi->SetCurrent(slot, i, maxRange, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
						ovi->WaitmSec(10);
						g_dcv_meter->make_meter_measurement(HPmeasured1);

            	        ovi->SetCurrent(slot, i, -maxRange, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
						ovi->WaitmSec(10);
						g_dcv_meter->make_meter_measurement(HPmeasured2);
                        gain = CalculateGain (maxRange * 2, HPmeasured1 - HPmeasured2);
                    }
                    else
                    {
                        measurePin = (i % channels) + 1;
        				WaitmSec(1);
        	            ovi->SetCurrent(slot, i, 0.0, 1.0, -1.0, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
        	            ovi->SetVoltage(slot, measurePin, 0.0, maxRange, -maxRange, (VI_RANGES) j, VI_RANGE_AUTO, VI_HIBAND);
        				WaitmSec(1);
                        ovi->SetRelays(slot, i,			 OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
                        ovi->SetRelays(slot, measurePin, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
        				WaitmSec(25);
                       	//WaitmSec(25);
        				measured = ovi->MeasureAverageCurrent(slot, measurePin, 32, AVERAGE_MEASURE_TIME / 32);
        			    offset = - measured;
                        ovi->SetRelays(slot, i,			 OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
                        ovi->SetRelays(slot, measurePin, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
                    }
                    // Gain for ranges that cannot use the meter.
        			if (j == OVI_RANGE_5MA)
        				gain5mA[i - 1] = gain;
                    if (j >= OVI_RANGE_50UA)
		        // 50uA and 5uA gains are based on the 5mA measurements.  However, this must be adjusted by the
                        // Ratio of the current sense resisters. SPR: 115076, Brian Hunter
                        gain = gain5mA[i - 1] * VI_CHAN_LOW_I_GAIN_ADJ;
                    // Apply meter calibration to force measure.
        			if (j == OVI_RANGE_5UA)
        				offset += g_fiveuAmpOffsets[slot].imOffsets[measurePin - 1];
                        // offset += g_fiveuAmpOffsets[i - 1];
                    if (j == OVI_RANGE_50UA)
        				offset += g_fiftyuAmpOffsets[slot].imOffsets[measurePin - 1];
                        // offset += g_fiftyuAmpOffsets[i - 1];
        
        
            	    ovi->SetCurrent(slot, i, 0.0, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
                    ovi->SetForceGain   (slot, i, (VI_RANGES)j, gain);
        	        ovi->SetForceOffset (slot, i, (VI_RANGES)j, offset);
        			switch (j)
        			{
        			case VI_RANGE_1A:     ilim = 20e-3;  break;
        			case VI_RANGE_100MA:  ilim = 2e-3;   break;
        			case VI_RANGE_50MA:   ilim = 1e-3;   break;
        			case VI_RANGE_5MA:    ilim = 100e-6; break;
        			case VI_RANGE_500UA:  ilim = 10e-6;  break;
        			case VI_RANGE_50UA:   ilim = 1e-6;   break;
        			case VI_RANGE_5UA:    ilim = 0.1e-6; break;
        	           default:   ilim = 0.1;    break;
        			}
                    
					if (!enableOverRangeTest)
					{
						passFlag &= tester->DLog ((ResetTestID) ? abs(VI16BCAL_AUTONUM) : VI16BCAL_AUTONUM,"Force Current Gain", gain, 0.9, 1.1,U_A, comment, slot, i);
					}
					else
					{
						passFlag &= tester->DLog (abs(VI16BCAL_AUTONUM) * (test_count * 2 + 1),"Force Current Gain", gain, 0.9, 1.1,U_A, comment, slot, i);
					}
        		    passFlag &= tester->DLog (VI16BCAL_AUTONUM,"Force Current Offset", offset, -ilim, ilim,U_A, comment, slot, i);

					// SPR 127081 begin
					if (enableOverRangeTest)
					{
						//*******************************************************************
						//*  For the ideal case of force current
						//*  The DAC value for +(max_current_for_the range)	===> 0xFFFF
						//*  The DAC value of positive one LSB				===> 0x8001
						//*  The DAC value for 0 							===> 0x8000
						//*  The DAC value of negative one LSB				===> 0x7FFF
						//*  The DAC value for -(max_current_for the_range)	===> 0x0000
						//*
						//*  The equation is derived from device driver ForceDac() of
						//*  /vobs/test_scape/Source/IDrivers/Ovi/OviIDriver.cpp.
						//*  The code must be updated, if the device driver changes the equation.
						//******************************************************************
						double resolution = (maxRange * 2) / ((double)0xFFFF);  
						double set_val    = (maxRange - offset) * gain;
						int    count      = (int)(set_val / resolution);
						int    dac_count  = count + 32768;

						passFlag &= tester->DLog (abs(VI16BCAL_AUTONUM) * (test_count * 2 + 501),"DAC value for range maximum", dac_count, 0, 65535, U_NULL, g_OviLoadString[j], slot, i);

						set_val   = (-maxRange - offset) * gain;
						count     = (int)(set_val / resolution);
						dac_count = count + 32768;

						passFlag &= tester->DLog (VI16BCAL_AUTONUM,"DAC value for range minimum", dac_count, 0, 65535, U_NULL, g_OviLoadString[j], slot, i);

						test_count++;
					}
					// SPR 127081 end

        	        OpenCalRelay (slot, i);
					WaitmSec( 1);
					ovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (VI_RANGES) j, VI_RANGE_AUTO, VI_HIBAND);
					WaitmSec( 1);
					ResetTestID = false;
        		}
			}
        }
    }
		
	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}


CCV_STATE CalBMeasureCurrent (UINT slot)
{
	double measured1, measured2;
	double HPmeasured1, HPmeasured2;
	char comment[512];
	int averageSet;
	double gain5mA[VI16_PINS];

	//initalize gain5mA
	for(int i = 0 ; i < VI16_PINS ; ++i)
		gain5mA[i] = 0.0;
	
    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest = TRUE;
	BOOL passFlag = TRUE;
    double offset = 0.0;
    double gain = 1.0;
	double ilim;
    int channels = ovi->ChannelCount(slot);
    tester->DLogTestTitle("VI16BCAL Measure Current Calibration");
	ResetTestID = true;

	// SPR 127081
	int	test_count = 0;

    for (int k = 0 ; k < 2 ; k++)
	{
        ovi->GateOff(slot);
        ovi->SetVi16BExtended(slot, k);
        ovi->GateOn(slot);
		for (int j = OVI_RANGE_1A ; j < VI_RANGE_MAX ; j++)
        {
			averageSet = 1000; 
			if (j == VI_RANGE_1A)
				averageSet = 2;
            if (ovi->IsRangeValid(slot, (VI_RANGES) j))
			{
				Set_Meter_Config((VI_RANGES) j);
            	for (int i = 1 ; i <= channels ; i++)
                { 
                    snprintf(comment, sizeof(comment), "%s, %s mode", g_OviLoadString[j], g_vi16BMode[k]);
                    double maxRange = ovi->RangeMaximum((VI_RANGES) j);
                    if (k == 1 && maxRange > 50 mA)
                        maxRange = 50 mA;
                    ovi->SetCurrent(slot, i, 0.0, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
        	    	// ConnectICalRelayToMeter (slot, i);
                    if (j < OVI_RANGE_50UA)
                    {
                    	ConnectICalRelayToMeter (slot, i); 
						ovi->WaitmSec(10); // Settling time
                        // SPR164663:  additional delay on low current ranges.
                        if (j == VI_RANGE_5MA) {
                            ovi->WaitmSec(10);
                        }
                        else if (j == VI_RANGE_500UA) {
                            ovi->WaitmSec(20);
                        }
						g_dcv_meter->make_meter_measurement(HPmeasured1);
        				measured1 = ovi->MeasureAverageCurrent(slot, i, averageSet, SAMPLE_PERIOD_MINIMUM * 10);
        	        	offset = measured1 - HPmeasured1;
                    }
                    else
                    {
                		// WaitmSec(50);
                		ovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (VI_RANGES) j, VI_RANGE_AUTO, VI_HIBAND);
                		WaitmSec(20);
        				measured1 = ovi->MeasureAverageCurrent(slot, i, averageSet, SAMPLE_PERIOD_MINIMUM * 10);
        	        	//offset = - measured1;
        				offset = measured1;   // Bob
                    }
        	
                    if (j < OVI_RANGE_50UA)
                    {   // Gain for ranges that can use the meter.
                        ovi->SetCurrent(slot, i, maxRange, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
						ovi->WaitmSec(10); // Settling time for SetCurrent
                        // SPR164663:  additional delay on low current ranges.
                        if (j == VI_RANGE_5MA) {
                            ovi->WaitmSec(10);
                        }
                        else if (j == VI_RANGE_500UA) {
                            ovi->WaitmSec(20);
                        }
						g_dcv_meter->make_meter_measurement(HPmeasured1);
        				measured1 = ovi->MeasureAverageCurrent(slot, i, averageSet, SAMPLE_PERIOD_MINIMUM * 10);
        
                        ovi->SetCurrent(slot, i, -maxRange, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
                        ovi->WaitmSec(10);
                        // SPR164663:  additional delay on low current ranges.
                        if (j == VI_RANGE_5MA) {
                            ovi->WaitmSec(10);
                        }
                        else if (j == VI_RANGE_500UA) {
                            ovi->WaitmSec(20);
                        }
						g_dcv_meter->make_meter_measurement(HPmeasured2);
        				measured2 = ovi->MeasureAverageCurrent(slot, i, averageSet, SAMPLE_PERIOD_MINIMUM * 10);
                        gain = CalculateGain (HPmeasured1 - HPmeasured2, measured1 - measured2);
                    }
                    // Gain for ranges that cannot use the meter.
        			if (j == OVI_RANGE_5MA)
        				gain5mA[i - 1] = gain;
                    if (j >= OVI_RANGE_50UA)
		        // 50uA and 5uA gains are based on the 5mA measurements.  However, this must be adjusted by the
                        // Ratio of the current sense resisters. SPR: 115076, Brian Hunter
                        gain = gain5mA[i - 1] / VI_CHAN_LOW_I_GAIN_ADJ;
                    // Stash offsets for Force cal.
					if (j == OVI_RANGE_5UA)
						g_fiveuAmpOffsets[slot].imOffsets[i - 1] = offset;
					if (j == OVI_RANGE_50UA)
						g_fiftyuAmpOffsets[slot].imOffsets[i - 1] = offset;

					ovi->SetCurrent(slot, i, 0.0, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
					ovi->SetMeasureGain  (slot, i, (VI_RANGES)j, gain);
					ovi->SetMeasureOffset(slot, i, (VI_RANGES)j, offset);
        			switch (j)
        			{
        			case VI_RANGE_1A:    ilim = 20e-3;  break;
        			case VI_RANGE_100MA: ilim = 2e-3;   break;
        			case VI_RANGE_50MA:  ilim = 1e-3;   break;
        			case VI_RANGE_5MA:   ilim = 100e-6; break;
        			case VI_RANGE_500UA: ilim = 10e-6;  break;
        			case VI_RANGE_50UA:  ilim = 1e-6;   break;
        			case VI_RANGE_5UA:   ilim = 0.1e-6; break;
        	           default:   ilim = 0.1;    break;
        			}
					if (!enableOverRangeTest)
					{
						passFlag &= tester->DLog ((ResetTestID) ? abs(VI16BCAL_AUTONUM) : VI16BCAL_AUTONUM,"Measure Current Gain", gain, 0.9, 1.2,U_A, comment, slot, i);
					}
					else
					{
						passFlag &= tester->DLog (abs(VI16BCAL_AUTONUM) * (test_count * 2 + 1),"Measure Current Gain", gain, 0.9, 1.2,U_A, comment, slot, i);
					}
           		    passFlag &= tester->DLog (VI16BCAL_AUTONUM,"Measure Current Offset", offset, -ilim, ilim,U_A, comment, slot, i);

					// SPR 127081 begin
					if (enableOverRangeTest)
					{
						//*******************************************************************
						//*  For the ideal case of measure current
						//*  The ADC value for +(max_current_for_the range)	===> 0x8001
						//*  The ADC value of positive one LSB				===> 0xFFFF
						//*  The ADC value for 0 							===> 0x0000
						//*  The ADC value of negative one LSB				===> 0x0001
						//*  The ADC value for -(max_current_for the_range)	===> 0x7FFF
						//*
						//*  The equation is derived from device driver ScaleCurrentFifoValue() of
						//*  /vobs/test_scape/Source/IDrivers/Ovi/OviIDriver.cpp.
						//*  The code must be updated, if the device driver changes the equation.
						//******************************************************************
						double resolution = (maxRange * 2) / ((double)0xFFFF);  
						// For +(max_current_for_the_range)
						double set_val    = (-maxRange / gain)  - offset;
						int    count      = (int)(set_val / resolution);

						// In order to make the checking condition simple,
						// (32768 - count) will offset all the negative count
						int    chk_count  = 32768 - count;
						passFlag &= tester->DLog (abs(VI16BCAL_AUTONUM) * (test_count * 2 + 501),"ADC value for range maximum", chk_count, 1, 65534, U_NULL, g_OviLoadString[j], slot, i);

						// For -(max_current_for_the_range)
						set_val   = (maxRange / gain)  - offset;
						count     = (int)(set_val / resolution);
						chk_count = 32768 - count;

						passFlag &= tester->DLog (VI16BCAL_AUTONUM,"ADC value for range minimum", chk_count, 1, 65534, U_NULL, g_OviLoadString[j], slot, i);

						test_count++;
					}
					// SPR 127081 end

        			OpenCalRelay (slot, i);
					WaitmSec(1);
					ovi->SetVoltage(slot, i, 0.0, 500e-6, -500e-6, VI_RANGE_500UA, VI_RANGE_AUTO, VI_LOBAND);
					ResetTestID = false;
                }
			}
        }
    }

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

static double MeterTable [VI16_PINS] [3];

static double RangeValue [VI_RANGE_0V] [2] = 
{
  { 40.0, -2.0 },
  { 12.0, -2.0 },
  {  6.0, -2.0 },
  {  2.0, -1.0 },
  {  0.8, -0.8 }
};

static void LoadMeterTable (UINT slot, VI_RANGES range)
{
	Set_Meter_Config(range);
    for (int i = 1 ; i <= VI16_PINS ; i++)
    {
        ConnectVCalRelayToMeter (slot, i);
        ovi->GateOn(slot, i);
        WaitmSec (5);
        ovi->SetVoltage  (slot, i, RangeValue[range][0], 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
		ovi->WaitmSec(10); // Settling time for SetVoltage
		g_dcv_meter->make_meter_measurement(MeterTable[i - 1][0]);
        ovi->SetVoltage  (slot, i, RangeValue[range][1], 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
		ovi->WaitmSec(10);
		g_dcv_meter->make_meter_measurement(MeterTable[i - 1][1]);
        ovi->SetVoltage  (slot, i, 0.0, 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
		ovi->WaitmSec(10);
		g_dcv_meter->make_meter_measurement(MeterTable[i - 1][2]);
        ovi->GateOff(slot, i);
        WaitmSec (5);
        OpenCalRelay (slot, i);
    }
}

CCV_STATE CalMeasureDifferentialVoltage (UINT slot)
{
	BOOL passFlag = TRUE;
    double diff1, diff2;
    double offset = 0.0;
    double gain = 1.0;
    char comment[512];
    tester->DLogTestTitle("VI16BCAL Measure Differential Voltage Calibration");
	ResetTestID = true;

    for (int l = 0 ; l < 2 ; l++)
	{
        ovi->GateOff(slot);
        tester->DLogFlush();
        ovi->SetVi16BExtended(slot, l);
		for (int k = VI_RANGE_44V ; k <= VI_RANGE_2V ; k++)
        {
            if (ovi->IsMVRangeValid(slot, (VI_RANGES) k))
            {
                ovi->GateOff (slot);
                LoadMeterTable (slot, (VI_RANGES) k);
                ovi->GateOn  (slot);
                for (int i = 1 ; i <= VI16_PINS ; i++)
				{
                    for (int j = 1 ; j <= VI16_PINS ; j++)
					{
                        if (i != j)
                        {
                            snprintf (comment, sizeof(comment), "Channels %d and %d, %s, %s mode.", i, j, g_OviLoadString[k], g_vi16BMode[l]);
                            ovi->SetMeasure  (slot, i, VI_MODE_VOLTAGE, (VI_RANGES) k);
                            ovi->SetMeasure  (slot, j, VI_MODE_VOLTAGE, (VI_RANGES) k);

                        	ovi->SetVoltage  (slot, i, RangeValue[k][0], 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
                        	ovi->SetVoltage  (slot, j, RangeValue[k][1], 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
                            WaitmSec (5);
							diff1 = ovi->MeasureAverageDifferential( slot, i, j, 1000);
                        	ovi->SetVoltage  (slot, i, RangeValue[k][1], 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
                        	ovi->SetVoltage  (slot, j, RangeValue[k][0], 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
                            WaitmSec (5);
							diff2 = ovi->MeasureAverageDifferential( slot, i, j, 1000);
        					gain = CalculateGain ((MeterTable[i - 1][0] - MeterTable[j - 1][1]) - 
                                                  (MeterTable[i - 1][1] - MeterTable[j - 1][0]), diff1 - diff2);
        			        passFlag &= tester->DLog ((ResetTestID) ? abs(VI16BCAL_AUTONUM) : VI16BCAL_AUTONUM, "Measure Differential Voltage Gain", gain, 0.9, 1.2,U_V, comment, slot, i);
        			        passFlag &= tester->DLog (VI16BCAL_AUTONUM, "Measure Differential Voltage Offset", offset, -0.08, 0.08, U_V, comment, slot, i);
    
                        	ovi->SetVoltage  (slot, i, 0.0, 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
                        	ovi->SetVoltage  (slot, j, 0.0, 0.003, -0.003, VI_RANGE_5MA, VI_RANGE_AUTO, VI_HIBAND);
                            WaitmSec (5);
							diff1 = ovi->MeasureAverageDifferential( slot, i, j, 1000);
        			        offset = diff1 - (MeterTable[i - 1][2] - MeterTable[j - 1][2]);

                            ovi->SetDifferentialGain   (slot, i, j, (VI_RANGES) k, gain);
                            ovi->SetDifferentialOffset (slot, i, j, (VI_RANGES) k, offset);
							ResetTestID = false;
                        }
					}
				}
            }
        }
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
		g_meterInitialized = 0;
    return g_meterInitialized;
}

bool InitializeCalB (UINT slot)
{
	if ( !g_loadboard_and_power_ok) {
		return false;
	}

	g_passFlag = TRUE;
	StiFlashHeader	eeprom; 
	char message[512];
	const char* bType;
	int MeterStatus;

	tester->DLogTestTitle("VI16BCAL Initialization");

	ovi->BoardInit( slot);
	ovi->GateOn(slot);
	MeterStatus = InitializeMeter();
	snprintf(message, sizeof(message), "DVM initialized.");
	bool DVMInitTst = true;
	if (! tester->IsEmulating() && MeterStatus != 1)
	{
		const char* msgDVMNotFound = "Digital Volt Meter not found on GPIB.\nCalibration cannot continue until the DVM is attached to GPIB.\nAttach DVM to continue.";
		const char* msgDVMFrontTerminals = "DVM Front Terminals Connected.\nCalibration cannot continue until rear terminals are connected.\nConnect rear terminals to continue.";
		int prompt = PBR_OK;
        if (MeterStatus == 0)
		{
			prompt = tester->PromptBox(msgDVMNotFound,PB_OKCANCEL);
			if (prompt == PBR_CANCEL)
				DVMInitTst = false;
			else
			{
				MeterStatus = InitializeMeter();
				if(MeterStatus != 1)
				{
					snprintf(message, sizeof(message), "DVM not found.");
					DVMInitTst = false; 
				}
			}
		}
		if (MeterStatus == -1)
		{
			prompt = tester->PromptBox(msgDVMFrontTerminals,PB_OKCANCEL);
			if (prompt == PBR_CANCEL)
				DVMInitTst = false;
			else if(InitializeMeter() != 1)
			{
				snprintf(message, sizeof(message), "DVM rear terminals not connected.");
				DVMInitTst = false;
			}
		}
	}
	g_passFlag &= tester->DLog(VI16BCAL_AUTONUM, "VI16B Calibration", DVMInitTst, TRUE, TRUE, U_BOOL, message, slot, 0);
	if(!g_passFlag)
        return FALSE;

    tester->SetBin(1);
    tester->DisqualifyBin(1);
    snprintf(message, sizeof(message), "Slot Number %d", slot);
    bType = "VI16B Calibration";
    g_passFlag &= tester->DLog(VI16BCAL_AUTONUM, bType, (double)slot, 0.0, (double)OEM_TOTAL_SLOTS, U_INT, message, slot, 0);
	ovi->ReadEEPromHeader(slot,eeprom);
    if (ovi->IsVi16(slot))
		LbLogHeader(slot, "VI16B", eeprom);
	else
		LbLogHeader(slot, "OVI", eeprom);
    ovi->ConnectLocalGroundSense(slot, VI_RELAY_CLOSE);

    StiViBoard* viBoard = (StiViBoard*) ovi->GetBoard(slot);
    if (viBoard)
		viBoard->SetCalibrated(CCV_NOT_RUN);
	InitCalMode( slot );

    return g_passFlag;
}

CCV_STATE CleanupCalB (UINT slot)
{
    ovi->ConnectLocalGroundSense(slot, VI_RELAY_OPEN);
	ovi->GateOff(slot);
	ovi->BoardInit( slot);
	CCV_STATE calStatus = CCV_FAILED;
    if (g_passFlag) {
		calStatus = CCV_PASSED;
        if (! tester->IsSequenceEnabled("CMR"))
            calStatus = CCV_INCOMPLETE;
        if (! tester->IsSequenceEnabled("ForceVoltage"))
            calStatus = CCV_INCOMPLETE;
        if (! tester->IsSequenceEnabled("ForceCurrent"))
            calStatus = CCV_INCOMPLETE;
        if (! tester->IsSequenceEnabled("MeasureVoltage"))
            calStatus = CCV_INCOMPLETE;
        if (! tester->IsSequenceEnabled("MeasureCurrent"))
            calStatus = CCV_INCOMPLETE;
    }
	return calStatus;
}
