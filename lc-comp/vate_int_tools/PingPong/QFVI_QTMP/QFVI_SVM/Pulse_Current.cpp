//==============================================================================
// Pulse_Current.cpp (User function)
//
//	void Pulse_Current_user_init(test_function& func)
//	void Pulse_Current(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Pulse_Current.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Pulse_Current_user_init(test_function& func)
{
	Pulse_Current_params *ours;
	ours = (Pulse_Current_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Pulse_Current(test_function& func)
{
	// The two lines below must be the first two in the function.
	Pulse_Current_params *ours;
	ours = (Pulse_Current_params *)func.params;

////////////////////////////Pulse_Current////////////////////////////////
//Pulsed/Continuous QFVI Forced Current for 5A, 3A, 1.5A, and 750mA

    int i, m, s, index, counter = 0, Qfvi_ch, Qfvi_ch_connect;
	int NumSamples = 100;
	double SampleRate = 8.0e-6;	
	double bandwidth = 80e3;
	double ForceCurrent = 0.0;
	double VMaxClamp = 0.0;
	double PulseTime = 0.0;
	double HardWait = 0.0;
	double Rload;
	double LatencyTime = 80e-6, LatencySamples;
	double val;
    double POSITIVE_TRIP_POINT; //Current Level to stop time count
    double NEGATIVE_TRIP_POINT;
    double TripScaler = 0.75;
	QFVI_CHANNEL_e ch;
	double credit = 0;
	double offtime = 80e-3;
	char name[256];
	char t_name[256];
	char PlotTName_Pos[64], PlotSTName_Pos[32];
	char PlotTName_Neg[64], PlotSTName_Neg[32];
	boolean Test_5A = true, Test_3A = true, Test_1p5A = true, Test_p75A = true, Test_RCR = false, StoreResults = false;

	#define NUM_Seqs 4
	#define NUM_Test_Chans 4
	#define Num_Tests 76
    #define RELAY_WAIT 4e-3 //2e-3//PY
	#define NumAvgSamples 40 // 50
	#define LLcurrent_pos_25v 2.5 //A
	#define ULcurrent_pos_25v 5.1
	#define LLcurrent_neg_25v -5.1
	#define ULcurrent_neg_25v -2.5
	#define LLcurrent_pos 4.9 //A
	#define ULcurrent_pos 5.1
	#define LLcurrent_neg -5.1
	#define ULcurrent_neg -4.9

	#define LLtime_500us 484e-6 //Sec.
	#define ULtime_500us 550e-6 // 524e-6
	#define LLtime_3p4ms 2.9e-3
	#define ULtime_3p4ms 3.9e-3
	#define LLtime_7ms 6.5e-3
	#define ULtime_7ms 7.5e-3
	#define LLtime_8p8ms 8.3e-3
	#define ULtime_8p8ms 9.3e-3
	#define LLtime_14ms 13.0e-3
	#define ULtime_14ms 15.0e-3
	#define LLtime_20ms 19.0e-3
	#define ULtime_20ms 21.0e-3
	#define LLtime_26ms 25.0e-3
	#define ULtime_26ms 27.0e-3
	#define LLtime_34ms 33.0e-3
	#define ULtime_34ms 35.0e-3
	#define LLtime_39ms 38.0e-3
	#define ULtime_39ms 40.0e-3
	#define LLtime_80ms 79.0e-3
	#define ULtime_80ms 81.0e-3
	#define LLtime_155ms 153.0e-3
	#define ULtime_155ms 157.0e-3
	#define LLtime_200ms 196.0e-3 //199.0e-3
	#define ULtime_200ms 201.0e-3


	#define MAX_ARRAY 3760
    #define NUM_SAMPLE_500US 63
	#define NUM_SAMPLE_3P4MS 425
	#define NUM_SAMPLE_7MS 875
	#define NUM_SAMPLE_8P8MS 1100
	#define NUM_SAMPLE_14MS 1750
	#define NUM_SAMPLE_20MS 2500
    #define NUM_SAMPLE_26MS 3250
    #define NUM_SAMPLE_34MS 3750

	#define NUM_SAMPLE_155MS 3750 //30ms of samples + 125ms of hardcoded wait
    
    #define HARD_WAIT_125MS 125e-3
    

    //dlog_text("Pulse/Continuous Test")
	hw.CBITS->initialize(alias.CBITS_23);
	//hw.QFVI->initialize(alias.QFVI_F3_L14);
	hw.vi->disable_alarm_checking();
	LatencySamples = LatencyTime / SampleRate;

	for(m = 1; m <= NUM_Test_Chans; m++)
	{
		//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, (1 << (m-1)), SampleRate);
		tm_start = UF.Timer.GetTimeMarker(0);	// Start Timer		
        if (m == 1)
		{
			ch = QFVI_CH_1;
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
		    Qfvi_ch = pin.QFVI_CH1_HF;
			Qfvi_ch_connect  = pin_group.QFVI_CHAN1;	//Qfvi_ch
            hw.relay->close(pin.CBIT20);				//Connect QFVI Chan to Res Bus
            index = ((m-1)* Num_Tests) + 1;
		}
        else if (m == 2)
		{
			ch = QFVI_CH_2;
 			Qfvi_ch = pin.QFVI_CH2_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN2;
            hw.relay->close(pin.CBIT21);
            index = ((m-1)* Num_Tests) + 1;
		}
        else if (m == 3)
		{
			ch = QFVI_CH_3;
			Qfvi_ch = pin.QFVI_CH3_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN3;
            hw.relay->close(pin.CBIT22);
            index = ((m-1)* Num_Tests) + 1;
		}
        else
		{
			ch = QFVI_CH_4;
 			Qfvi_ch = pin.QFVI_CH4_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN4;
            hw.relay->close(pin.CBIT23);
            index = ((m-1)* Num_Tests) + 1;
		}
        		
        hw.vi->set_power_region(Qfvi_ch, -25, 25); //set qfvi Qfvi_ch rails to min -25V max 25V
 		hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate);
		hw.QFVI->enable_measure_filter(alias.QFVI_F3_L14,ch);
		hw.vi->set_bandwidth(Qfvi_ch, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz 

        hw.vi->connect(Qfvi_ch_connect); //connect qfvi Qfvi_ch remote 
		hw.vi->set_gate_off_mode(Qfvi_ch, VI_GATE_OFF_HIGH_Z);
		//hw.vi->set_gate_off_mode(Qfvi_ch, VI_GATE_OFF_LOW_Z);
		hw.vi->gate_off(Qfvi_ch);
		UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
        //hw.vi->force_i(Qfvi_ch, 0.0, 5, -25.0, 25.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 25v vmin -25v
		//hw.vi->set_bandwidth(Qfvi_ch, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz
		hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
        //set qfvi Qfvi_ch to fi 0.0A max r5a
		hw.vi->force_i(Qfvi_ch, 0.0, 5, -25.0, 25.0);//set qfvi Qfvi_ch vrange to r60v vclamps to vmax 25v vmin -25v
		msDouble Meas_curr_total_pos(Qfvi_ch);
		msDouble Meas_curr_total_neg(Qfvi_ch);
		msDouble Meas_curr_avg_pos(Qfvi_ch);
		msDouble Meas_curr_avg_neg(Qfvi_ch);
		msDouble Meas_curr_pos(Qfvi_ch, MAX_ARRAY);
		msDouble Meas_curr_pos_u(Qfvi_ch, MAX_ARRAY);
		msDouble Meas_curr_neg(Qfvi_ch, MAX_ARRAY);
		msDouble Meas_curr_neg_u(Qfvi_ch, MAX_ARRAY);
		msDouble Time_for_pulse(Qfvi_ch, MAX_ARRAY);
        msBool   status(Qfvi_ch);

// **************************************************************************************
//------------------------------  5A Balanced mode  -------------------------------------
// **************************************************************************************       
if (Test_5A)
{
		hw.relay->close(pin.CBIT31);
		ForceCurrent = 5.0;
		POSITIVE_TRIP_POINT = ForceCurrent * TripScaler;
		NEGATIVE_TRIP_POINT = -ForceCurrent * TripScaler;
		for(s = 1; s <= NUM_Seqs; s++)
		{ 
			Meas_curr_total_pos = 0.0;
			Meas_curr_total_neg = 0.0;
			counter = 0;
			if (s == 1)
			{
				//strcpy(PlotTName_Pos,"..\\Data_Files\\PulseCurrent\\PI_BPos_25V_");	// Used for Saving Captured Data to File
				//sprintf(PlotSTName_Pos, " %f FI_",ForceCurrent);
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_25V_");	// Used for Saving Captured Data to File
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_25V_");
				NumSamples = NUM_SAMPLE_20MS;
				HardWait = 0.0e-3;
				Rload = 5.;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_20ms, ULtime_20ms);					// Balanced Pos
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_20ms, ULtime_20ms);				// Balanced Neg
				SetSubtestLimitMinMaxDouble(index+2, 1, 1, LLcurrent_pos_25v, ULcurrent_pos_25v);	// Balanced Pos
				SetSubtestLimitMinMaxDouble(index+3, 1, 1, LLcurrent_neg_25v, ULcurrent_neg_25v);	// Balanced Neg
				//--25 V - 5 ohm
				hw.relay->close(pin.CBIT26); 
			}
			else if (s == 2)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_15V_");
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_15V_");
				NumSamples = NUM_SAMPLE_8P8MS;
				HardWait = 0.0e-3;
				Rload = 3.;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_8p8ms, ULtime_8p8ms);		// Balanced Pos
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_8p8ms, ULtime_8p8ms);		// Balanced Neg
				SetSubtestLimitMinMaxDouble(index+2, 1, 1, 4.5, ULcurrent_pos);	// Balanced Pos
				SetSubtestLimitMinMaxDouble(index+3, 1, 1, LLcurrent_neg,-4.5);	// Balanced Neg
				//SetSubtestLimitMinMaxDouble(index+2, 1, 1, LLcurrent_pos, ULcurrent_pos);	// Balanced Pos
				//SetSubtestLimitMinMaxDouble(index+3, 1, 1, LLcurrent_neg, ULcurrent_neg);	// Balanced Neg

				//--15 V - 3 ohm
				hw.relay->close(pin.CBIT27);
				hw.relay->close(pin.CBIT28);
			}
			else if (s == 3)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_10V_");
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_10V_");
				NumSamples = NUM_SAMPLE_8P8MS;
				HardWait = 0.0e-3;
				Rload = 2.;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_8p8ms, ULtime_8p8ms);		// Balanced Pos
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_8p8ms, ULtime_8p8ms);		// Balanced Neg
				SetSubtestLimitMinMaxDouble(index+2, 1, 1, 4.5, ULcurrent_pos);	// Balanced Pos
				SetSubtestLimitMinMaxDouble(index+3, 1, 1, LLcurrent_neg, -4.5);	// Balanced Neg
				//SetSubtestLimitMinMaxDouble(index+2, 1, 1, LLcurrent_pos, ULcurrent_pos);	// Balanced Pos
				//SetSubtestLimitMinMaxDouble(index+3, 1, 1, LLcurrent_neg, ULcurrent_neg);	// Balanced Neg
				//--10 V - 2.0 ohm
				hw.relay->close(pin.CBIT27);
			}
			else
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_5V_");
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_5V_");
				NumSamples = NUM_SAMPLE_500US;
				HardWait = 0.0e-3;
				Rload = 1.;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_500us, ULtime_500us);		// Balanced Pos
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_500us, ULtime_500us);		// Balanced Neg
				SetSubtestLimitMinMaxDouble(index+2, 1, 1, LLcurrent_pos, ULcurrent_pos);	// Balanced Pos
				SetSubtestLimitMinMaxDouble(index+3, 1, 1, LLcurrent_neg, ULcurrent_neg);	// Balanced Neg
				//--5 V - 1 ohm
				hw.relay->close(pin.CBIT28);      
			}
			PulseTime = (NumSamples * SampleRate) + HardWait;

			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
