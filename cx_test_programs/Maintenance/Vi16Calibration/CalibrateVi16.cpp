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
#include "Vi16Calibration.h"

#ifndef WIN32
#endif

#include "DcvMeter.h"
#include <algorithm>

#define VSPEC       0.0005		// 0.05 percent
#define ISPEC       0.001		// 0.1 percent
#define SMALL_ISPEC 0.003		// 0.3 percent
#define BIG_ISPEC   0.0015      // 0.15 percent
#define VERIFY_RESOLUTION   2   // Number of times to check each pole.
#define AVERAGE_MEASURE_TIME    1.0/600.0    // a line cycle. (actually only 1/10th line cycle)


/* Global Variables */
//static int gpib_id;
static int g_meterInitialized;
       bool   g_passFlag;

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

CCV_STATE CalForceVoltage (UINT slot)
{
	BOOL Fpass = TRUE;
	char comment[512], msg[128];
	unsigned int channels = ovi->ChannelCount(slot);
	VI_CAL_MODE mode;
    int IDmulti = 0;

	ovi->GetVCalMode( slot, mode );

	if ( mode == VI_V_HI_ACCURACY )
	{
		DoubleArr cp;
		unsigned int i, NumMeas = tester->GetModeVarInt( "VI_CAL_NUM_MEAS" );

		if ( NumMeas < 1 )
			NumMeas = 1;

        tester->DLogTestTitle("VI16 High Accuracy Force Voltage Calibration");

		ovi->GetVCalPnts( slot, cp );

		Plot2D FrcCal( cp.size() );

		for ( int j = OVI_RANGE_16V;  j < VI_RANGE_0V;  j++ )
		{
			if ( ovi->IsRangeValid(slot, (VI_RANGES)j) )
			{
				double	FSumX = 0.0,
						FSumXX = 0.0,
						Umax_rng = ovi->RangeMaximum( (VI_RANGES)j ),
						Umax_cal = fabs( cp[0] );

				if ( Umax_cal < fabs(cp[cp.size()-1]) )
					Umax_cal = fabs( cp[cp.size()-1] );

				double rng_factor = Umax_rng/Umax_cal;

				for ( i = 0;  i < cp.size();  i++ ) {

					double U = cp[i] * rng_factor;
					FrcCal[i].y = U;
					FSumX += U;
					FSumXX += U*U;
				}

				for ( i = 1;  i <= channels;  i++ )
				{
					double  FSumY = 0.0,
							FSumXY = 0.0;

					// Clear calibration values;
					sprintf( comment, "%s", g_OviLoadString[j] );
					ConnectVCalRelayToMeter( slot, i );

					std::sort( FrcCal.begin(), FrcCal.end(), Point2D::AbsLessThan );

					for ( unsigned int k = 0;  k < cp.size();  k++ )
					{
						double	U,
								Usum = 0.0,
								dU = 0.002*Umax_rng + 0.05*fabs(FrcCal[k].y),
								Uabs_max = dU + fabs(FrcCal[k].y);

						for ( unsigned int l = 0;  l < NumMeas;  l++ )
						{
							ovi->SetVoltage( slot, i, FrcCal[k].y, 0.001, -0.001, OVI_RANGE_5MA, (VI_RANGES)j, VI_HIBAND );
							WaitmSec(5);
							Usum += U = g_dcv_meter->MeasureAverageVoltageDCSafe( NumMeas, Uabs_max );
							sprintf( msg, "Uforcing(% 0f) - Uforced(% 0f)", FrcCal[k].y, U );
							Fpass &= tester->DLog(abs(VI16CAL_AUTONUM)*(k+1+IDmulti), msg, FrcCal[k].y - U, -dU, dU, U_V, comment, slot, i );
						}

						FrcCal[k].x = Usum/NumMeas;

						FSumY += FrcCal[k].x;
						FSumXY += FrcCal[k].y * FrcCal[k].x;
					}

					std::sort( FrcCal.begin(), FrcCal.end() );
					ovi->AssignUForceCalPoints( slot, i, (VI_RANGES)j, FrcCal );

					double	Fgain = ( cp.size()*NumMeas*FSumXX - FSumX*FSumX ) / ( cp.size()*NumMeas*FSumXY - FSumX*FSumY ),
							Foffset = ( FSumXX*FSumY - FSumX*FSumXY ) / ( cp.size()*NumMeas*FSumXX - FSumX*FSumX );

					ovi->SetForceGain  (slot, i, (VI_RANGES) j, Fgain);
					ovi->SetForceOffset(slot, i, (VI_RANGES) j, Foffset);

					Fpass &= tester->DLog (VI16CAL_AUTONUM,"Least Squares Force Voltage Gain", Fgain, 0.9, 1.1, U_V, comment, slot, i);
					Fpass &= tester->DLog (VI16CAL_AUTONUM,"Least Squares Force Voltage Offset", Foffset, -0.08, 0.08, U_V, comment, slot, i);
					
					OpenCalRelay (slot, i);
					ovi->SetVoltage( slot, i, 0.0, 0.0025, -0.0025, OVI_RANGE_5MA, (VI_RANGES) j, VI_HIBAND );
				}
			}
            IDmulti = IDmulti + 10;
		}
	} else {

		double	HPmeasured1, HPmeasured2, maxRange,
				offset = 0.0,
				gain = 1.0;
		Plot2D FrcCal(2);

        tester->DLogTestTitle("VI16 Force Voltage Calibration");

        IDmulti = -1;

		for (int j = OVI_RANGE_16V ; j < VI_RANGE_0V ; j++)
		{
			if (ovi->IsRangeValid(slot, (VI_RANGES) j))
			{
				Set_Meter_Config((VI_RANGES) j);
    			for (UINT i = 1 ; i <= channels ; i++)
				{
					// Clear calibration values;
					maxRange = ovi->RangeMaximum((VI_RANGES) j);
					sprintf(comment,"%s", g_OviLoadString[j]);
        			ConnectVCalRelayToMeter (slot, i);
        			ovi->SetVoltage  (slot, i, 0.0, 0.001, -0.001, OVI_RANGE_5MA, (VI_RANGES) j, VI_HIBAND);
					ovi->WaitmSec(10); // Settling time for SetVoltage
					g_dcv_meter->make_meter_measurement(HPmeasured1);
        			offset = HPmeasured1;

        			ovi->SetVoltage  (slot, i, maxRange, 0.001, -0.001, OVI_RANGE_5MA, (VI_RANGES) j, VI_HIBAND);
					ovi->WaitmSec(10);
					g_dcv_meter->make_meter_measurement(HPmeasured1);

        			ovi->SetVoltage  (slot, i, -maxRange, 0.001, -0.001, OVI_RANGE_5MA, (VI_RANGES) j, VI_HIBAND);
					ovi->WaitmSec(10);
					g_dcv_meter->make_meter_measurement(HPmeasured2);
					gain = CalculateGain (maxRange * 2, HPmeasured1 - HPmeasured2);

					//Set Calibration values.
					ovi->SetForceGain  (slot, i, (VI_RANGES) j, gain);
					ovi->SetForceOffset(slot, i, (VI_RANGES) j, offset);
					OpenCalRelay (slot, i);

                    if (i==1) IDmulti = IDmulti + 2;
        			Fpass &= tester->DLog (abs(VI16CAL_AUTONUM)*IDmulti,"Force Voltage Gain", gain, 0.9, 1.1,U_V, comment, slot, i);
        			Fpass &= tester->DLog (VI16CAL_AUTONUM,"Force Voltage Offset", offset, -0.08, 0.08,U_V, comment, slot, i);

					// SPR 127081 begin
    				// Originally the full range checking  was available only when the
					// FactoryTestMode was enabled. It is all time required now.
					if (1)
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

						Fpass &= tester->DLog (abs(VI16CAL_AUTONUM) * (10 + IDmulti),"DAC value for range maximum", dac_count, 0, 65535, U_NULL, g_OviLoadString[j], slot, i);

						// For -(max_voltage_for_the_range)
						set_val   = (-Umax_rng - offset) * gain;
						count     = (int)(set_val / resolution);
						dac_count = count + 32768;

						Fpass &= tester->DLog (VI16CAL_AUTONUM,"DAC value for range minimum", dac_count, 0, 65535, U_NULL, g_OviLoadString[j], slot, i);
					}
					// SPR 127081 end

        			ovi->SetVoltage  (slot, i, 0.0, 0.0025, -0.0025, OVI_RANGE_5MA, (VI_RANGES) j, VI_HIBAND);

					FrcCal[0].x = -16.0;
					FrcCal[0].y = gain * (FrcCal[0].x - offset);

					FrcCal[1].x = 16.0;
					FrcCal[1].y = gain * (FrcCal[1].x - offset);

					ovi->AssignUForceCalPoints( slot, i, (VI_RANGES)j, FrcCal );
        		}
			}
		}
	}

	g_passFlag &= Fpass;
	return Fpass ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE CalMeasureVoltage (UINT slot)
{
	BOOL Mpass = TRUE;
	char comment[512], msg[128];
	unsigned int channels = ovi->ChannelCount(slot);
	VI_CAL_MODE mode;
    int IDmulti = -8;

	ovi->GetVCalMode( slot, mode );

	if ( mode == VI_V_HI_ACCURACY )
	{
		DoubleArr cp;
		unsigned int NumMeas = tester->GetModeVarInt( "VI_CAL_NUM_MEAS" );

		if ( !NumMeas )
			NumMeas = 1;

		ovi->GetVCalPnts( slot, cp );
		Plot2D MsrCal( cp.size() );
		
		std::sort( cp.begin(), cp.end(), AbsLessThan );

        tester->DLogTestTitle("VI16 High Accuracy Measure Voltage Calibration");

        for ( int j = OVI_RANGE_16V;  j < VI_RANGE_0V;  j++ )
		{
			if ( ovi->IsMVRangeValid(slot, (VI_RANGES)j) )
			{
				double	Umax_rng = ovi->MVRangeMaximum( (VI_RANGES)j ),
						dU = 0.06*Umax_rng,	// hardware tolerance is 6% of range or better
						Umax_cal = fabs( cp[0] );

				if ( Umax_cal < fabs(cp[cp.size()-1]) )
					Umax_cal = fabs( cp[cp.size()-1] );

				double rng_factor = Umax_rng/Umax_cal;

				VI_RANGES setRange = (VI_RANGES)j;
				if (setRange == VI_RANGE_8V)
					setRange =  VI_RANGE_16V;
				if (setRange == VI_RANGE_2V)
					setRange =  VI_RANGE_4V;

				for (unsigned int i = 1;  i <= channels;  i++ )
				{
					double  MSumX = 0.0,
							MSumXX = 0.0,
							MSumY = 0.0,
							MSumXY = 0.0;
					
					// Calibration relays and HP.
					ovi->SetCurrentRange(slot, i, VI_RANGE_5MA, (VI_RANGES) j);
					sprintf(comment,"%s", g_OviLoadString[j]);
					ConnectVCalRelayToMeter( slot, i );

                    if (i==1) IDmulti = IDmulti + 9;

					for ( unsigned int k = 0;  k < cp.size();  k++ )
					{
						double Uforce = cp[k] * rng_factor;

						ovi->SetVoltage( slot, i, Uforce, 0.0025, -0.0025, VI_RANGE_5MA, setRange, VI_HIBAND );
						WaitmSec(5);
						MsrCal[k].y = g_dcv_meter->MeasureAverageVoltageDCSafe( NumMeas, fabs(Uforce) + dU );
						MsrCal[k].x = ovi->MeasureAverageVoltage( slot, i, NumMeas );

						MSumX += MsrCal[k].y;
						MSumXX += MsrCal[k].y * MsrCal[k].y;
						MSumY += MsrCal[k].x;
						MSumXY += MsrCal[k].y * MsrCal[k].x;

                        sprintf( msg, "Uforced(% 0f) - Umeasured(% 0f)", MsrCal[k].y, MsrCal[k].x );
						Mpass &= tester->DLog(abs(VI16CAL_AUTONUM)*(IDmulti+k), msg, MsrCal[k].y - MsrCal[k].x, -dU, dU, U_V, comment, slot, i);
					}

					std::sort( MsrCal.begin(), MsrCal.end() );
					ovi->AssignUMeasureCalPoints( slot, i, (VI_RANGES)j, MsrCal );

					double	Mgain = ( cp.size()*MSumXX - MSumX*MSumX ) / ( cp.size()*MSumXY - MSumX*MSumY ),
							Moffset = ( MSumXX*MSumY - MSumX*MSumXY ) / ( cp.size()*MSumXX - MSumX*MSumX );
					
					ovi->SetMeasureGain  (slot, i, (VI_RANGES) j, Mgain);
					ovi->SetMeasureOffset(slot, i, (VI_RANGES) j, Moffset);
					
					Mpass &= tester->DLog (VI16CAL_AUTONUM,"Least Squares Measure Voltage Gain", Mgain, 0.9, 1.2, U_V, comment, slot, i);
					Mpass &= tester->DLog (VI16CAL_AUTONUM,"Least Squares Measure Voltage Offset", Moffset, -0.08, 0.08, U_V, comment, slot, i);
					
					OpenCalRelay( slot, i );
					ovi->SetVoltage( slot, i, 0.0, 0.0025, -0.0025, OVI_RANGE_5MA, setRange, VI_HIBAND );
				}
			}
		}
	} else {

		double	measured1, measured2, maxRange,
				HPmeasured1, HPmeasured2,
				offset = 0.0,
				gain = 1.0;
		Plot2D MsrCal( 2 );

        IDmulti = -1;

        tester->DLogTestTitle("VI16 Measure Voltage Calibration");

		for (int j = OVI_RANGE_16V ; j < VI_RANGE_0V ; j++)
		{
			if (ovi->IsMVRangeValid(slot, (VI_RANGES) j))
			{
				Set_Meter_Config((VI_RANGES) j);
    			for (UINT i = 1 ; i <= channels ; i++)
				{ 
					// Calibration relays and HP.
					ovi->SetCurrentRange(slot, i, VI_RANGE_5MA, (VI_RANGES) j);
					maxRange = ovi->MVRangeMaximum((VI_RANGES) j);
					sprintf(comment,"%s", g_OviLoadString[j]);
        			ConnectVCalRelayToMeter (slot, i);
					VI_RANGES setRange = (VI_RANGES) j;
					if (setRange == VI_RANGE_8V)
						setRange =  VI_RANGE_16V;
					if (setRange == VI_RANGE_2V)
						setRange =  VI_RANGE_4V;
        			/*  measure V */
        			ovi->SetVoltage  (slot, i, 0.0, 0.0025, -0.0025, VI_RANGE_5MA, setRange, VI_HIBAND);
					ovi->WaitmSec(10);
					g_dcv_meter->make_meter_measurement(HPmeasured1);
					measured1 = ovi->MeasureAverageVoltage( slot, i, 10, 7e-6);

        			offset = measured1 - HPmeasured1;
        			
        			ovi->SetVoltage  (slot, i, maxRange, 0.0025, -0.0025, VI_RANGE_5MA, setRange, VI_HIBAND);
					ovi->WaitmSec(10);
					g_dcv_meter->make_meter_measurement(HPmeasured1);
					measured1 = ovi->MeasureAverageVoltage( slot, i, 10, 7e-6);
        
        			ovi->SetVoltage  (slot, i, -maxRange, 0.0025, -0.0025, VI_RANGE_5MA, setRange, VI_HIBAND);
					ovi->WaitmSec(10);
					g_dcv_meter->make_meter_measurement(HPmeasured2);
					measured2 = ovi->MeasureAverageVoltage( slot, i, 10, 7e-6);
					gain = CalculateGain (HPmeasured1 - HPmeasured2, measured1 - measured2);
        
					ovi->SetMeasureGain  (slot, i, (VI_RANGES) j, gain);
					ovi->SetMeasureOffset(slot, i, (VI_RANGES) j, offset);
        
        			if (i==1) IDmulti = IDmulti + 2;
                    Mpass &= tester->DLog (abs(VI16CAL_AUTONUM)*IDmulti,"Measure Voltage Gain", gain, 0.9, 1.2,U_V, comment, slot, i);
        			Mpass &= tester->DLog (VI16CAL_AUTONUM,"Measure Voltage Offset", offset, -0.08, 0.08,U_V, comment, slot, i);
        		
					// SPR 127081 begin
    				// Originally the full range checking  was available only when the
					// FactoryTestMode was enabled. It is all time required now.
					if (1)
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
						double Umax_rng   = ovi->MVRangeMaximum( (VI_RANGES)j );
						double resolution = (Umax_rng * 2) / ((double)0xFFFF);  
						// for +(max_voltage_for_the range)
						double set_val    = (Umax_rng / gain) + offset;
						int    count      = (int)(set_val / resolution);

						// In order to make the checking condition simple,
						// (ADC count + 32768) will offset all the negative count
						int    chk_count  = count + 32768;

						Mpass &= tester->DLog (abs(VI16CAL_AUTONUM) * (10 + IDmulti),"ADC value for range maximum", chk_count, 1, 65534, U_NULL, g_OviLoadString[j], slot, i);

						// for +(min_voltage_for_the range)
						set_val   = (-Umax_rng / gain) + offset;
						count     = (int)(set_val / resolution);
						chk_count = count + 32768;

						Mpass &= tester->DLog (VI16CAL_AUTONUM,"ADC value for range minimum", chk_count, 1, 65534, U_NULL, g_OviLoadString[j], slot, i);
					}
					// SPR 127081 end

        			ovi->SetVoltage  (slot, i, 0.0, 0.0025, -0.0025, OVI_RANGE_5MA, setRange, VI_HIBAND);
					
					MsrCal[0].x = -16.0;
					MsrCal[0].y = gain * (MsrCal[0].x - offset);

					MsrCal[1].x = 16.0;
					MsrCal[1].y = gain * (MsrCal[1].x - offset);

					ovi->AssignUMeasureCalPoints( slot, i, (VI_RANGES)j, MsrCal );

					OpenCalRelay (slot, i);
				}
			}
		}
	}

	g_passFlag &= Mpass;
	return Mpass ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE CalForceCurrent (UINT slot)
{
	double HPmeasured1, HPmeasured2;
    double measured, maxRange;
	char comment[512];
	double gain5mA[VI16_PINS];
    int IDmulti = 1;
    
	BOOL passFlag = TRUE;
    double offset = 0.0;
    double gain = 1.0;
	double ilim;
	int measurePin = 0;
    unsigned int channels = ovi->ChannelCount(slot);
    tester->DLogTestTitle("VI16 Force Current Calibration");

	for (int j = OVI_RANGE_1A ; j < VI_RANGE_MAX ; j++)
    {
        maxRange = ovi->RangeMaximum((VI_RANGES) j);
    	if (j == OVI_RANGE_1A)
    	    maxRange /= 2;
        if (ovi->IsRangeValid(slot, (VI_RANGES) j))
        {
            Set_Meter_Config((VI_RANGES) j);
        	for (unsigned int i = 1 ; i <= channels ; i++)
        	{
                sprintf(comment,"%s", g_OviLoadString[j]);
                if (j < OVI_RANGE_50UA)
                {
        			ConnectICalRelayToMeter (slot, i); 
    	            ovi->SetCurrent(slot, i, 0.0, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
                    ovi->WaitmSec(10);
                    // SPR164663:  additional delay on low current ranges.
                    if (j == VI_RANGE_5MA) {
                        ovi->WaitmSec(10);
                    }
                    else if (j == VI_RANGE_500UA) {
                        ovi->WaitmSec(20);
                    }
                    g_dcv_meter->make_meter_measurement(HPmeasured1);
                    offset = HPmeasured1;
          
                    ovi->SetCurrent(slot, i, maxRange, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
                    ovi->WaitmSec(10);
                    // SPR164663:  additional delay on low current ranges.
                    if (j == VI_RANGE_5MA) {
                        ovi->WaitmSec(10);
                    }
                    else if (j == VI_RANGE_500UA) {
                        ovi->WaitmSec(20);
                    }
                    g_dcv_meter->make_meter_measurement(HPmeasured1);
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
                if (j >= OVI_RANGE_50UA) {
		    // 50uA and 5uA gains are based on the 5mA measurements.  However, this must be adjusted by the
		    // Ratio of the current sense resisters. SPR: 115076, Brian Hunter
                    gain = gain5mA[i - 1] * VI_CHAN_LOW_I_GAIN_ADJ;
// BJH printf ("CalForceCurrent Gain: %g, Mod Gain: %g, Factor: %g \n", gain5mA[i - 1], gain, VI_CHAN_LOW_I_GAIN_ADJ);
		}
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
    			case OVI_RANGE_1A:    ilim = 20e-3;  break;
    			case OVI_RANGE_50MA:  ilim = 1e-3;   break;
    			case OVI_RANGE_5MA:   ilim = 100e-6; break;
    			case OVI_RANGE_500UA: ilim = 10e-6;  break;
    			case OVI_RANGE_50UA:  ilim = 1e-6;   break;
    			case OVI_RANGE_5UA:   ilim = 0.1e-6; break;
    	           default:   ilim = 0.1;    break;
    			}
    
    		    passFlag &= tester->DLog (abs(VI16CAL_AUTONUM)*IDmulti,"Force Current Gain", gain, 0.9, 1.1,U_A, comment, slot, i);
    		    passFlag &= tester->DLog (VI16CAL_AUTONUM,"Force Current Offset", offset, -ilim, ilim,U_A, comment, slot, i);

				// SPR 127081 begin
    			// Originally the full range checking  was available only when the
				// FactoryTestMode was enabled. It is all time required now.
				if (1)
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

					passFlag &= tester->DLog (abs(VI16CAL_AUTONUM) * (20 + IDmulti),"DAC value for range maximum", dac_count, 0, 65535, U_NULL, g_OviLoadString[j], slot, i);

					set_val   = (-maxRange - offset) * gain;
					count     = (int)(set_val / resolution);
					dac_count = count + 32768;

					passFlag &= tester->DLog (VI16CAL_AUTONUM,"DAC value for range minimum", dac_count, 0, 65535, U_NULL, g_OviLoadString[j], slot, i);
				}
				// SPR 127081 end

    	        OpenCalRelay (slot, i);
				WaitmSec( 1);
				ovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (VI_RANGES) j, VI_RANGE_AUTO, VI_HIBAND);
				WaitmSec( 1);
    		}
		} // End if (ovi->IsRangeValid(slot, (VI_RANGES) j))
        IDmulti = IDmulti + 2;
    }
		
	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}


