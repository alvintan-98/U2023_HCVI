/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "RFT6100.h"


#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

	short log_amp_ovi_number;
	short log_amp_ovi_channel;
	short log_amp_ovi_slot;
	float crest_factor;
	float IF_gain_delta[4],IF_gain_data[2];
	BOOL measure_if_gain_response;
	// Search Engine variables
	BOOL SearchDone = false;
	int SearchIterations,TransferFunctionSign,ThisSearch,ThisIteration;

	double SearchTarget,SearchTolerance,SearchSlope;
	float SearchStep,MaxForceValue,MinForceValue,MaxMeasureValue,MinMeasureValue,LastMeasureValues[2];
	float ForceValues[MAX_ITERATIONS],MeasureValues[MAX_ITERATIONS][2];
	float LastValidForceValues[5][MAX_TARGETS];
	int iterationsPerSearch[5][MAX_TARGETS];
	// Log detector calibration values
	// These arrays are used to perform a linear best fit to the last three measured values of the search for the calibration of the log amp
	double AT_A[2][2],AT_Y[2],det_AT_A,det_slope_matrix,det_intercept_matrix;
	double cdma_volt_per_db[3][2][MAX_TARGETS];  // 1 = PCSA, 2 = PCSB, 3 = CELL (collumn one is slope, collumn 2 is intercept)
	double wcdma_volt_per_db[3][2][MAX_TARGETS];
	double cw_volt_per_db[3][2];
	BOOL servo_using_log_amp;
	BOOL log_amp_calibrated_cell,log_amp_calibrated_pcs_a,log_amp_calibrated_pcs_b,log_amp_calibrated_wcdma;
	BOOL log_amp_calibrated_cw;
	// Qbox Globals        
	short QBOX_dutsite_port,QBOX_mode;
	short QBOX_path;
	float  window_rfp[16384];


	
void Search_Setup(int SearchType, float MaxForce, float MinForce, double Target, double Tolerance, int MaxIterations, int TFsign, float SearchSeed)
{
// This procedure sets up the necessary Qbox environment page variables to perform a search function


	ArraySet(ForceValues,MAX_ITERATIONS, 0.0);
	ArraySet(MeasureValues[0],MAX_ITERATIONS*2,0.0);
	SearchDone = false;
	SearchIterations = MaxIterations;
	SearchTarget = Target;
	SearchTolerance = Tolerance;
	TransferFunctionSign = TFsign;
	ThisSearch = SearchType;
	ThisIteration = 1;

	MaxForceValue = MaxForce;
	MinForceValue = MinForce;

	if( ThisSearch == LINEAR_SEARCH)
	{
		if(TransferFunctionSign > 0)
		{
			ForceValues[ThisIteration] = MinForce;
			ForceValues[SearchIterations] = MaxForce;
		}
		else
        {
			ForceValues[ThisIteration] = MaxForce;
			ForceValues[SearchIterations] = MinForce;
		}
		SearchStep = (ForceValues[SearchIterations] - ForceValues[ThisIteration])/float(SearchIterations);
	}
	else if( ThisSearch == BINARY_SEARCH)
	{
		
		if( (SearchSeed >= MinForce) && ( SearchSeed <= MaxForce))
		{
			ForceValues[ThisIteration] = SearchSeed;    
		}
		else
        {
			if( TransferFunctionSign > 0)
			{
				ForceValues[ThisIteration] = MinForce;
			}
			else
            {
				ForceValues[ThisIteration] = MaxForce;
			}     
		}
	}
	else if( ThisSearch == SLOPE_SEARCH)
	{
		if ((SearchSeed >= MinForce) && (SearchSeed <= MaxForce))
		{
			ForceValues[ThisIteration] = SearchSeed;
		}
		else    
        {
			ForceValues[ThisIteration] = (MinForce+MaxForce)/2.0;
		}
    }
	else
	{
		TraceMessage("Error, the passed in value for SearchType does not correspond to a supported search engine.");
	}

}