// Positive Current
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, 25, 25, ForceCurrent, 5, PulseTime); //, Rload);// setup pulse mode
			hw.vi->force_i(Qfvi_ch, ForceCurrent, 5, -25.0, 25.0); //setup current pulse //set qfvi Qfvi_ch to fi 1.5A max r5a
			hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status); // is enough credit and rails ready
			//UF.Timer.Delay(PulseTime * 2.); // Whats UP
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);	
			UF.Timer.Delay(0e-6); //wait for cx time Hard_coded_wait
			hw.vi->measure_current(Qfvi_ch, Meas_curr_pos, HardWait); // 200e-6 measure qfvi Qfvi_ch for Num_Samples samples every 8.0us
			hw.vi->gate_off(Qfvi_ch);	//set qfvi Qfvi_ch to fi 0.0A max r5a
			hw.vi->clear_alarm_status(Qfvi_ch);
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{
				Meas_curr_pos.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val < POSITIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait + (float(i-1) * (SampleRate)) + LatencyTime;	// + 200e-6
					break;
				}
			}               

			//Time_for_pulse_p = Read_pulse_on_curr_FIFO(Qfvi_ch, POSITIVE_TRIP_POINT, HARD_WAIT_125MS, Meas_curr_pos)
			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

// Negative Current
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, 25, 25, ForceCurrent, 5, PulseTime); //, Rload);// setup pulse mode
			hw.vi->force_i(Qfvi_ch, -ForceCurrent, 5, -25.0, 25.0); //setup current pulse //set qfvi Qfvi_ch to fi 1.5A max r5a
			hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status); // is enough credit and rails ready
			//UF.Timer.Delay(PulseTime * 2.); // Whats UP
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);	
			UF.Timer.Delay(0e-6); //wait for cx time Hard_coded_wait
			hw.vi->measure_current(Qfvi_ch, Meas_curr_neg, HardWait); //measure qfvi Qfvi_ch for Num_Samples samples every 8.0us

			hw.vi->gate_off(Qfvi_ch);	//set qfvi Qfvi_ch to fi 0.0A max r5a
			hw.vi->clear_alarm_status(Qfvi_ch);
			//Time_for_pulse_p = Read_pulse_on_curr_FIFO(Qfvi_ch, POSITIVE_TRIP_POINT, HARD_WAIT_125MS, Meas_curr_pos)
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{
				Meas_curr_neg.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val > NEGATIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait + (float(i-1) * (SampleRate)) + LatencyTime;
					break;
				}
			}               
			// Calculate Avg Current - Last 50 Samples
			for(i = NumSamples-20; i > NumSamples - NumAvgSamples-20; i--)
			{
				//Meas_curr_total_pos += Meas_curr_pos(1);
				Meas_curr_pos.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				Meas_curr_total_pos += val;
				Meas_curr_neg.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				Meas_curr_total_neg += val;
				counter +=1;
			}   
			Meas_curr_avg_pos = Meas_curr_total_pos / NumAvgSamples;
			Meas_curr_avg_neg = Meas_curr_total_neg / NumAvgSamples;

			// Routine for Saving Captured Data for Analysis
if (StoreResults)
{
			strcpy(PlotSTName_Pos,"5A_Chan");
			strcpy(PlotSTName_Neg,"5A_Chan");
			strcat(PlotTName_Pos, PlotSTName_Pos);
			strcat(PlotTName_Neg, PlotSTName_Neg);
			Meas_curr_pos.SaveToFile(PlotTName_Pos); // Is there a limit to the string size
			Meas_curr_neg.SaveToFile(PlotTName_Neg); // PlotTName
}
			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);
			smartDatalog(Meas_curr_avg_pos, POWER_UNIT, index++, Qfvi_ch);
			smartDatalog(Meas_curr_avg_neg, POWER_UNIT, index++, Qfvi_ch);

			hw.relay->open(pin.CBIT26);
			hw.relay->open(pin.CBIT27);
			hw.relay->open(pin.CBIT28);
		}

		//hw.relay->open(pin.CBIT31);
		hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
		UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
		
		UF.Timer.Delay(0.08); //wait(80ms) 
		//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
		//hw.vi->set_bandwidth(Qfvi_ch, 80e3); //set qfvi Qfvi_ch bandwidth to 80KHz