CCV_STATE CalMeasureCurrent (UINT slot)
{
	double measured1, measured2;
	double HPmeasured1, HPmeasured2;
	char comment[512];
	int averageSet;
	double gain5mA[VI16_PINS];
    int IDmulti = 1;

	//initalize gain5mA
	for(int i = 0 ; i < VI16_PINS ; ++i)
		gain5mA[i] = 0.0;
	
	BOOL passFlag = TRUE;
    double offset = 0.0;
    double gain = 1.0;
	double ilim;
    unsigned int channels = ovi->ChannelCount(slot);
    tester->DLogTestTitle("VI16 Measure Current Calibration");

	for (int j = OVI_RANGE_1A ; j < VI_RANGE_MAX ; j++)
    {
		averageSet = 100; 
		if (j == VI_RANGE_1A)
			averageSet = 2;
        if (ovi->IsRangeValid(slot, (VI_RANGES) j))
		{
			Set_Meter_Config((VI_RANGES) j);
        	for (unsigned int i = 1 ; i <= channels ; i++)
            { 
                sprintf(comment,"%s", g_OviLoadString[j]);
                double maxRange = ovi->RangeMaximum((VI_RANGES) j);
                ovi->SetCurrent(slot, i, 0.0, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
                // SPR 164663:  measure offset for 500UA, 50uA, and 5uA ranges
                // with calbus relay open and ADC only (no meter).
                ConnectICalRelayToMeter (slot, i);
                if (j < OVI_RANGE_500UA)
                {
                    ovi->WaitmSec(10);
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
                    // Measure zero current with relay open:  the channel
                    // measures itself.
            		// WaitmSec(50);
            		ovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (VI_RANGES) j, VI_RANGE_AUTO, VI_HIBAND);
                    OpenCalRelay (slot, i);
            		WaitmSec(20);
                    averageSet = 300;
    				measured1 = ovi->MeasureAverageCurrent(slot, i, averageSet, SAMPLE_PERIOD_MINIMUM * 10);
    	        	//offset = - measured1;
    				offset = measured1;   // Bob
                    ConnectICalRelayToMeter (slot, i); 
                    WaitmSec(2);
                }
                averageSet = 100;
    	
                {   // Gain for ranges that can use the meter.
                    ovi->SetCurrent(slot, i, maxRange, 3.2, -3.2, (VI_RANGES) j, VI_RANGE_16V, VI_HIBAND);
					ovi->WaitmSec(10);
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
                if (j >= OVI_RANGE_50UA) {
		    // 50uA and 5uA gains are based on the 5mA measurements.  However, this must be adjusted by the
		    // Ratio of the current sense resisters. SPR: 115076, Brian Hunter
                    gain = gain5mA[i - 1] / VI_CHAN_LOW_I_GAIN_ADJ;
// BJH printf ("CalMeasureCurrent Gain: %g, Mod Gain: %g, Factor: %g \n", gain5mA[i - 1], gain, VI_CHAN_LOW_I_GAIN_ADJ);
		}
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
    		    passFlag &= tester->DLog (abs(VI16CAL_AUTONUM)*IDmulti,"Measure Current Gain", gain, 0.9, 1.2,U_A, comment, slot, i);
       		    passFlag &= tester->DLog (VI16CAL_AUTONUM,"Measure Current Offset", offset, -ilim, ilim,U_A, comment, slot, i);

				// SPR 127081 begin
    			// Originally the full range checking  was available only when the
				// FactoryTestMode was enabled. It is all time required now.
				if (1)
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
					passFlag &= tester->DLog (abs(VI16CAL_AUTONUM) * (20 + IDmulti),"ADC value for range maximum", chk_count, 1, 65534, U_NULL, g_OviLoadString[j], slot, i);

					// For -(max_current_for_the_range)
					set_val   = (maxRange / gain)  - offset;
					count     = (int)(set_val / resolution);
					chk_count = 32768 - count;

					passFlag &= tester->DLog (VI16CAL_AUTONUM,"ADC value for range minimum", chk_count, 1, 65534, U_NULL, g_OviLoadString[j], slot, i);
				}
				// SPR 127081 end

    			OpenCalRelay (slot, i);
				WaitmSec(1);
				ovi->SetVoltage(slot, i, 0.0, 500e-6, -500e-6, VI_RANGE_500UA, VI_RANGE_AUTO, VI_LOBAND);
            }
		}
        IDmulti = IDmulti + 2;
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

bool InitializeCal (UINT slot)
{
	if ( !g_loadboard_and_power_ok) {
		return false;
	}

	g_passFlag = true;
	StiFlashHeader	eeprom; 

	ovi->BoardInit( slot);
	ovi->GateOn(slot);
	while (InitializeMeter() != 1)
	{
        if (! tester->IsEmulating() && g_meterInitialized != 1)
        {
    		const char* msgDVMNotFound ="Digital Volt Meter not found on GPIB.\nCalibration cannot continue until the DVM is attached to GPIB.\nAttach DVM to continue.";
	    	const char* msgDVMFrontTerminals = "DVM Front Terminals Connected.\nCalibration cannot continue until rear terminals are connected.\nConnect rear terminals to continue.";
            int prompt = PBR_OK;
    		if (g_meterInitialized == -1) 
	    		prompt = tester->PromptBox(msgDVMFrontTerminals,PB_OKCANCEL);
		    else
			    prompt = tester->PromptBox(msgDVMNotFound,PB_OKCANCEL);
            if (prompt == PBR_CANCEL)
                return false;
        }
	}

    tester->SetBin(1);
    tester->DisqualifyBin(1);

	ovi->ReadEEPromHeader(slot,eeprom);
    if (ovi->IsVi16(slot))
        LbLogHeader(slot, "VI16", eeprom);
	else
        LbLogHeader(slot, "OVI", eeprom);
    ovi->ConnectLocalGroundSense(slot, VI_RELAY_CLOSE);

    StiViBoard* viBoard = (StiViBoard*) ovi->GetBoard(slot);
    if (viBoard)
		viBoard->SetCalibrated(CCV_NOT_RUN);
	InitCalMode( slot );

    return g_passFlag;
}

CCV_STATE CleanupCal (UINT slot)
{
    ovi->ConnectLocalGroundSense(slot, VI_RELAY_OPEN);
	ovi->GateOff(slot);
	ovi->BoardInit( slot);
	CCV_STATE calStatus = CCV_FAILED;
    if (g_passFlag) {
		calStatus = CCV_PASSED;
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
