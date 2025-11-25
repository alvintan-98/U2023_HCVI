//==============================================================================
// V_Clamp_Range.cpp (User function)
//
//	void V_Clamp_Range_user_init(test_function& func)
//	void V_Clamp_Range(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "V_Clamp_Range.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void V_Clamp_Range_user_init(test_function& func)
{
	V_Clamp_Range_params *ours;
	ours = (V_Clamp_Range_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void V_Clamp_Range(test_function& func)
{
	// The two lines below must be the first two in the function.
	V_Clamp_Range_params *ours;
	ours = (V_Clamp_Range_params *)func.params;

////////////////////////////V_Clamp_Range////////////////////////////////
//test to see whether voltage clamp range meets specifications

    int m, index, Qfvi_ch, Qfvi_ch_connect; 
	int NumSamples = 10;
	QFVI_CHANNEL_e ch;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	double LlimitPos, UlimitPos, LlimitNeg, UlimitNeg;
	double credit = 0;
	double time = 0;
	char name[256];
	char t_name[256];

    #define NUM_STEP 10
	#define NUM_Test_Chans 4
    #define SETTLING_TIME 10e-3 //Sec.  

    //dlog_text("Voltage Clamp Range Test")
	//hw.CBITS->initialize(alias.CBITS_23);
	//hw.QFVI->initialize(alias.QFVI_F3_L14);
	hw.vi->disable_alarm_checking();
	
    //32 ohm resistor (used for both tests)
    hw.relay->close(pin.CBIT31); //close digital cbit FX_CBIT16
    hw.relay->close(pin.CBIT25); //close digital cbit FX_CBIT10
    hw.relay->close(pin.CBIT28); //close digital cbit FX_CBIT13
    hw.relay->close(pin.CBIT24); //close digital cbit FX_CBIT9
    //UF.Timer.Delay(0.001); //wait(1ms)

	for(m = 1; m <= NUM_Test_Chans; m++)
	{
		if (m == 1)
		{
			ch = QFVI_CH_1;
		    Qfvi_ch = pin.QFVI_CH1_HF;
			Qfvi_ch_connect  = pin_group.QFVI_CHAN1;	//Qfvi_ch
			hw.relay->close(pin.CBIT20);				//Connect QFVI Chan to Res Bus
			index = 1;
		}
		else if (m == 2)
		{
			ch = QFVI_CH_2;
			Qfvi_ch = pin.QFVI_CH2_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN2;
			hw.relay->close(pin.CBIT21); 
			index = 3;
		}
		else if (m == 3)
		{
			ch = QFVI_CH_3;
			Qfvi_ch = pin.QFVI_CH3_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN3;
			hw.relay->close(pin.CBIT22); 
			index = 5;
		}
		else
		{
			ch = QFVI_CH_4;
			Qfvi_ch = pin.QFVI_CH4_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN4;
			hw.relay->close(pin.CBIT23); 
			index = 7;
		}
        
		UF.Timer.Delay(0.002); //wait(2ms)         
		hw.vi->set_power_region(Qfvi_ch, -1, 60); //set qfvi Qfvi_ch rails to min -1V max 60V
 		hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate);
		hw.QFVI->enable_measure_filter(alias.QFVI_F3_L14,ch);
		hw.vi->set_bandwidth(Qfvi_ch, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz 

		hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, 5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
		hw.vi->clear_alarm_status(Qfvi_ch);

		msBool status(Qfvi_ch);
		hw.vi->is_instrument_ready(Qfvi_ch, 100e-3, status); //wait for qfvi Qfvi_ch rails ready
		if (status == 0)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s: timed out while waiting for rails ready",name);
			UF.Common.InfoMessage(t_name);
			continue;
		}
		hw.vi->connect(Qfvi_ch_connect); //connect qfvi Qfvi_ch remote 
   
		//hw.vi->force_i(Qfvi_ch, 0.0, 5, -1.0, 60.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 60v vmin -1v 
		//hw.vi->set_bandwidth(Qfvi_ch, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz 
		hw.vi->force_v(Qfvi_ch, 0.0, 60.0, 5, 5);//set qfvi Qfvi_ch to fv 60.0v max r60v; 
		//hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, 5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
		hw.vi->clear_alarm_status(Qfvi_ch);
		//set qfvi Qfvi_ch to measure v max 60v
    
		//set qfvi Qfvi_ch to fi 0.0a max 5a 
		//gate qfvi Qfvi_ch on
        
//check accuracy of voltage clamp for 61.2v
		//Load_clamp_range_Seq(Qfvi_ch)
		credit = 0;
		time = 0;
		while (credit + 1e-9 < 1 && time < 80e-3)
		{
			time += 100e-6;
			UF.Timer.Delay(0.0001);
			hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, ch, credit); //wait for qfvi Qfvi_ch pulse ready;
		}
		if (credit + 1e-9 < 1)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s: timed out while waiting for credit",name);
			UF.Common.InfoMessage(t_name);
			continue;   
		}    

        hw.vi->force_i(Qfvi_ch, 5, 5, -1.0, 60.0); //set qfvi Qfvi_ch to fi 5a max 5a 
        UF.Timer.Delay(SETTLING_TIME); //wait(SETTLING_TIME)

		msDouble v_clamp(Qfvi_ch, NumSamples);
        hw.vi->measure_voltage(Qfvi_ch, v_clamp, 120e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into v_clamp
        //hw.vi->force_i(Qfvi_ch, 0.0, 5, -1.0, 60.0); //set qfvi Qfvi_ch to fi 0.0a max 5a 
		hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, 5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a  
		hw.vi->clear_alarm_status(Qfvi_ch);
		LlimitPos = 60.5; //60.0v + 500mV
		UlimitPos = 62.7; //60.0v + 900mV + (0.03*60.0v)

		UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LlimitPos, UlimitPos);
		UF.DataLog.smartDatalog(v_clamp, POWER_UNIT, index++, Qfvi_ch);

		UF.Timer.Delay(0.01); //wait(10ms) --debug
 
//check accuracy of voltage clamp for -61.2v
		hw.vi->set_power_region(Qfvi_ch, -60, 1); //set qfvi Qfvi_ch rails to min -60V max 1V
		hw.vi->force_i(Qfvi_ch, 0.0, 5, -60.0, 1.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 1v vmin -60v    
		//hw.vi->force_v(Qfvi_ch, 0.0, 60.0, 5, 5);//set qfvi Qfvi_ch to fv 60.0v max r60v; 
		//hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, 0.5, 0.5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
		hw.vi->clear_alarm_status(Qfvi_ch);
		//set qfvi Qfvi_ch to fi 0.0a max 5a 
		hw.vi->is_instrument_ready(Qfvi_ch, 100e-3, status); //wait for qfvi Qfvi_ch rails ready    
		if (status == 0)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s: instrument is not ready",name);
			UF.Common.InfoMessage(t_name);
			continue;
		}
		hw.vi->force_i(Qfvi_ch, -5, 5, -60.0, 1.0); //set qfvi Qfvi_ch to fi -5a max 5a 
        UF.Timer.Delay(SETTLING_TIME); //wait(SETTLING_TIME)
    
        hw.vi->measure_voltage(Qfvi_ch, v_clamp, 120e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into v_clamp
        //hw.vi->force_i(Qfvi_ch, 0.0, 5, -60.0, 1.0); //set qfvi Qfvi_ch to fi 0.0a max 5a 
		hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, 0.5, 0.5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
		hw.vi->clear_alarm_status(Qfvi_ch);

		LlimitNeg = -62.7;
		UlimitNeg = -60.5;

		UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LlimitNeg, UlimitNeg);
		UF.DataLog.smartDatalog(v_clamp, POWER_UNIT, index++, Qfvi_ch);
    
		hw.relay->open(pin.CBIT20); //open digital cbit FX_CBIT5
		hw.relay->open(pin.CBIT21); //open digital cbit FX_CBIT6
		hw.relay->open(pin.CBIT22); //open digital cbit FX_CBIT7
		hw.relay->open(pin.CBIT23); //open digital cbit FX_CBIT8 
		UF.Timer.Delay(0.01); //wait(10ms) --debug
    }
	hw.relay->open(pin.CBIT31); //open digital cbit FX_CBIT16
    hw.relay->open(pin.CBIT25); //open digital cbit FX_CBIT10
    hw.relay->open(pin.CBIT28); //open digital cbit FX_CBIT13
    //open digital cbit FX_CBIT14
    //open digital cbit FX_CBIT15
    hw.relay->open(pin.CBIT20); //open digital cbit FX_CBIT5
    hw.relay->open(pin.CBIT21); //open digital cbit FX_CBIT6
    hw.relay->open(pin.CBIT22); //open digital cbit FX_CBIT7
    hw.relay->open(pin.CBIT23); //open digital cbit FX_CBIT8  
    hw.relay->open(pin.CBIT24); //open digital cbit FX_CBIT9  
    UF.Timer.Delay(0.002); //wait(2ms)

    hw.vi->gate_off(Qfvi_ch); //gate qfvi Qfvi_ch off
    hw.vi->disconnect(Qfvi_ch_connect); //disconnect qfvi Qfvi_ch
////////////////////////////end V_Clamp_Range////////////////////////////////
}