// **************************************************************************************
//---------------------------- 5.0A unipolar Positive mode-------------------------------
// **************************************************************************************
        hw.vi->set_power_region(Qfvi_ch, -1, 60); //set qfvi Qfvi_ch rails to min -1V max 60V
       	UF.Timer.Delay(0.015); //wait(15ms) -- took out trying to find timeout rail problem -- between 10ms-20ms
                               //wait for qfvi Qfvi_ch rails ready
		for(s = 1; s <= NUM_Seqs; s++)
		{ 
			if (s == 1)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_60V_");	// Used for Saving Captured Data to File
				NumSamples = NUM_SAMPLE_20MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_20ms, ULtime_20ms);
				//--60 V - 12 ohm 
				hw.relay->close(pin.CBIT25);
			}
			else if (s == 2)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_25V_");
				NumSamples = NUM_SAMPLE_500US;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_500us, ULtime_500us);
				//--25 V - 5 ohm
				hw.relay->close(pin.CBIT26);
			}
			else if (s == 3)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_10V_");
				NumSamples = NUM_SAMPLE_500US;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_500us, ULtime_500us);
				//--10 V - 2 ohm
				hw.relay->close(pin.CBIT27); 
			}
			else
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_5V_");
				NumSamples = NUM_SAMPLE_500US;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_500us, ULtime_500us);
				//--5 V - 1 ohm
				hw.relay->close(pin.CBIT28);
			}
			PulseTime = (NumSamples * SampleRate) + HardWait;

			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, -1, 60, ForceCurrent, 5, PulseTime);// 155ms setup pulse mode
			hw.vi->force_i(Qfvi_ch, ForceCurrent, 5, -1.0, 60.0); //set qfvi Qfvi_ch to fi 1.5A max r5a//set qfvi Qfvi_ch vrange to r60v vclamps to vmax 60v vmin -1v
			hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status); // is enough credit and rails ready
			//UF.Timer.Delay(PulseTime * 2.); // Whats UP
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);
			hw.vi->measure_current(Qfvi_ch, Meas_curr_pos_u, HardWait); 
 
			hw.vi->gate_off(Qfvi_ch);	//set qfvi Qfvi_ch to fi 0.0A max r5a
			hw.vi->clear_alarm_status(Qfvi_ch);
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{
				Meas_curr_pos_u.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val < POSITIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait  + (float(i-1) * (SampleRate)) + LatencyTime;
					break;
				}               
			}    
			// Routine for Saving Captured Data for Analysis
			if (StoreResults)
			{
				strcpy(PlotSTName_Pos,"5A_Chan");
				strcat(PlotTName_Pos, PlotSTName_Pos);
				Meas_curr_pos.SaveToFile(PlotTName_Pos);
			}

			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

			hw.relay->open(pin.CBIT25);
			hw.relay->open(pin.CBIT26);
			hw.relay->open(pin.CBIT27);
			hw.relay->open(pin.CBIT28);
			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
		}		
// **************************************************************************************
//---------------------------- 5.0A Unipolar Negative mode-------------------------------
// **************************************************************************************
		hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
		hw.vi->set_power_region(Qfvi_ch, -60, 1); //set qfvi Qfvi_ch rails to min -60V max 1V
		UF.Timer.Delay(0.015);//wait for qfvi Qfvi_ch rails ready

		for(s = 1; s <= NUM_Seqs; s++)
		{ 
			if (s == 1)
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_60V_");
				NumSamples = NUM_SAMPLE_20MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_20ms, ULtime_20ms);
				//--60 V - 12 ohm 
				hw.relay->close(pin.CBIT25);
			}
			else if (s == 2)
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_25V_");
				NumSamples = NUM_SAMPLE_500US;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_500us, ULtime_500us);
				//--25 V - 5 ohm
				hw.relay->close(pin.CBIT26);
			}
			else if (s == 3)
			{
 				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_10V_");
				NumSamples = NUM_SAMPLE_500US;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_500us, ULtime_500us);
				//--10 V - 2 ohm
				hw.relay->close(pin.CBIT27); 
			}
			else
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_5V_");
				NumSamples = NUM_SAMPLE_500US;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_500us, ULtime_500us);
				//--5 V - 1 ohm
				hw.relay->close(pin.CBIT28);
			}
			PulseTime = (NumSamples * SampleRate) + HardWait;	
				
			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, 1, 60, ForceCurrent, 5, PulseTime);// setup pulse mode
			hw.vi->force_i(Qfvi_ch, -ForceCurrent, 5, -60.0, 1.0); //set qfvi Qfvi_ch to fi -1.5A max r5a
			hw.vi->is_instrument_ready(Qfvi_ch, 180e-3, status); // is enough credit and rails ready//set qfvi Qfvi_ch vrange to r60v vclamps to vmax 1v vmin -60v
			//UF.Timer.Delay(PulseTime * 2.); // Whats UP
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}		
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);
			hw.vi->measure_current(Qfvi_ch, Meas_curr_neg_u, HardWait);

			hw.vi->gate_off(Qfvi_ch);       
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{  
				Meas_curr_neg_u.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val > NEGATIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait + (float(i-1) * (SampleRate)) + LatencyTime; 
					break;
				}
			}
			// Routine for Saving Captured Data for Analysis                 
			if (StoreResults)
			{
				strcpy(PlotSTName_Neg,"5A_Chan");
				strcat(PlotTName_Neg, PlotSTName_Neg);
				Meas_curr_neg.SaveToFile(PlotTName_Neg);
			}
			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

			hw.relay->open(pin.CBIT25);
			hw.relay->open(pin.CBIT26);
			hw.relay->open(pin.CBIT27);
			hw.relay->open(pin.CBIT28);
			UF.Timer.Delay(RELAY_WAIT);
		}	// End of 5.0A Tests
		hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
		tm_stop = UF.Timer.GetTimeMarker(0);	// Stop Timer
		ex_time = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);
		//printf("Pulse Current Execution Time Force Current = %f chan %i = %f\n",ForceCurrent, m, ex_time);
}	// End Test_5A

// **************************************************************************************
//------------------------------  3A Balanced mode  -------------------------------------
// **************************************************************************************       
if (Test_3A)
{
		tm_start = UF.Timer.GetTimeMarker(0);	// Start Timer
		hw.vi->set_power_region(Qfvi_ch, -25, 25); //set qfvi Qfvi_ch rails to min -25V max 25V
        //set qfvi Qfvi_ch to fi 0.0A max r5a
		hw.vi->force_i(Qfvi_ch, 0.0, 5, -25.0, 25.0);//set qfvi Qfvi_ch vrange to r60v vclamps to vmax 25v vmin -25v
		hw.relay->close(pin.CBIT31);
		hw.vi->clear_alarm_status(Qfvi_ch);
		ForceCurrent = 3.0;
		POSITIVE_TRIP_POINT = ForceCurrent * TripScaler;
		NEGATIVE_TRIP_POINT = -ForceCurrent * TripScaler;
		for(s = 1; s <= NUM_Seqs; s++)
		{ 
			if (s == 1)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_25V_");	// Used for Saving Captured Data to File
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_25V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 9e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_39ms, ULtime_39ms);		// Balanced Pos
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_39ms, ULtime_39ms);	// Balanced Neg
				//--25 V - 8.33 ohm
				hw.relay->close(pin.CBIT26); 
				hw.relay->close(pin.CBIT27);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29);
			}
			else if (s == 2)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_15V_");	// Used for Saving Captured Data to File
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_15V_");
				NumSamples = NUM_SAMPLE_14MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_14ms, ULtime_14ms);
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_14ms, ULtime_14ms);
				//--15 V - 5 ohm
				hw.relay->close(pin.CBIT26);	
			}
			else if (s == 3)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_10V_");	// Used for Saving Captured Data to File
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_10V_");
				NumSamples = NUM_SAMPLE_14MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_14ms, ULtime_14ms);
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_14ms, ULtime_14ms);
				//--10 V - 3.33 ohm
				hw.relay->close(pin.CBIT27);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29); 
			}
			else
			{
 				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_5V_");	// Used for Saving Captured Data to File
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_5V_");
				NumSamples = NUM_SAMPLE_3P4MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_3p4ms, ULtime_3p4ms);
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_3p4ms, ULtime_3p4ms);
				//--5 V - 1.66 ohm
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29);
				hw.relay->close(pin.CBIT30);	          
			}
			PulseTime = (NumSamples * SampleRate) + HardWait;

			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
// Positive Current
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, 25, 25, ForceCurrent, 5, PulseTime);// setup pulse mode
			hw.vi->force_i(Qfvi_ch, ForceCurrent, 5, -25.0, 25.0); //setup current pulse
			hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status); // is enough credit and rails ready
			UF.Timer.Delay(PulseTime * 2.); // Whats UP
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}
			hw.vi->gate_on(Qfvi_ch);	
			//UF.Timer.Delay(HardWait); //wait for cx time Hard_coded_wait
			hw.vi->measure_current(Qfvi_ch, Meas_curr_pos, HardWait); // 200e-6 measure qfvi Qfvi_ch for Num_Samples samples every 8.0us

			hw.vi->gate_off(Qfvi_ch);	//set qfvi Qfvi_ch to fi 0.0A max r5a
			hw.vi->clear_alarm_status(Qfvi_ch);
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{
				Meas_curr_pos.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val < POSITIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait + (float(i-1) * (SampleRate)) + LatencyTime;
					break;
				}
			}               

			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

