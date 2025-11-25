//==============================================================================
// V_Clamp_Accuracy.cpp (User function)
//
//	void V_Clamp_Accuracy_user_init(test_function& func)
//	void V_Clamp_Accuracy(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "V_Clamp_Accuracy.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void V_Clamp_Accuracy_user_init(test_function& func)
{
	V_Clamp_Accuracy_params *ours;
	ours = (V_Clamp_Accuracy_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void V_Clamp_Accuracy(test_function& func)
{
	// The two lines below must be the first two in the function.
	V_Clamp_Accuracy_params *ours;
	ours = (V_Clamp_Accuracy_params *)func.params;

////////////////////////////V_Clamp_Accuracy////////////////////////////////
//test to see whether voltage clamp accuracy meets specifications

    int i, m, index, index2, Qfvi_ch, Qfvi_ch_connect;   
    double Res_UniPos, Res_UniNeg, Volt_Clamp;
    double LlimitPos, UlimitPos, LlimitNeg, UlimitNeg;
	int NumSamples = 10;
	QFVI_CHANNEL_e ch;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	double credit = 0;
	double time = 0;
	char name[256];
	char t_name[256];
	double volt_0_60[8] = {0.00, 1.02, 10.03, 20.02, 30.02, 40.01, 50.00, 60.00};
	double volt_60_0[8] = {0.00, -1.02, -10.03, -20.02, -30.02, -40.01, -50.00, -60.00};
   
	#define NUM_Test_Chans 4
    #define NUM_STEP 61 //62		
    #define VOLTAGE_STEP_SIZE_POS 1.0 // 0.1
    #define VOLTAGE_STEP_SIZE_NEG -1.0 // -0.1

    #define START_UNIPOS_RAMP 0 //0.0 //V    
    #define END_UNIPOS_RAMP 60.0
    
    #define START_UNINEG_RAMP 0.0    
    #define END_UNINEG_RAMP -60.0

    //dlog_text("Voltage Clamp Accuracy Test") 
	//hw.QFVI->initialize(alias.QFVI_F3_L14);
	hw.vi->disable_alarm_checking();

    Res_UniPos = (END_UNIPOS_RAMP - START_UNIPOS_RAMP) /  (NUM_STEP-1);
    Res_UniNeg = (END_UNINEG_RAMP - START_UNINEG_RAMP) /  (NUM_STEP-1);
    
    for(m = 1; m <= NUM_Test_Chans; m++)
	{
		//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, (1 << (m-1)), SampleRate);
        if (m == 1)
		{
			ch = QFVI_CH_1;
 		    Qfvi_ch = pin.QFVI_CH1_HF;
			Qfvi_ch_connect  = pin_group.QFVI_CHAN1;	//Qfvi_ch  = QFVI_9
            hw.relay->close(pin.CBIT20);				//Connect QFVI Chan to Res Bus
            index = 2;
            index2 = 64;
		}
        else if (m == 2)
		{
			ch = QFVI_CH_2;
			Qfvi_ch = pin.QFVI_CH2_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN2;
			hw.relay->close(pin.CBIT21); 
            index = 126;
            index2 = 188;
		}
        else if (m == 3)
		{
			ch = QFVI_CH_3;
 			Qfvi_ch = pin.QFVI_CH3_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN3;
            hw.relay->close(pin.CBIT22); 
            index = 250;
            index2 = 312;
		}
        else
		{
			ch = QFVI_CH_4;
  			Qfvi_ch = pin.QFVI_CH4_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN4;
            hw.relay->close(pin.CBIT23); 
            index = 374;
            index2 = 436;
		}
		UF.Timer.Delay(0.002); //wait(2ms)
		hw.vi->set_power_region(Qfvi_ch, -1, 60); //set qfvi Qfvi_ch rails to min -1V max 60V
 		hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate);
		hw.QFVI->enable_measure_filter(alias.QFVI_F3_L14,ch);

		msBool status(Qfvi_ch);
		hw.vi->is_instrument_ready(Qfvi_ch, 100e-3, status); //wait for qfvi Qfvi_ch rails ready
		if (status == 0)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s: instrument is not ready",name);
			UF.Common.InfoMessage(t_name);
			continue;
		}
		hw.vi->connect(Qfvi_ch_connect); //connect qfvi Qfvi_ch remote 
   
		hw.vi->force_i(Qfvi_ch, 0.0, 5, -1.0, 60.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 60v vmin -1v
		hw.vi->set_bandwidth(Qfvi_ch, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz 
		hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, 5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
		//measure voltage ranges = 60, 25, 10, 5, 2.5, 1
		//set qfvi Qfvi_ch to measure v max 60v 
		credit = 0;
		time = 0;
		while (credit + 1e-9 < 1 && time < 80e-3)
		{
			time += 100e-6;
			UF.Timer.Delay(0.0001);
			hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, ch, credit); //wait for qfvi Qfvi_ch pulse ready;
		}
		if (credit + 1e-9 < 1)
			continue;   
		//gate qfvi Qfvi_ch on

//check accuracy of voltage clamp for 0 to 60
		//wait for qfvi Qfvi_ch pulse ready   
		hw.vi->force_i(Qfvi_ch, 250e-3, 5, -1.0, 60.0); //set qfvi Qfvi_ch to fi 250ma max 5a 
		UF.Timer.Delay(0.002); //wait(2ms)
		Volt_Clamp = START_UNIPOS_RAMP;
		msDouble v_clamp(Qfvi_ch, NumSamples);
		for(i = 1; i <= NUM_STEP; i++)
		{
			//Volt_Clamp = volt_0_60[i-1];
			hw.vi->force_i(Qfvi_ch, 250e-3, 5, -1.0, Volt_Clamp); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax Volt_Clamp vmin -1v
			UF.Timer.Delay(0.001); //wait(1ms)
			hw.vi->measure_voltage(Qfvi_ch, v_clamp, 120e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into v_clamp

			//LlimitPos = Volt_Clamp - 900mV
			LlimitPos = Volt_Clamp; 
			UlimitPos = Volt_Clamp + ((0.03*Volt_Clamp) + (900e-3));
			Volt_Clamp += VOLTAGE_STEP_SIZE_POS;

			UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LlimitPos, UlimitPos);
			UF.DataLog.smartDatalog(v_clamp, POWER_UNIT, index++, Qfvi_ch);
		}

		hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -5, 5); //set qfvi Qfvi_ch to fv 0.0v
		UF.Timer.Delay(0.002); //wait(2ms) 
    
//check accuracy of voltage clamp for 0 to -60
		hw.vi->set_power_region(Qfvi_ch, -60, 1); //set qfvi Qfvi_ch rails to min -60V max 1V
		hw.vi->force_i(Qfvi_ch, 0.0, 5, -60.0, 1.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 1v vmin -60v    
		hw.vi->is_instrument_ready(Qfvi_ch, 100e-3, status); //wait for qfvi Qfvi_ch rails ready
		if (status == 0)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s: instrument is not ready",name);
			UF.Common.InfoMessage(t_name);
			continue;
		}
		//set qfvi Qfvi_ch to measure v max 60v    
		hw.vi->force_i(Qfvi_ch, -250e-3, 5, -60.0, 1.0); //set qfvi Qfvi_ch to fi -250ma max 5a 
		UF.Timer.Delay(0.002); //wait(2ms)
		Volt_Clamp = START_UNINEG_RAMP;
		
		for(i = 1; i <= NUM_STEP; i++)
		{
			//Volt_Clamp = volt_60_0[i-1];
			hw.vi->force_i(Qfvi_ch, -250e-3, 5, Volt_Clamp, 1.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 1v vmin Volt_Clamp
			UF.Timer.Delay(0.001); //wait(1ms)
			hw.vi->measure_voltage(Qfvi_ch, v_clamp, 120e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into v_clamp

			//UlimitNeg = Volt_Clamp + 900mV -- -59.10v
			UlimitNeg = Volt_Clamp; 
			LlimitNeg = Volt_Clamp + ((0.03*Volt_Clamp) - (900e-3)); //-62.7v
			Volt_Clamp += VOLTAGE_STEP_SIZE_NEG;

			UF.DataLog.SetSubtestLimitMinMaxDouble(index2, 1, 1, LlimitNeg, UlimitNeg);
			UF.DataLog.smartDatalog(v_clamp, POWER_UNIT, index2++, Qfvi_ch);
		}
    
		hw.relay->open(pin.CBIT20); //close digital cbit FX_CBIT5
		hw.relay->open(pin.CBIT21); //close digital cbit FX_CBIT6
		hw.relay->open(pin.CBIT22); //close digital cbit FX_CBIT7
		hw.relay->open(pin.CBIT22); //close digital cbit FX_CBIT8
		UF.Timer.Delay(0.002); //wait(2ms)

		//hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -5, 5); //set qfvi Qfvi_ch to fv 0.0v
		hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -50e-3, 50e-3); //set qfvi Qfvi_ch to fv 0.0v
		UF.Timer.Delay(0.002); //wait(2ms) 
		hw.vi->gate_off(Qfvi_ch); //gate qfvi Qfvi_ch off
		hw.vi->disconnect(Qfvi_ch_connect); //disconnect qfvi Qfvi_ch
		hw.vi->clear_alarm_status(Qfvi_ch);
	}
////////////////////////////end V_Clamp_Accuracy////////////////////////////////
}