void SearchEval(float MeasureData)
{
// This procedure evaluates the measured data point and evaluates it against the search criteria defined
// in SearchSetup. 
    int last_iteration;
    float slope;
    double eval_data;


	eval_data = abs(double(MeasureData)-SearchTarget);

	if( (eval_data <= SearchTolerance) || (ThisIteration + 1 > SearchIterations))
	{ 
	    SearchDone = true;
	}
	else
    {
		last_iteration = ThisIteration;
		ThisIteration = ThisIteration+1;
		if ( ThisSearch == LINEAR_SEARCH)
		{
			ForceValues[ThisIteration] = ForceValues[last_iteration] + SearchStep;   
		}
		else if (ThisSearch == BINARY_SEARCH)
		{
			if ( TransferFunctionSign > 0)
			{
				if (double(MeasureData) < SearchTarget)
				{
					MinForceValue = ForceValues[last_iteration];
					ForceValues[ThisIteration] = MinForceValue+(MaxForceValue - MinForceValue)/2.0;
				}
				else
                {
					MaxForceValue = ForceValues[last_iteration];
					ForceValues[ThisIteration] = MinForceValue+(MaxForceValue - MinForceValue)/2.0;
				}
			}
			else
            {
				if (double(MeasureData) < SearchTarget)
				{
					MaxForceValue = ForceValues[last_iteration];
					ForceValues[ThisIteration] = MinForceValue+(MaxForceValue - MinForceValue)/2.0;
				}
				else
                {
					MinForceValue = ForceValues[last_iteration];
					ForceValues[ThisIteration] = MinForceValue+(MaxForceValue - MinForceValue)/2.0;            
				}
			}

		}
		else if( ThisSearch == SLOPE_SEARCH)
		{
			if (last_iteration == 1) // use binary search to predict next force value
			{
				LastMeasureValues[2] = MeasureData;
				if (TransferFunctionSign > 0)
				{
					if (double(MeasureData) < SearchTarget)
					{
	                    ForceValues[ThisIteration] = (MaxForceValue + ForceValues[last_iteration])/2.0;
					}
					else
                    {
						ForceValues[ThisIteration] = (MinForceValue + ForceValues[last_iteration])/2.0;           
					}
				}
				else
				{
					if (double(MeasureData) < SearchTarget)
					{
						ForceValues[ThisIteration] = (MinForceValue + ForceValues[last_iteration])/2.0;
					}
					else
                    {
						ForceValues[ThisIteration] = (MaxForceValue + ForceValues[last_iteration])/2.0;           
					}
				}
			}
			else
            {
				LastMeasureValues[1] = LastMeasureValues[2];
				LastMeasureValues[2] = MeasureData;
				slope =  (MeasureData-LastMeasureValues[1]+1.0e-6)/(ForceValues[last_iteration]-ForceValues[last_iteration-1]+1.0e-6);
				ForceValues[ThisIteration] = ForceValues[last_iteration]+(float(SearchTarget)-MeasureData)/slope;
				if ((ForceValues[ThisIteration] > MaxForceValue) || ( ForceValues[ThisIteration] < MinForceValue))
				{
					ForceValues[ThisIteration] = ForceValues[1];// give it one more try    
				}
			}	
        
		}
	}
        
	if (MinForceValue == MaxForceValue)
	{            
        SearchDone = true;
        TraceMessage("Error, Search Failed. Endpoints converged on each other without achieving tolerance.");
	}            
}