// Negative Current
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, 25, 25, ForceCurrent, 5, PulseTime);// setup pulse mode
			hw.vi->force_i(Qfvi_ch, -ForceCurrent, 5, -25.0, 25.0); //setup current pulse //set qfvi Qfvi_ch to fi 1.5A max r5a
			hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status); // is enough credit and rails ready
			//UF.Timer.Delay(PulseTime * 2.); // Whats UP
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);	
			//UF.Timer.Delay(HardWait); //wait for cx time Hard_coded_wait
			hw.vi->measure_current(Qfvi_ch, Meas_curr_neg, HardWait); //measure qfvi Qfvi_ch for Num_Samples samples every 8.0us

			hw.vi->gate_off(Qfvi_ch);	//set qfvi Qfvi_ch to fi 0.0A max r5a
			hw.vi->clear_alarm_status(Qfvi_ch);
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{
				Meas_curr_neg.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val > NEGATIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait + (float(i-1) * (SampleRate)) + LatencyTime;
					break;
				}
			}               
			// Routine for Saving Captured Data for Analysis
			if (StoreResults)
			{
				strcpy(PlotSTName_Pos,"3A_Chan");
				strcpy(PlotSTName_Neg,"3A_Chan");
				strcat(PlotTName_Pos, PlotSTName_Pos);
				strcat(PlotTName_Neg, PlotSTName_Neg);
				Meas_curr_pos.SaveToFile(PlotTName_Pos);
				Meas_curr_neg.SaveToFile(PlotTName_Neg);
			}
			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

			hw.relay->open(pin.CBIT26);
			hw.relay->open(pin.CBIT27);
			hw.relay->open(pin.CBIT28);
			hw.relay->open(pin.CBIT29);
			hw.relay->open(pin.CBIT30);
			//UF.Timer.Delay(200e-3); 
		}

		//hw.relay->open(pin.CBIT31);
		UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
		hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -5, 5);	
		UF.Timer.Delay(0.08); //wait(80ms) 
		//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0

// **************************************************************************************
//---------------------------- 3.0A unipolar Positive mode-------------------------------
// **************************************************************************************
        hw.vi->set_power_region(Qfvi_ch, -1, 60); //set qfvi Qfvi_ch rails to min -1V max 60V
       	UF.Timer.Delay(0.015); //wait(15ms) -- took out trying to find timeout rail problem -- between 10ms-20ms
 
		for(s = 1; s <= NUM_Seqs; s++)
		{ 
			if (s == 1)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_60V_");	// Used for Saving Captured Data to File
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 9e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_39ms, ULtime_39ms);
				//--60 V - 20 ohm 
				hw.relay->close(pin.CBIT24);
			}
			else if (s == 2)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_25V_");
				NumSamples = NUM_SAMPLE_3P4MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_3p4ms, ULtime_3p4ms);
				//--25 V - 8.33 ohm
				hw.relay->close(pin.CBIT26);
				hw.relay->close(pin.CBIT27);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29); 
			}
			else if (s == 3)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_10V_");
				NumSamples = NUM_SAMPLE_3P4MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_3p4ms, ULtime_3p4ms);
				//--10 V - 3.33 ohm
				hw.relay->close(pin.CBIT27);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29);
			}
			else
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_5V_");
				NumSamples = NUM_SAMPLE_3P4MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_3p4ms, ULtime_3p4ms);
				//--5 V - 1.66 ohm
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29);
				hw.relay->close(pin.CBIT30);
			}
			PulseTime = (NumSamples * SampleRate) + HardWait;

			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, -1, 60, ForceCurrent, 5, PulseTime);// 155ms setup pulse mode
			hw.vi->force_i(Qfvi_ch, ForceCurrent, 5, -1.0, 60.0); //set qfvi Qfvi_ch to fi 1.5A max r5a//set qfvi Qfvi_ch vrange to r60v vclamps to vmax 60v vmin -1v
			hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status); // is enough credit and rails ready
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}
			//credit = 0;
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);
			//UF.Timer.Delay(HardWait);
			hw.vi->measure_current(Qfvi_ch, Meas_curr_pos_u, HardWait);

			hw.vi->gate_off(Qfvi_ch);	//set qfvi Qfvi_ch to fi 0.0A max r5a
			hw.vi->clear_alarm_status(Qfvi_ch);
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{
				Meas_curr_pos_u.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val < POSITIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait  + (float(i-1) * (SampleRate)) + LatencyTime;
					break;
				}               
			}    
			// Routine for Saving Captured Data for Analysis
			if (StoreResults)
			{
				strcpy(PlotSTName_Pos,"3A_Chan");
				strcat(PlotTName_Pos, PlotSTName_Pos);
				Meas_curr_pos.SaveToFile(PlotTName_Pos);
			}
			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

			hw.relay->open(pin.CBIT24);
			hw.relay->open(pin.CBIT26);
			hw.relay->open(pin.CBIT27);
			hw.relay->open(pin.CBIT28);
			hw.relay->open(pin.CBIT29); 
			hw.relay->open(pin.CBIT30); 
 			UF.Timer.Delay(RELAY_WAIT);
		}
		
		//hw.relay->open(pin.CBIT31);
		hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -5, 5);
		UF.Timer.Delay(0.08); //wait(80ms) 
		
// **************************************************************************************
//---------------------------- 3.0A Unipolar Negative mode-------------------------------
// **************************************************************************************
        hw.vi->set_power_region(Qfvi_ch, -60, 1); //set qfvi Qfvi_ch rails to min -60V max 1V
		UF.Timer.Delay(0.015);//wait for qfvi Qfvi_ch rails ready

		for(s = 1; s <= NUM_Seqs; s++)
		{ 
			if (s == 1)
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_60V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 9.0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_39ms, ULtime_39ms);
				//--60 V - 20 ohm 
				hw.relay->close(pin.CBIT24); 
			}
			else if (s == 2)
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_25V_");
				NumSamples = NUM_SAMPLE_3P4MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_3p4ms, ULtime_3p4ms);
				//--25 V - 8.33 ohm
				hw.relay->close(pin.CBIT26);
				hw.relay->close(pin.CBIT27);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29);
			}
			else if (s == 3)
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_10V_");
				NumSamples = NUM_SAMPLE_3P4MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_3p4ms, ULtime_3p4ms);
				//--10 V - 3.33 ohm
				hw.relay->close(pin.CBIT27);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29); 
			}
			else
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_5V_");
				NumSamples = NUM_SAMPLE_3P4MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_3p4ms, ULtime_3p4ms);
				//--5 V - 1.66 ohm
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29);
				hw.relay->close(pin.CBIT30); 		          
			}
			PulseTime = (NumSamples * SampleRate) + HardWait;	
				
			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, 1, 60, ForceCurrent, 5, PulseTime);// setup pulse mode
			hw.vi->force_i(Qfvi_ch, -ForceCurrent, 5, -60.0, 1.0); //set qfvi Qfvi_ch to fi -1.5A max r5a
			hw.vi->is_instrument_ready(Qfvi_ch, 180e-3, status); // is enough credit and rails ready//set qfvi Qfvi_ch vrange to r60v vclamps to vmax 1v vmin -60v
			//UF.Timer.Delay(PulseTime * 4.); // Whats UP
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}		
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);
			//UF.Timer.Delay(HardWait); // 125ms wait for cx time Hard_coded_wait
			hw.vi->measure_current(Qfvi_ch, Meas_curr_neg_u, HardWait); 

			hw.vi->gate_off(Qfvi_ch);
			hw.vi->clear_alarm_status(Qfvi_ch);
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{  
				Meas_curr_neg_u.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val > NEGATIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait + (float(i-1) * (SampleRate)) + LatencyTime;
					break;
				}
			}       
			// Routine for Saving Captured Data for Analysis                 
			if (StoreResults)
			{
				strcpy(PlotSTName_Neg,"3A_Chan");
				strcat(PlotTName_Neg, PlotSTName_Neg);
				Meas_curr_neg.SaveToFile(PlotTName_Neg);
			}                 
			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

			hw.relay->open(pin.CBIT24);
			hw.relay->open(pin.CBIT26);
			hw.relay->open(pin.CBIT27);
			hw.relay->open(pin.CBIT28);
			hw.relay->open(pin.CBIT29); 
			hw.relay->open(pin.CBIT30); 
			UF.Timer.Delay(RELAY_WAIT); 
		}	// End of 3.0A Tests
		//hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
		hw.relay->open(pin.CBIT31);
		tm_stop = UF.Timer.GetTimeMarker(0);	// Stop Timer
		ex_time = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);
		//printf("Pulse Current Execution Time Force Current = %f chan %i = %f\n",ForceCurrent, m, ex_time);
}	// End Test_3A

// **************************************************************************************
//------------------------------  1.5A Balanced mode  -----------------------------------
// **************************************************************************************       
if (Test_1p5A)
{
		tm_start = UF.Timer.GetTimeMarker(0);	// Start Timer
		hw.vi->set_power_region(Qfvi_ch, -25, 25); //set qfvi Qfvi_ch rails to min -25V max 25V
        //set qfvi Qfvi_ch to fi 0.0A max r5a
		hw.vi->force_i(Qfvi_ch, 0.0, 5, -25.0, 25.0);//set qfvi Qfvi_ch vrange to r60v vclamps to vmax 25v vmin -25v
		hw.relay->close(pin.CBIT31);
		hw.vi->clear_alarm_status(Qfvi_ch);
		ForceCurrent = 1.5;
		POSITIVE_TRIP_POINT = ForceCurrent * TripScaler;
		NEGATIVE_TRIP_POINT = -ForceCurrent * TripScaler;
		for(s = 1; s <= NUM_Seqs; s++)
		{ 
			if (s == 1)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_25V_");	// Used for Saving Captured Data to File
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_25V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 125e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_155ms, ULtime_155ms);	// Balanced Pos
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_155ms, ULtime_155ms);	// Balanced Neg
				//index = 1;
				//--25 V - 16.66 ohm
				hw.relay->close(pin.CBIT25); 
				hw.relay->close(pin.CBIT27); 
				hw.relay->close(pin.CBIT29); 
				hw.relay->close(pin.CBIT30); 
				hw.relay->close(pin.CBIT38);
				//Load_pulse_on_curr_Seq(Qfvi_ch, NUM_SAMPLE_155MS, HARD_WAIT_125MS)
			}
			else if (s == 2)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_15V_");
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_15V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 9e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_39ms, ULtime_39ms);
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_39ms, ULtime_39ms);
				//--15 V - 10 ohm 
				hw.relay->close(pin.CBIT26); 
				hw.relay->close(pin.CBIT27); 
				hw.relay->close(pin.CBIT28); 
				hw.relay->close(pin.CBIT38); 		
			}
			else if (s == 3)
			{
 				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_10V_");
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_10V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 9e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_39ms, ULtime_39ms);
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_39ms, ULtime_39ms);
				//--10 V - 6.66 ohm 
				hw.relay->close(pin.CBIT26); 
				hw.relay->close(pin.CBIT28); 
				hw.relay->close(pin.CBIT29);  
				hw.relay->close(pin.CBIT30); 
			}
			else
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_5V_");
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_5V_");
				NumSamples = NUM_SAMPLE_7MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_7ms, ULtime_7ms);
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_7ms, ULtime_7ms);
				//--5 V - 3.33 ohm
				hw.relay->close(pin.CBIT27);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29); 			          
			}
			PulseTime = (NumSamples * SampleRate) + HardWait;

			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
// Positive Current
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, 25, 25, ForceCurrent, 5, PulseTime);// setup pulse mode
			hw.vi->force_i(Qfvi_ch, ForceCurrent, 5, -25.0, 25.0); //setup current pulse //set qfvi Qfvi_ch to fi 1.5A max r5a
			hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status); // is enough credit and rails ready
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);	
			//UF.Timer.Delay(HardWait); //wait for cx time Hard_coded_wait
			hw.vi->measure_current(Qfvi_ch, Meas_curr_pos, HardWait); // 200e-6 measure qfvi Qfvi_ch for Num_Samples samples every 8.0us
														        
			hw.vi->gate_off(Qfvi_ch);	//set qfvi Qfvi_ch to fi 0.0A max r5a
			hw.vi->clear_alarm_status(Qfvi_ch);
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{
				Meas_curr_pos.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val < POSITIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait + (float(i-1) * (SampleRate)) + LatencyTime;
					break;
				}
			}               

			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

// Negative Current
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, 25, 25, ForceCurrent, 5, PulseTime);// setup pulse mode
			hw.vi->force_i(Qfvi_ch, -ForceCurrent, 5, -25.0, 25.0); //setup current pulse //set qfvi Qfvi_ch to fi 1.5A max r5a
			hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status); // is enough credit and rails ready
			//UF.Timer.Delay(PulseTime * 2.); // Whats UP
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);	
			//UF.Timer.Delay(HardWait); //wait for cx time Hard_coded_wait
			hw.vi->measure_current(Qfvi_ch, Meas_curr_neg, HardWait); //measure qfvi Qfvi_ch for Num_Samples samples every 8.0us

			hw.vi->gate_off(Qfvi_ch);	//set qfvi Qfvi_ch to fi 0.0A max r5a
			hw.vi->clear_alarm_status(Qfvi_ch);
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{
				Meas_curr_neg.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val > NEGATIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait + (float(i-1) * (SampleRate)) + LatencyTime;
					break;
				}
			}               
			// Routine for Saving Captured Data for Analysis
			if (StoreResults)
			{
				strcpy(PlotSTName_Pos,"1p5A_Chan");
				strcpy(PlotSTName_Neg,"1p5A_Chan");
				strcat(PlotTName_Pos, PlotSTName_Pos);
				strcat(PlotTName_Neg, PlotSTName_Neg);
				Meas_curr_pos.SaveToFile(PlotTName_Pos);
				Meas_curr_neg.SaveToFile(PlotTName_Neg);
			}
			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

			hw.relay->open(pin.CBIT25);
			hw.relay->open(pin.CBIT26);
			hw.relay->open(pin.CBIT27);
			hw.relay->open(pin.CBIT28);
			hw.relay->open(pin.CBIT29);
			hw.relay->open(pin.CBIT30); 
			hw.relay->open(pin.CBIT38);
		}
		hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -5, 5);	
		hw.relay->open(pin.CBIT31);	
		UF.Timer.Delay(0.08); //wait(80ms) 
		//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
		//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, (1 << (m-1)), 8e-6);
		//hw.vi->set_bandwidth(Qfvi_ch, 80e3); //set qfvi Qfvi_ch bandwidth to 80KHz
// **************************************************************************************
//----------------------------1.5A unipolar Positive mode--------------------------------
// **************************************************************************************
        hw.vi->set_power_region(Qfvi_ch, -1, 60); //set qfvi Qfvi_ch rails to min -1V max 60V
       	UF.Timer.Delay(0.015); //wait(15ms) -- took out trying to find timeout rail problem -- between 10ms-20ms

		for(s = 1; s <= NUM_Seqs; s++)
		{ 
			if (s == 1)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_60V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 125e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_155ms, ULtime_155ms);
				//--60 V - 40 ohm 
				hw.relay->close(pin.CBIT32);
			}
			else if (s == 2)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_25V_");
				NumSamples = NUM_SAMPLE_7MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_7ms, ULtime_7ms);
				//--25 V - 16.66 ohm
				hw.relay->close(pin.CBIT31);
				hw.relay->close(pin.CBIT25);
				hw.relay->close(pin.CBIT27);
				hw.relay->close(pin.CBIT29);
				hw.relay->close(pin.CBIT30);
				hw.relay->close(pin.CBIT38);		
			}
			else if (s == 3)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_10V_");
				NumSamples = NUM_SAMPLE_7MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_7ms, ULtime_7ms);
				//--10 V - 6.66 ohm
				hw.relay->close(pin.CBIT31);
				hw.relay->close(pin.CBIT26);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29); 
				hw.relay->close(pin.CBIT30);
			}
			else
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_5V_");
				NumSamples = NUM_SAMPLE_7MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_7ms, ULtime_7ms);
				//--5 V - 3.33 ohm
				hw.relay->close(pin.CBIT31);
				hw.relay->close(pin.CBIT27);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29); 		          
			}
			PulseTime = (NumSamples * SampleRate) + HardWait;

			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, -1, 60, ForceCurrent, 5, PulseTime);// 155ms setup pulse mode
			hw.vi->force_i(Qfvi_ch, ForceCurrent, 5, -1.0, 60.0); //set qfvi Qfvi_ch to fi 1.5A max r5a//set qfvi Qfvi_ch vrange to r60v vclamps to vmax 60v vmin -1v
			hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status); // is enough credit and rails ready
			//UF.Timer.Delay(PulseTime * 2.); // Whats UP
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);
			//UF.Timer.Delay(HardWait); // 125mswait for cx time Hard_coded_wait
			hw.vi->measure_current(Qfvi_ch, Meas_curr_pos_u, HardWait); //200e-6 measure qfvi Qfvi_ch for Num_Samples samples every 8.0us 
                                                                  
			hw.vi->gate_off(Qfvi_ch);	//set qfvi Qfvi_ch to fi 0.0A max r5a
			hw.vi->clear_alarm_status(Qfvi_ch);
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{
				Meas_curr_pos_u.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val < POSITIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait  + (float(i-1) * (SampleRate)) + LatencyTime; 
					break;
				}               
			}    
			// Routine for Saving Captured Data for Analysis
			if (StoreResults)
			{
				strcpy(PlotSTName_Pos,"1p5A_Chan");
				strcat(PlotTName_Pos, PlotSTName_Pos);
				Meas_curr_pos.SaveToFile(PlotTName_Pos);
			}
			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

			hw.relay->open(pin.CBIT25);
			hw.relay->open(pin.CBIT26);
			hw.relay->open(pin.CBIT27);
			hw.relay->open(pin.CBIT28);
			hw.relay->open(pin.CBIT29);
			hw.relay->open(pin.CBIT30);
			hw.relay->open(pin.CBIT38);
			hw.relay->open(pin.CBIT32);
 			UF.Timer.Delay(RELAY_WAIT);
		}
		hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -5, 5);		
		UF.Timer.Delay(0.08); //wait(80ms) 
		hw.relay->open(pin.CBIT31); //open digital cbit FX_CBIT16
		//UF.Timer.Delay(0.08); //wait(80ms) 
		