void Qbox_Measure_Modulated_Power(QBOX_PORT dutsite_port, float pin, double carrier_freq,float * modulated_power,float *log_amp_voltage)
{
// This procedure performs modulated power measurements utilizing the Qbox and the DSP setup information
// in the QBOX module environment page. The calling procedure should put the device in the proper mode and utilize
// the constant names and port numbers from the QBOX module environment page.  The calling procedure should also 
// test the measured values against limits, datalog and bin device.

    BOOL log_amp_calibrated;
    float measure_array[CDMA_MOD_CARRIER_MEASURE_SIZE];  // maximum data array size of 512K points
    float i_data[CDMA_MOD_CARRIER_MEASURE_SIZE];  // maximum data array size of 512K points
    float q_data[CDMA_MOD_CARRIER_MEASURE_SIZE];  // maximum data array size of 512K points
    float pwr_fft_array[CDMA_MOD_CARRIER_MEASURE_SIZE/2+1]; 
    float complex_envelope_pwr,if_factor,pk_pwr,avg_pwr,pk,meas_crest_factor;
    double scale;
    float if_delta,dummy,extrema[4];
    int k;
    int wcdma_start_bin,wcdma_stop_bin;
    int start_envelope_bin,stop_envelope_bin;
    float   spectrum[(CDMA_MOD_CARRIER_MEASURE_SIZE/2)+1];
    short reg;
	float timer;
    int i;

	log_amp_calibrated = false;
	if_delta = IF_gain_delta[1];
	*log_amp_voltage = 0.0;
	if( servo_using_log_amp)
	{
		if( dutsite_port == CELL_PORT)
		{ 
			log_amp_calibrated = log_amp_calibrated_cell;
		}
		else if (dutsite_port == PCSA_PORT)
		{
			log_amp_calibrated = log_amp_calibrated_pcs_a;
		}
		else if (dutsite_port == PCSB_PORT)
		{
			if (carrier_freq == PCS_CARRIER_FREQ)
			{
				log_amp_calibrated = log_amp_calibrated_pcs_b;    
			}
			else
			{
				log_amp_calibrated = log_amp_calibrated_wcdma;
			}
		}
	}
	rf16->ConnectLogAmp(RF16_PORT8,RF16_LOG_AMP,RF16_ABUS1);
		// connect analog bus 1 to forcehcal so that any dc resource could measure log detector output
	rf16->WriteRegister(1,0x23,~0x410);
		// set up ovi to measure 
	vi->GateOff("LOGAMPOVI");
	vi->Disconnect("LOGAMPOVI");
    
	// now connect ovi channel to calbus on forcehcal channel thru the sba matrix
	rf16->WriteRegister(2,0x4a,~0x80);
	tester->WaitmSec(10);  


	if( carrier_freq == WCDMA_CARRIER_FREQ)  // perform IMT ACLR tests
	{
    // Using 25Ms/s digitizer requires a four pass measurement, and since adjacent channel power measurements are in
    // the same bandwidth as the complex envelope, the start and stop indices can be the same as the envelope.
    
		rf16->SetManualBandwidth(WCDMA_IF_FREQ,WCDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE,RF16_1MHZ_BPF,WCDMA_MOD_CARRIER_MEASURE_SIZE/4,WCDMA_MOD_CARRIER_MEASURE_SIZE);

		wcdma_start_bin =  floor((WCDMA_IF_FREQ - WCDMA_MODULATION_BW/2)/WCDMA_RES_BW);
		wcdma_stop_bin =  floor((WCDMA_IF_FREQ + WCDMA_MODULATION_BW/2)/WCDMA_RES_BW);
		if( !log_amp_calibrated || !servo_using_log_amp)
		{
			rf16->MeasureQBoxSetup(dutsite_port,QBOX_THRU,pin,carrier_freq,RF16_USER_BW);
			dig->Start("Dgtzr",0,WCDMA_MOD_CARRIER_MEASURE_SIZE);
			dig->ReadWaveform("Dgtzr",0,WCDMA_MOD_CARRIER_MEASURE_SIZE,measure_array);
		}
	    if(servo_using_log_amp)
		{
			if(!log_amp_calibrated)
			{
				*log_amp_voltage = vi->MeasureAverageVoltage("LOGAMPOVI",2500,8.33 us);
			}
			else
            {
				*log_amp_voltage = vi->MeasureAverageVoltage("LOGAMPOVI",2500,8.33 us);
			}            
		}
		if(! log_amp_calibrated || ! servo_using_log_amp)
		{
        
			complex_envelope_pwr = Sum(pwr_fft_array,start_envelope_bin,stop_envelope_bin)*20.0;

			*modulated_power = 10.0*log10(complex_envelope_pwr)+float(scale)+float(if_factor)+IF_gain_delta[4]-crest_factor;
		}
		else
        {
			*modulated_power = 0.0;
		}
    
	}
	else if(carrier_freq == PCS_CARRIER_FREQ)
	{  
		// CDMA and PCS adjacent channel measurements are acquired with a single acquisiton
	    rf16->SetManualBandwidth(CDMA_IF_FREQ,CDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE,RF16_5MHZLPF,CDMA_MOD_CARRIER_MEASURE_SIZE/8,CDMA_MOD_CARRIER_MEASURE_SIZE);

		start_envelope_bin =  floor((CDMA_IF_FREQ - CDMA_MODULATION_BW/2)/CDMA_RES_BW);
		stop_envelope_bin  =  floor((CDMA_IF_FREQ + CDMA_MODULATION_BW/2)/CDMA_RES_BW);
 
		rf16->MeasureQBoxSetup(dutsite_port,QBOX_THRU,pin,carrier_freq,RF16_USER_BW);
		if(!log_amp_calibrated || !servo_using_log_amp)
		{
			scale = rf16->GetQBoxMeasureCalFactor();
			if_factor = rf16->GetCalFactor(RF16_PORT8);
			tester->WaitmSec(10);
			dig->Start("Dgtzr",0,CDMA_MOD_CARRIER_MEASURE_SIZE);
			dig->ReadWaveform("Dgtzr",0,CDMA_MOD_CARRIER_MEASURE_SIZE,measure_array);
			Pwrfft (CDMA_MOD_CARRIER_MEASURE_SIZE, TRUE, measure_array ,pwr_fft_array);
		}

		if (servo_using_log_amp)
		{
			if(!log_amp_calibrated)
			{
				
				*log_amp_voltage = vi->MeasureAverageVoltage("LOGAMPOVI",2500,8.33 us);
			}
			else
            {
				*log_amp_voltage = vi->MeasureAverageVoltage("LOGAMPOVI",2500,8.33 us);
			}         
		}
		if (! log_amp_calibrated || !servo_using_log_amp)
		{
			complex_envelope_pwr = Sum(pwr_fft_array,start_envelope_bin,stop_envelope_bin)*20.0;
			*modulated_power = 10.0*log10(complex_envelope_pwr+1.0e-15)+float(scale)+float(if_factor)+if_delta-crest_factor;
		}
		else
        {
			*modulated_power = 0.0;
		}
    }   
	else if (carrier_freq == CELL_CARRIER_FREQ)
	{
	// CDMA and PCS adjacent channel measurements are acquired with a single acquisiton
	    rf16->SetManualBandwidth(CDMA_IF_FREQ,CDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE,RF16_5MHZLPF,CDMA_MOD_CARRIER_MEASURE_SIZE/8,CDMA_MOD_CARRIER_MEASURE_SIZE);

	    start_envelope_bin =  floor((CDMA_IF_FREQ - CDMA_MODULATION_BW/2)/CDMA_RES_BW);
	    stop_envelope_bin  =  floor((CDMA_IF_FREQ + CDMA_MODULATION_BW/2)/CDMA_RES_BW);
 
		rf16->MeasureQBoxSetup(dutsite_port,QBOX_THRU,pin,carrier_freq,RF16_USER_BW);
		if (!log_amp_calibrated || servo_using_log_amp)
		{
			scale = rf16->GetQBoxMeasureCalFactor();
			if_factor = rf16->GetCalFactor(RF16_PORT8);
			tester->WaitmSec(10);
			dig->Start("Dgtzr",0,CDMA_MOD_CARRIER_MEASURE_SIZE);
			dig->ReadWaveform("Dgtzr",0,CDMA_MOD_CARRIER_MEASURE_SIZE,measure_array);
			 Pwrfft (CDMA_MOD_CARRIER_MEASURE_SIZE, TRUE, measure_array ,pwr_fft_array);

		}

		if( servo_using_log_amp )
		{
			if (!log_amp_calibrated)
			{
				*log_amp_voltage = vi->MeasureAverageVoltage("LOGAMPOVI",2500,8.33 us);
			}
			else
            {
				*log_amp_voltage = vi->MeasureAverageVoltage("LOGAMPOVI",2500,8.33 us);
			}         
		}
	    if (!log_amp_calibrated || ! servo_using_log_amp)
		{
			complex_envelope_pwr = Sum(pwr_fft_array,start_envelope_bin,stop_envelope_bin)*20.0;
			*modulated_power = 10.0*log10(complex_envelope_pwr+1.0e-15)+float(scale)+float(if_factor)+if_delta-crest_factor;
		}
		else
        {
			*modulated_power = 0.0;
		}
	}  


    // now reset sba relays
	rf16->WriteRegister(1,0x23,~0x0);

    // and disconnect module support board from analog bus, etc
	rf16->DisconnectLogAmp(RF16_PORT8,RF16_LOG_AMP,RF16_ABUS1);

}