// **************************************************************************************
//----------------------------1.5A Unipolar Negative mode--------------------------------
// **************************************************************************************
        hw.vi->set_power_region(Qfvi_ch, -60, 1); //set qfvi Qfvi_ch rails to min -60V max 1V
		UF.Timer.Delay(0.015);//wait for qfvi Qfvi_ch rails ready

		for(s = 1; s <= NUM_Seqs; s++)
		{ 
			if (s == 1)
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_60V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 125e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_155ms, ULtime_155ms);
				//--60 V - 40 ohm 
				hw.relay->close(pin.CBIT32);
			}
			else if (s == 2)
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_25V_");
				NumSamples = NUM_SAMPLE_7MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_7ms, ULtime_7ms);
				//--25 V - 16.66 ohm
				hw.relay->close(pin.CBIT31);
				hw.relay->close(pin.CBIT25);
				hw.relay->close(pin.CBIT27);
				hw.relay->close(pin.CBIT29);
				hw.relay->close(pin.CBIT30);
				hw.relay->close(pin.CBIT38);		
			}
			else if (s == 3)
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_10V_");
				NumSamples = NUM_SAMPLE_7MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_7ms, ULtime_7ms);
				//--10 V - 6.66 ohm
				hw.relay->close(pin.CBIT31);
				hw.relay->close(pin.CBIT26);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29);
				hw.relay->close(pin.CBIT30);
			}
			else
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_5V_");
				NumSamples = NUM_SAMPLE_7MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_7ms, ULtime_7ms);
				//--5 V - 3.33 ohm
				hw.relay->close(pin.CBIT31);
				hw.relay->close(pin.CBIT27);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29); 		          
			}
			PulseTime = (NumSamples * SampleRate) + HardWait;	
				
			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, 1, 60, ForceCurrent, 5, PulseTime);// setup pulse mode
			hw.vi->force_i(Qfvi_ch, -ForceCurrent, 5, -60.0, 1.0); //set qfvi Qfvi_ch to fi -1.5A max r5a
			hw.vi->is_instrument_ready(Qfvi_ch, 180e-3, status); // is enough credit and rails ready//set qfvi Qfvi_ch vrange to r60v vclamps to vmax 1v vmin -60v
			//UF.Timer.Delay(PulseTime * 4.); // Whats UP
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}		
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);
			//UF.Timer.Delay(HardWait); // 125ms wait for cx time Hard_coded_wait
			hw.vi->measure_current(Qfvi_ch, Meas_curr_neg_u, HardWait); // 200us measure qfvi Qfvi_ch for Num_Samples samples every 8.0us 

			hw.vi->gate_off(Qfvi_ch);
			hw.vi->clear_alarm_status(Qfvi_ch);       
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{  
				Meas_curr_neg_u.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val > NEGATIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait + (float(i-1) * (SampleRate)) + LatencyTime; 
					break;
				}
			}       
 			// Routine for Saving Captured Data for Analysis                 
			if (StoreResults)
			{
				strcpy(PlotSTName_Neg,"1p5A_Chan");
				strcat(PlotTName_Neg, PlotSTName_Neg);
				Meas_curr_neg.SaveToFile(PlotTName_Neg);
			}                
			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

			hw.relay->open(pin.CBIT25);
			hw.relay->open(pin.CBIT26);
			hw.relay->open(pin.CBIT27);
			hw.relay->open(pin.CBIT28);
			hw.relay->open(pin.CBIT29);
			hw.relay->open(pin.CBIT30); 
			hw.relay->open(pin.CBIT38);
			hw.relay->open(pin.CBIT32);       
			UF.Timer.Delay(RELAY_WAIT); 
		}	// End of 1.5A Tests
		hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -5, 5);
		tm_stop = UF.Timer.GetTimeMarker(0);	// Stop Timer
		ex_time = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);
		//printf("Pulse Current Execution Time Force Current = %f chan %i = %f\n",ForceCurrent, m, ex_time);
}	// End Test_1P5A
// **************************************************************************************
//------------------------------  0.75A Balanced mode  ----------------------------------
// **************************************************************************************
if (Test_p75A)
{
		tm_start = UF.Timer.GetTimeMarker(0);	// Start Timer
		hw.vi->set_power_region(Qfvi_ch, -25, 25); //set qfvi Qfvi_ch rails to min -25V max 25V
        //set qfvi Qfvi_ch to fi 0.0A max r5a
		hw.vi->force_i(Qfvi_ch, 0.0, 5, -25.0, 25.0);//set qfvi Qfvi_ch vrange to r60v vclamps to vmax 25v vmin -25v
		hw.relay->close(pin.CBIT31);
		hw.vi->clear_alarm_status(Qfvi_ch);
		ForceCurrent = 0.750;
		POSITIVE_TRIP_POINT = ForceCurrent * TripScaler;
		NEGATIVE_TRIP_POINT = -ForceCurrent * TripScaler;
		for(s = 1; s <= NUM_Seqs; s++)
		{ 
			if (s == 1)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_25V_");	// Used for Saving Captured Data to File
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_25V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 170e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_200ms, ULtime_200ms);	// Balanced Pos
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_200ms, ULtime_200ms);	// Balanced Neg
				//index = 1;
				//--25 V - 33.33 ohm
				hw.relay->close(pin.CBIT24);
				hw.relay->close(pin.CBIT25); 
				hw.relay->close(pin.CBIT28); 
				hw.relay->close(pin.CBIT29); 
			}
			else if (s == 2)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_15V_");
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_15V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 125e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_155ms, ULtime_155ms);
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_155ms, ULtime_155ms);
				//--15 V - 20 ohm  
				hw.relay->close(pin.CBIT24);		
			}
			else if (s == 3)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_10V_");
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_10V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 125e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_155ms, ULtime_155ms);
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_155ms, ULtime_155ms);
				//--10 V - 13.33 ohm
				hw.relay->close(pin.CBIT25);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29);
			}
			else
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_BPos_5V_");
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_BNeg_5V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 4e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_34ms, ULtime_34ms);
				SetSubtestLimitMinMaxDouble(index+1, 1, 1, LLtime_34ms, ULtime_34ms);
				//--5 V - 6.66 ohm 
				hw.relay->close(pin.CBIT26);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29);
				hw.relay->close(pin.CBIT30);		          
			}
			PulseTime = (NumSamples * SampleRate) + HardWait;

			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
// Positive Current
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, 25, 25, ForceCurrent, 5, PulseTime);// setup pulse mode
			hw.vi->force_i(Qfvi_ch, ForceCurrent, 5, -25.0, 25.0); //setup current pulse //set qfvi Qfvi_ch to fi 1.5A max r5a
			hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status); // is enough credit and rails ready
			//UF.Timer.Delay(PulseTime * 2.); // Whats UP
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);	
			//UF.Timer.Delay(HardWait); //wait for cx time Hard_coded_wait
			hw.vi->measure_current(Qfvi_ch, Meas_curr_pos, HardWait); // 200e-6 measure qfvi Qfvi_ch for Num_Samples samples every 8.0us

			hw.vi->gate_off(Qfvi_ch);	//set qfvi Qfvi_ch to fi 0.0A max r5a
			hw.vi->clear_alarm_status(Qfvi_ch);
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{
				Meas_curr_pos.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val < POSITIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait + (float(i-1) * (SampleRate)) + LatencyTime;
					break;
				}
			}               

			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

// Negative Current
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, 25, 25, ForceCurrent, 5, PulseTime);// setup pulse mode
			hw.vi->force_i(Qfvi_ch, -ForceCurrent, 5, -25.0, 25.0); //setup current pulse //set qfvi Qfvi_ch to fi 1.5A max r5a
			hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status); // is enough credit and rails ready
			//UF.Timer.Delay(PulseTime * 2.); // Whats UP
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);	
			//UF.Timer.Delay(HardWait); //wait for cx time Hard_coded_wait
			hw.vi->measure_current(Qfvi_ch, Meas_curr_neg, HardWait); //measure qfvi Qfvi_ch for Num_Samples samples every 8.0us

			hw.vi->gate_off(Qfvi_ch);	//set qfvi Qfvi_ch to fi 0.0A max r5a
			hw.vi->clear_alarm_status(Qfvi_ch);
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{
				Meas_curr_neg.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val > NEGATIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait + (float(i-1) * (SampleRate)) + LatencyTime;	
					break;
				}
			}               
			// Routine for Saving Captured Data for Analysis
			if (StoreResults)
			{
				strcpy(PlotSTName_Pos,"p75A_Chan");
				strcpy(PlotSTName_Neg,"p75A_Chan");
				strcat(PlotTName_Pos, PlotSTName_Pos);
				strcat(PlotTName_Neg, PlotSTName_Neg);
				Meas_curr_pos.SaveToFile(PlotTName_Pos);
				Meas_curr_neg.SaveToFile(PlotTName_Neg);
			}
			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

			hw.relay->open(pin.CBIT24);
			hw.relay->open(pin.CBIT25);
			hw.relay->open(pin.CBIT26);
			hw.relay->open(pin.CBIT27);
			hw.relay->open(pin.CBIT28);
			hw.relay->open(pin.CBIT29);
			hw.relay->open(pin.CBIT30);
			hw.relay->open(pin.CBIT38);
		}

		hw.relay->open(pin.CBIT31);
		UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
		hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -5, 5);		
		UF.Timer.Delay(0.08); //wait(80ms) 
		//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
		//tm_stop = UF.Timer.GetTimeMarker(0);	// Stop Timer
		//ex_time = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);
		//printf("PI Execution Time FI Balanced = %f chan %i = %f\n",ForceCurrent, m, ex_time);

// **************************************************************************************
//---------------------------- 0.750A unipolar Positive mode-----------------------------
// **************************************************************************************
		//tm_start = UF.Timer.GetTimeMarker(0);	// Start Timer
		hw.vi->set_power_region(Qfvi_ch, -1, 60); //set qfvi Qfvi_ch rails to min -1V max 60V
       	UF.Timer.Delay(0.015); //wait(15ms) -- took out trying to find timeout rail problem -- between 10ms-20ms
                               //wait for qfvi Qfvi_ch rails ready
		for(s = 1; s <= NUM_Seqs; s++)
		{ 
			if (s == 1)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_60V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 170e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_200ms, ULtime_200ms);
				//--60 V - 80 ohm 
				hw.relay->close(pin.CBIT32);
				hw.relay->close(pin.CBIT33);
			}
			else if (s == 2)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_25V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 4e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_34ms, ULtime_34ms);
				//--25 V - 33.33 ohm 
				hw.relay->close(pin.CBIT31);
				hw.relay->close(pin.CBIT24);
				hw.relay->close(pin.CBIT25);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29); 		
			}
			else if (s == 3)
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_10V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 4e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_34ms, ULtime_34ms);
				//--10 V - 13.33 ohm 
				hw.relay->close(pin.CBIT31);
				hw.relay->close(pin.CBIT25);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29);
			}
			else
			{
				strcpy(PlotTName_Pos,"..\\Data_Files\\Pulse_Current\\PI_UPos_5V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 4e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_34ms, ULtime_34ms);
				//--5 V - 6.66 ohm
				hw.relay->close(pin.CBIT31);
				hw.relay->close(pin.CBIT26);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29);
				hw.relay->close(pin.CBIT30);
			}
			PulseTime = (NumSamples * SampleRate) + HardWait;

			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, -1, 60, ForceCurrent, 5, PulseTime);// 155ms setup pulse mode
			hw.vi->force_i(Qfvi_ch, ForceCurrent, 5, -1.0, 60.0); //set qfvi Qfvi_ch to fi 1.5A max r5a/
			hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status); // is enough credit and rails ready
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);
			//UF.Timer.Delay(HardWait); // 125mswait for cx time Hard_coded_wait
			hw.vi->measure_current(Qfvi_ch, Meas_curr_pos_u, HardWait); //200e-6 measure qfvi Qfvi_ch for Num_Samples samples every 8.0us 

			hw.vi->gate_off(Qfvi_ch);	//set qfvi Qfvi_ch to fi 0.0A max r5a
			hw.vi->clear_alarm_status(Qfvi_ch);
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{
				Meas_curr_pos_u.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val < POSITIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait  + (float(i-1) * (SampleRate)) + LatencyTime;
					break;
				}               
			}    
			// Routine for Saving Captured Data for Analysis
			if (StoreResults)
			{
				strcpy(PlotSTName_Pos,"p75A_Chan");
				strcat(PlotTName_Pos, PlotSTName_Pos);
				Meas_curr_pos.SaveToFile(PlotTName_Pos);
			}
			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

			hw.relay->open(pin.CBIT24);
			hw.relay->open(pin.CBIT25);
			hw.relay->open(pin.CBIT26);
			hw.relay->open(pin.CBIT27);
			hw.relay->open(pin.CBIT28);
			hw.relay->open(pin.CBIT29);
			hw.relay->open(pin.CBIT30);
			hw.relay->open(pin.CBIT32);
			hw.relay->open(pin.CBIT33);
 			UF.Timer.Delay(RELAY_WAIT);
		}
		//tm_stop = UF.Timer.GetTimeMarker(0);	// Stop Timer
		//ex_time = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);
		//printf("PI Execution Time FI Unipolar Pos = %f chan %i = %f\n",ForceCurrent, m, ex_time);
		hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -5, 5);
		UF.Timer.Delay(0.08); //wait(80ms) 
		hw.relay->open(pin.CBIT31); //open digital cbit FX_CBIT16
		//UF.Timer.Delay(0.08); //wait(80ms) 