void Qbox_Measure_Adj_Channel_Power(QBOX_PORT dutsite_port, float pin,double carrier_freq,float *channel_power_dbc)
{
// This procedure performs adjacent channel power measurements utilizing the Qbox and the DSP setup information
// in the QBOX module environment page. The calling procedure should put the device in the proper mode and utilize
// the constant names and port numbers from the QBOX module environment page.  The calling procedure should also 
// test the measured values against limits, datalog and bin device.

const NUM_AVGS = 1;
const LOOP_RUNS = 50;
const SZ_16K    = 16384;

    short reg;
    float measure_array[HS_DIG_MEASURE_SIZE];  // maximum data array size of 512K points
    float pwr_fft_array[HS_DIG_MEASURE_SIZE/2+1]; 
    float complex_envelope_pwr,channel_power[4],result;
    int k;
    int wcdma_start_bin,wcdma_stop_bin;
    int start_envelope_bin,stop_envelope_bin;
    int start_ch1hi_bin,stop_ch1hi_bin;
    int start_ch1lo_bin,stop_ch1lo_bin;
    int start_ch2hi_bin,stop_ch2hi_bin;
    int start_ch2lo_bin,stop_ch2lo_bin;
    float   spectrum[(HS_DIG_MEASURE_SIZE/2)+1],marker[(HS_DIG_MEASURE_SIZE/2)+1];
    float hs_dig_array[HS_DIG_MEASURE_SIZE];
    float hs_dig_spectrum[HS_DIG_MEASURE_SIZE/2+1];
    float hs_dig_spectrum_log[HS_DIG_MEASURE_SIZE/2+1];
    int i;
    float   variation  [LOOP_RUNS][4];
    float   variation2 [4][LOOP_RUNS];
    float   dbg_val    [LOOP_RUNS];
    int loop;
    

   	rf16->SetManualBandwidth(ACPR_IF_FREQ,CDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE,RF16_10MHZLPF,CDMA_MOD_CARRIER_MEASURE_SIZE/4,CDMA_MOD_CARRIER_MEASURE_SIZE);
	// module support board if gain bits + connects high speed digitizer
    rf16->WriteRegister(101, 0x40,0x828);
 
    ArraySet(hs_dig_array,HS_DIG_MEASURE_SIZE,0.0);
    ArraySet(measure_array,HS_DIG_MEASURE_SIZE,0.0);
	
	dig->SetPClock("Dgtzr",0.0,DIG_PCLOCK_OFF);
    
	dighs->SetClock(SLOT6,DIGHS_CLKSEL_REF_DDS,HS_DIG_SAMPLE_RATE_CDMA);
//	set dighs chan 6 sample rate to HS_DIG_SAMPLE_RATE_CDMA 
	dighs->Connect(SLOT6,2,DIGHS_CONN_COAX,DIGHS_RANGE_NO_CHANGE,DIGHS_FILTER_32MHZ);
//    connect dighs chan 6 to coax
//    set dighs chan 6 to lpf mhz32

	if ( carrier_freq == WCDMA_CARRIER_FREQ)  // perform IMT ACLR tests
	{
    // Using 25Ms/s digitizer requires a four pass measurement, and since adjacent channel power measurements are in
    // the same bandwidth as the complex envelope, the start and stop indices can be the same as the envelope.
    
	   	rf16->SetManualBandwidth(WCDMA_IF_FREQ,WCDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE,RF16_10MHZLPF,WCDMA_MOD_CARRIER_MEASURE_SIZE/4,WCDMA_MOD_CARRIER_MEASURE_SIZE);

		wcdma_start_bin =  floor((WCDMA_IF_FREQ - WCDMA_MODULATION_BW/2)/WCDMA_RES_BW);
		wcdma_stop_bin =  floor((WCDMA_IF_FREQ + WCDMA_MODULATION_BW/2)/WCDMA_RES_BW);

		rf16->MeasureQBoxSetup(dutsite_port,QBOX_THRU,pin,carrier_freq,RF16_USER_BW);
		tester->WaitmSec(10);
		dig->Start("Dgtzr",0,WCDMA_MOD_CARRIER_MEASURE_SIZE);
		dig->ReadWaveform("Dgtzr",0,WCDMA_MOD_CARRIER_MEASURE_SIZE,measure_array);


//    pwr_fft_array = power_fft(measure_array[1:WCDMA_MOD_CARRIER_MEASURE_SIZE])
			Pwrfft (WCDMA_MOD_CARRIER_MEASURE_SIZE, TRUE, measure_array ,pwr_fft_array);

	    complex_envelope_pwr = Sum(pwr_fft_array,start_envelope_bin,stop_envelope_bin);
		for (k = 0; k < 4; k++)
		{
			if (k == 0)
			{
			   	rf16->SetManualBandwidth((WCDMA_IF_FREQ - WCDMA_OFFSET_2),WCDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE,RF16_10MHZLPF,WCDMA_MOD_CARRIER_MEASURE_SIZE/4,WCDMA_MOD_CARRIER_MEASURE_SIZE);
			}
			else if( k == 1)
			{
			   	rf16->SetManualBandwidth((WCDMA_IF_FREQ - WCDMA_OFFSET_1),WCDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE,RF16_10MHZLPF,WCDMA_MOD_CARRIER_MEASURE_SIZE/4,WCDMA_MOD_CARRIER_MEASURE_SIZE);
			}
			else if (k == 2)
			{
			   	rf16->SetManualBandwidth((WCDMA_IF_FREQ - WCDMA_OFFSET_1),WCDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE,RF16_10MHZLPF,WCDMA_MOD_CARRIER_MEASURE_SIZE/4,WCDMA_MOD_CARRIER_MEASURE_SIZE);
			}
			else
            {
			   	rf16->SetManualBandwidth((WCDMA_IF_FREQ - WCDMA_OFFSET_2),WCDMA_MOD_CARRIER_MEASURE_SAMPLE_RATE,RF16_10MHZLPF,WCDMA_MOD_CARRIER_MEASURE_SIZE/4,WCDMA_MOD_CARRIER_MEASURE_SIZE);
			}
        channel_power[k] = Sum(pwr_fft_array,start_envelope_bin,stop_envelope_bin);
        channel_power_dbc[k] = 10.0*log10(channel_power[k]/complex_envelope_pwr) ;
		}    

	}
	else if (carrier_freq == PCS_CARRIER_FREQ)
	{  
	// CDMA and PCS adjacent channel measurements are acquired with a single acquisiton
 
		if (dutsite_port == QBOX_PORT19)
		{ 
			rf16->MeasureQBoxSetup(dutsite_port,QBOX_PCS,pin,carrier_freq,RF16_USER_BW);
		// qbox push bits to select coupler path 
			rf16->WriteRegister(101, 0x1F, 0x79);
			if (pin > 0.5)
			{
//mrl				rf16->MeasureSetupPortIF(RF16_PORT16,PAD_AMP,0.0,carrier_freq,RF16_USER_BW,RF16_SCALAR);
//				set rf port 16 measure to scalar with resbwuser port mode thru if gain 0.0 frequency carrier_freq
			}
			else
			{
//mrl				rf16->MeasureSetupPortIF(RF16_PORT16,AMP_THRU,0.0,carrier_freq,RF16_USER_BW,RF16_SCALAR);
//				set rf port 16 measure to scalar with resbwuser port mode low gain if gain 0.0 frequency carrier_freq
			}
		}
		else if (dutsite_port == QBOX_PORT21)
		{
			rf16->MeasureQBoxSetup(dutsite_port,QBOX_PCS,pin,carrier_freq,RF16_USER_BW);
//			set rf qbox dutsite_port measure to pcs with resbwuser max level pin frequency carrier_freq 
			// qbox push bits to select coupler path 
			rf16->WriteRegister(101, 0x1F, 0x7a);
			if(pin > 0.5)
			{
//mrl				rf16->MeasureSetupPortIF(RF16_PORT16,PAD_AMP,0.0,carrier_freq,RF16_USER_BW,RF16_SCALAR);
//				set rf port 16 measure to scalar with resbwuser port mode thru if gain 0.0 frequency carrier_freq
			}
			else
			{
//mrl				rf16->MeasureSetupPortIF(RF16_PORT16,AMP_THRU,0.0,carrier_freq,RF16_USER_BW,RF16_SCALAR);
//				set rf port 16 measure to scalar with resbwuser port mode low gain if gain 0.0 frequency carrier_freq
			}
		}

		start_envelope_bin =  Round((ACPR_IF_FREQ - CDMA_MODULATION_BW/2)/CDMA_RES_BW_HS);
		stop_envelope_bin =  Round((ACPR_IF_FREQ + CDMA_MODULATION_BW/2)/CDMA_RES_BW_HS);

		start_ch1hi_bin = Round((ACPR_IF_FREQ+PCS_OFFSET_1 - CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);
		stop_ch1hi_bin  = Round((ACPR_IF_FREQ+PCS_OFFSET_1 + CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);

		start_ch1lo_bin = Round((ACPR_IF_FREQ-PCS_OFFSET_1 - CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);
		stop_ch1lo_bin  = Round((ACPR_IF_FREQ-PCS_OFFSET_1 + CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);

		start_ch2hi_bin = Round((ACPR_IF_FREQ+CELL_PCS_OFFSET_2 - CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);
		stop_ch2hi_bin  = Round((ACPR_IF_FREQ+CELL_PCS_OFFSET_2 + CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);

		start_ch2lo_bin = Round((ACPR_IF_FREQ-CELL_PCS_OFFSET_2 - CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);
		stop_ch2lo_bin  = Round((ACPR_IF_FREQ-CELL_PCS_OFFSET_2 + CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);

	}
	else if (carrier_freq == CELL_CARRIER_FREQ)
	{

		rf16->MeasureQBoxSetup(dutsite_port,QBOX_AMPS,pin,carrier_freq,RF16_USER_BW);

	// qbox push bits to select coupler path 
		rf16->WriteRegister(101, 0x1F, 0x74);
	 
		if (pin > 0.5) 
		{
//mrl			rf16->MeasureSetupPortIF(RF16_PORT16,PAD_AMP,0.0,carrier_freq,RF16_USER_BW,RF16_SCALAR);
//			set rf port 16 measure to scalar with resbwuser port mode thru if gain 6.0 frequency carrier_freq
		}
		else
		{
//mrl			rf16->MeasureSetupPortIF(RF16_PORT16,AMP_THRU,0.0,carrier_freq,RF16_USER_BW,RF16_SCALAR);
//			set rf port 16 measure to scalar with resbwuser port mode low gain if gain 0.0 frequency carrier_freq
		}
		start_envelope_bin =  Round((ACPR_IF_FREQ - CDMA_MODULATION_BW/2)/CDMA_RES_BW_HS);
		stop_envelope_bin =  Round((ACPR_IF_FREQ + CDMA_MODULATION_BW/2)/CDMA_RES_BW_HS);

		start_ch1hi_bin = Round((ACPR_IF_FREQ+CELL_OFFSET_1 - CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);
		stop_ch1hi_bin  = Round((ACPR_IF_FREQ+CELL_OFFSET_1 + CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);

	    start_ch1lo_bin = Round((ACPR_IF_FREQ-CELL_OFFSET_1 - CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);
		stop_ch1lo_bin  = Round((ACPR_IF_FREQ-CELL_OFFSET_1 + CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);

		start_ch2hi_bin = Round((ACPR_IF_FREQ+CELL_PCS_OFFSET_2 - CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);
		stop_ch2hi_bin  = Round((ACPR_IF_FREQ+CELL_PCS_OFFSET_2 + CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);

	    start_ch2lo_bin = Round((ACPR_IF_FREQ-CELL_PCS_OFFSET_2 - CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);
	    stop_ch2lo_bin  = Round((ACPR_IF_FREQ-CELL_PCS_OFFSET_2 + CDMA_OFFSET_BW/2)/CDMA_RES_BW_HS);

	}
    tester->WaitmSec(10); 
    ArrayZero(hs_dig_spectrum,HS_DIG_MEASURE_SIZE/2+1);

	for (loop = 0 ; loop < 1 ; loop++)
	{
		dighs->Start(SLOT6,2,0,HS_DIG_MEASURE_SIZE,DIGHS_TRIGGER_CPU,FALSE);
		dighs->ReadWaveform(SLOT6,2,0,HS_DIG_MEASURE_SIZE,hs_dig_array);
		//	measure dighs chan 6 for HS_DIG_MEASURE_SIZE points into hs_dig_array
		ArrayMultiply(HS_DIG_MEASURE_SIZE,hs_dig_array,window_rfp,hs_dig_array);
		Pwrfft (HS_DIG_MEASURE_SIZE, TRUE, hs_dig_array ,hs_dig_spectrum);

   

		complex_envelope_pwr = Sum(hs_dig_spectrum,start_envelope_bin,stop_envelope_bin);
		channel_power[0] = Sum(hs_dig_spectrum,start_ch2lo_bin,stop_ch2lo_bin);
		channel_power_dbc[0] = 10.0*log10(complex_envelope_pwr/channel_power[0])- CDMA_BW_NORMALIZATION;
		channel_power[1] = Sum(hs_dig_spectrum,start_ch1lo_bin,stop_ch1lo_bin);
		channel_power_dbc[1] = 10.0*log10(complex_envelope_pwr/channel_power[1])- CDMA_BW_NORMALIZATION;
		channel_power[2] = Sum(hs_dig_spectrum,start_ch1hi_bin,stop_ch1hi_bin);
		channel_power_dbc[2] = 10.0*log10(complex_envelope_pwr/channel_power[2])- CDMA_BW_NORMALIZATION;
		channel_power[3] = Sum(hs_dig_spectrum,start_ch2hi_bin,stop_ch2hi_bin);
		channel_power_dbc[3] = 10.0*log10(complex_envelope_pwr/channel_power[3])- CDMA_BW_NORMALIZATION ;
      
	//	if ((channel_power_dbc[3] >= 48.0) || ( channel_power_dbc[0] >= 48.0))
    //      break;
		
	} 
/*	 if ((channel_power_dbc[3] < 48.0) || (channel_power_dbc[0] < 48.0))
	 {
		         
        for (i = 0; i < LOOP_RUNS; i++)
		{
			complex_envelope_pwr = Sum(hs_dig_spectrum,start_envelope_bin,stop_envelope_bin);
			channel_power[0] = Sum(hs_dig_spectrum,start_ch2lo_bin,stop_ch2lo_bin);
			channel_power_dbc[0] = 10.0*log10(complex_envelope_pwr/channel_power[0])- CDMA_BW_NORMALIZATION;
			channel_power[1] = Sum(hs_dig_spectrum,start_ch1lo_bin,stop_ch1lo_bin);
			channel_power_dbc[1] = 10.0*log10(complex_envelope_pwr/channel_power[1])- CDMA_BW_NORMALIZATION;
			channel_power[2] = Sum(hs_dig_spectrum,start_ch1hi_bin,stop_ch1hi_bin);
			channel_power_dbc[2] = 10.0*log10(complex_envelope_pwr/channel_power[2])- CDMA_BW_NORMALIZATION;
			channel_power[3] = Sum(hs_dig_spectrum,start_ch2hi_bin,stop_ch2hi_bin);
			channel_power_dbc[3] = 10.0*log10(complex_envelope_pwr/channel_power[3])- CDMA_BW_NORMALIZATION ;
			variation [i][0]    = channel_power_dbc[0];
  			variation [i][1]    = channel_power_dbc[1];
  			variation [i][2]    = channel_power_dbc[2];
  			variation [i][3]    = channel_power_dbc[3];
            variation2 [0][i] = channel_power_dbc[0];
            variation2 [1][i] = channel_power_dbc[1];
            variation2 [2][i] = channel_power_dbc[2];
            variation2 [3][i] = channel_power_dbc[3];
            
            ArrayZero(hs_dig_spectrum,HS_DIG_MEASURE_SIZE/2+1);
            dighs->Start(SLOT6,2,0,HS_DIG_MEASURE_SIZE,DIGHS_TRIGGER_CPU,FALSE);
			dighs->ReadWaveform(SLOT6,2,0,HS_DIG_MEASURE_SIZE,hs_dig_array);
		//	measure dighs chan 6 for HS_DIG_MEASURE_SIZE points into hs_dig_array
			ArrayMultiply(HS_DIG_MEASURE_SIZE,hs_dig_array,window_rfp,hs_dig_array);
			Pwrfft (HS_DIG_MEASURE_SIZE, TRUE, hs_dig_array ,hs_dig_spectrum);
               
        }
        dbg_val[i] = variation2 [0][i];   
        dbg_val[i] = variation2 [1][i];   
        dbg_val[i] = variation2 [2][i];   
        dbg_val[i] = variation2 [3][i];   
        
	 }    
 */       
        
}



void Qbox_Measure_Rx_Channel_Noise(QBOX_PORT dutsite_port,double tx_carrier_freq,double rx_offset_freq,float * noise_pwr_dbm_per_hz)
{
// This procedure peforms an absolute measurement of noise power in a 1MHz bandwdith in the rx channel which
// is specified by the tx_carrier_freq and rx_offset_freq.  The calling procedure is responsible for device setup
// test to limits and data logging of measurement


    float measure_array[RX_NOISE_MEASURE_SIZE];  // maximum data array size of 512K points
    float pwr_fft_array[RX_NOISE_MEASURE_SIZE/2+1],spectrum[RX_NOISE_MEASURE_SIZE/2+1]; 
    float input_volts,noise_pwr_watts;
    double scale;
    float if_factor;
    int k;
    int start_bin,stop_bin;



// range port for noise_figure
	start_bin = floor(RX_NOISE_IF_FREQ/RX_NOISE_RES_BW) - ceil((RX_NOISE_MEASURE_BW/2)/RX_NOISE_RES_BW);
	stop_bin = floor(RX_NOISE_IF_FREQ/RX_NOISE_RES_BW) + ceil((RX_NOISE_MEASURE_BW/2)/RX_NOISE_RES_BW);

   	rf16->SetManualBandwidth(RX_NOISE_IF_FREQ,RX_NOISE_MEASURE_SAMPLE_RATE,RF16_2_5MHZLPF,RX_NOISE_MEASURE_SIZE/4,RX_NOISE_MEASURE_SIZE);
	rf16->SetPortAttenuation(RF16_PORT8,RF16_NO_ATTEN,RF16_AMP_OFF);
	rf16->ConnectSource(RF16_SOURCE_OFF,RF16_PORT8);


	if ( tx_carrier_freq == WCDMA_CARRIER_FREQ)
	{  // perform IMT Rx noise test
  		rf16->MeasureQBoxSetup(dutsite_port,QBOX_IMT,-60.0,tx_carrier_freq,RF16_USER_BW);
	}
	else if( tx_carrier_freq == PCS_CARRIER_FREQ)
	{
  		rf16->MeasureQBoxSetup(dutsite_port,QBOX_PCS,-60.0,tx_carrier_freq,RF16_USER_BW);
    }
	else  // measurement is in the cell band (FM or CDMA) 
	{
  		rf16->MeasureQBoxSetup(dutsite_port,QBOX_AMPS,-60.0,tx_carrier_freq,RF16_USER_BW);
	}

	scale = rf16->GetQBoxMeasureCalFactor();
	if_factor = rf16->GetCalFactor(RF16_PORT8);

	dig->Start("Dgtzr",0,RX_NOISE_MEASURE_SIZE);
	dig->ReadWaveform("Dgtzr",0,RX_NOISE_MEASURE_SIZE,measure_array);
	Pwrfft (RX_NOISE_MEASURE_SIZE, TRUE, measure_array ,pwr_fft_array);

	noise_pwr_watts = Sum(pwr_fft_array,start_bin,stop_bin)*10.0;  // ((volts rms)^2/50.0)/1mW
	*noise_pwr_dbm_per_hz = 10.0*log10(noise_pwr_watts) - 10.0*log10(RX_NOISE_MEASURE_BW)+float(scale)+float(if_factor) - 3.0 dB; //single sideband
	if( false)
	{
		for( k = 1 ; k < RX_NOISE_MEASURE_SIZE/2+1; k++)
		{
				spectrum[k] = 10.0*log10((pwr_fft_array[k])*10.0+1.0e-15)+float(scale)+if_factor;
		}
		spectrum[0] = spectrum[1];
	}
  
}