// **************************************************************************************
//---------------------------- 0.750A Unipolar Negative mode-----------------------------
// **************************************************************************************
		//tm_start = UF.Timer.GetTimeMarker(0);	// Start Timer
		hw.vi->set_power_region(Qfvi_ch, -60, 1); //set qfvi Qfvi_ch rails to min -60V max 1V
		UF.Timer.Delay(0.015);//wait for qfvi Qfvi_ch rails ready

		for(s = 1; s <= NUM_Seqs; s++)
		{ 
			if (s == 1)
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_60V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 170e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_200ms, ULtime_200ms);
				//--60 V - 80 ohm 
				hw.relay->close(pin.CBIT32);
				hw.relay->close(pin.CBIT33);
			}
			else if (s == 2)
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_25V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 4e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_34ms, ULtime_34ms);
				//--25 V - 33.33 ohm 
				hw.relay->close(pin.CBIT31);
				hw.relay->close(pin.CBIT24);
				hw.relay->close(pin.CBIT25);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29); 		
			}
			else if (s == 3)
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_10V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 4e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_34ms, ULtime_34ms);
				//--10 V - 13.33 ohm 
				hw.relay->close(pin.CBIT31);
				hw.relay->close(pin.CBIT25);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29); 
			}
			else
			{
				strcpy(PlotTName_Neg,"..\\Data_Files\\Pulse_Current\\PI_UNeg_5V_");
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 4e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_34ms, ULtime_34ms);
				//--5 V - 6.66 ohm
				hw.relay->close(pin.CBIT31);
				hw.relay->close(pin.CBIT26);
				hw.relay->close(pin.CBIT28);
				hw.relay->close(pin.CBIT29);
				hw.relay->close(pin.CBIT30);
			}
			PulseTime = (NumSamples * SampleRate) + HardWait;	
				
			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			hw.vi->setup_gate(Qfvi_ch, 1, 60, ForceCurrent, 5, PulseTime);// setup pulse mode
			hw.vi->force_i(Qfvi_ch, -ForceCurrent, 5, -60.0, 1.0); //set qfvi Qfvi_ch to fi -1.5A max r5a
			hw.vi->is_instrument_ready(Qfvi_ch, 180e-3, status); // is enough credit and rails ready//set qfvi Qfvi_ch vrange to r60v vclamps to vmax 1v vmin -60v
			//UF.Timer.Delay(PulseTime * 2.); // Whats UP
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}		
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 1.0, offtime);

			hw.vi->gate_on(Qfvi_ch);
			//UF.Timer.Delay(HardWait); // 125ms wait for cx time Hard_coded_wait
			hw.vi->measure_current(Qfvi_ch, Meas_curr_neg_u, HardWait); // 200us measure qfvi Qfvi_ch for Num_Samples samples every 8.0us 

			hw.vi->gate_off(Qfvi_ch);
			hw.vi->clear_alarm_status(Qfvi_ch);       
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{  
				Meas_curr_neg_u.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val > NEGATIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait + (float(i-1) * (SampleRate)) + LatencyTime; 
					break;
				}
			}       
			// Routine for Saving Captured Data for Analysis
			if (StoreResults)
			{
				strcpy(PlotSTName_Neg,"p75A_Chan");
				strcat(PlotTName_Neg, PlotSTName_Neg);
				Meas_curr_neg.SaveToFile(PlotTName_Neg);
			}                 
			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

			hw.relay->open(pin.CBIT24);
			hw.relay->open(pin.CBIT25);
			hw.relay->open(pin.CBIT26);
			hw.relay->open(pin.CBIT27);
			hw.relay->open(pin.CBIT28);
			hw.relay->open(pin.CBIT29);
			hw.relay->open(pin.CBIT30); 
			hw.relay->open(pin.CBIT32);
			hw.relay->open(pin.CBIT33);
			UF.Timer.Delay(RELAY_WAIT);
		}	// End of 750mA Tests
		tm_stop = UF.Timer.GetTimeMarker(0);	// Stop Timer
		ex_time = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);
		//printf("Pulse Current Execution Time Force Current = %f chan %i = %f\n",ForceCurrent, m, ex_time);
}	// End Test_750mA

		hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -5, 5);
		hw.relay->open(pin.CBIT31); //open digital cbit FX_CBIT16
		UF.Timer.Delay(0.08); //wait(80ms)
// **************************************************************************************
//-------------------------- Remaining Current Regions ----------------------------------
// **************************************************************************************
if (Test_RCR)
{
        //hw.vi->set_power_region(Qfvi_ch, -1, 60); //set qfvi Qfvi_ch rails to min -1V max 60V
        hw.vi->set_power_region(Qfvi_ch, -25, 25); //set qfvi Qfvi_ch rails to min -25V max 25V
       	UF.Timer.Delay(0.015); //wait(15ms) -- took out trying to find timeout rail problem -- between 10ms-20ms

 		hw.relay->close(pin.CBIT31);
		hw.relay->close(pin.CBIT28);	// 1 Ohm

		for(s = 1; s <= NUM_Seqs; s++)
		{ 
			if (s == 1)
			{
				//--5 V - 1 ohm - 13V Max VClamp
				ForceCurrent = 5.0;
				VMaxClamp = 25;//18.0; //13.0;
				NumSamples = NUM_SAMPLE_14MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_14ms, ULtime_14ms); 
			}
			else if (s == 2)
			{
				//--3 V - 1 ohm - 8V Max VClamp
				ForceCurrent = 3.0;
				VMaxClamp = 25;//18.0; //8.0;
				NumSamples = NUM_SAMPLE_26MS;
				HardWait = 0e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_26ms, ULtime_26ms);

			}
			else if (s == 3)
			{
				//--1.5 V - 1 ohm - 3.5V Max VClamp
				ForceCurrent = 1.5;
				VMaxClamp = 25;//18.0; //3.5;
 				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 50e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_80ms, ULtime_80ms);
			}
			else
			{
				//--0.75 V - 1 ohm - 0.75V Max VClamp
				ForceCurrent = 0.75;
				VMaxClamp = 25;//18.0; //0.75;	// check 5.75
				NumSamples = NUM_SAMPLE_34MS;
				HardWait = 170e-3;
				SetSubtestLimitMinMaxDouble(index, 1, 1, LLtime_200ms, ULtime_200ms);

			}
			POSITIVE_TRIP_POINT = ForceCurrent * TripScaler;
			PulseTime = (NumSamples * SampleRate) + HardWait;

			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 8.0
			//hw.vi->setup_gate(Qfvi_ch, -1, 60, ForceCurrent, 5, PulseTime);// 155ms setup pulse mode
			hw.vi->setup_gate(Qfvi_ch, -1, VMaxClamp, ForceCurrent, 5, PulseTime);// 155ms setup pulse mode
			hw.vi->force_i(Qfvi_ch, ForceCurrent, 5, -1.0, VMaxClamp); //set qfvi Qfvi_ch to fi 1.5A max r5a//set qfvi Qfvi_ch vrange to r60v vclamps to vmax 60v vmin -1v
			hw.vi->is_instrument_ready(Qfvi_ch, 80e-3, status); // is enough credit and rails ready
			if (status == 0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: instrument is not ready",name);
				UF.Common.InfoMessage(t_name);
				continue;
			}
			hw.vi->gate_on(Qfvi_ch);
			//UF.Timer.Delay(HardWait); // 125mswait for cx time Hard_coded_wait
			hw.vi->measure_current(Qfvi_ch, Meas_curr_pos_u, HardWait); //200e-6 measure qfvi Qfvi_ch for Num_Samples samples every 8.0us 

			hw.vi->gate_off(Qfvi_ch);	//set qfvi Qfvi_ch to fi 0.0A max r5a
			hw.vi->clear_alarm_status(Qfvi_ch);
			Time_for_pulse.set_value(0.0);
			for(i = 54; i < MAX_ARRAY; i++)
			{
				Meas_curr_pos_u.get_site_pin_sample_value(1, Qfvi_ch, i, &val);
				if (val < POSITIVE_TRIP_POINT)
				{
					Time_for_pulse = HardWait  + (float(i-1) * (SampleRate)) + LatencyTime; 
					break;
				}               
			}    

			smartDatalog(Time_for_pulse, POWER_MILLI, index++, Qfvi_ch);

 			UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)
		}	// End Num_Seq RCR
		hw.relay->open(pin.CBIT28); // 1 Ohm
		hw.relay->open(pin.CBIT31); //open digital cbit FX_CBIT16
 		UF.Timer.Delay(RELAY_WAIT); //wait(RELAY_WAIT)

}	// End Test_RCR
	//TURNING OFF QFVI
		hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -50.0e-3, 50.0e-3);//set qfvi Qfvi_ch to fv 60.0v max r60v; irange to r5ua iclamps to imax 5ua imin -5ua;
        hw.vi->set_power_region(Qfvi_ch, -25, 25); //set qfvi Qfvi_ch rails to min -25V max 25V
       // hw.vi->gate_off(Qfvi_ch); //gate qfvi Qfvi_ch off
        hw.vi->disconnect(Qfvi_ch_connect); //disconnect qfvi Qfvi_ch

		//UF.Timer.Delay(0.04); //wait(40ms) -- debug 
        hw.relay->open(pin.CBIT20);
        hw.relay->open(pin.CBIT21);
        hw.relay->open(pin.CBIT22);
        hw.relay->open(pin.CBIT23);
        UF.Timer.Delay(RELAY_WAIT);
		//tm_stop = UF.Timer.GetTimeMarker(0);	// Stop Timer
		//ex_time = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);
		//printf("",ex_time);
		//printf("Pulse Current Execution Time for chan = %i\n", m);// ex_time);	// Channel = m
		//printf("Pulse Current Execution Time for chan %i = %f\n", m, ex_time);// ex_time);	// Channel = m
		//printf("Execution Time = %i\n", ex_time);
		//printf("Pulse Current Execution Time for chan 1 = %i\n", ex_time);	// Channel = m
		//sprintf(t_name, " %s: instrument is not ready",name);
		//sprintf(t_name, " execution time",ex_time);
	
	}	// End of NUM_Test_Chans
/////////////////////////////end Pulse_Current//////////////////////////////////
}