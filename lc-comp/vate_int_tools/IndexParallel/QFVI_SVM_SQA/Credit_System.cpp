//==============================================================================
// Credit_System.cpp (User function)
//
//	void Credit_System_user_init(test_function& func)
//	void Credit_System(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Credit_System.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Credit_System_user_init(test_function& func)
{
	Credit_System_params *ours;
	ours = (Credit_System_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Credit_System(test_function& func)
{
	// The two lines below must be the first two in the function.
	Credit_System_params *ours;
	ours = (Credit_System_params *)func.params;

////////////////////////////Credit_System//////////////////////////////////

    int m, index, Qfvi_ch, Qfvi_ch_connect;
    double Llimit_Itest, Ulimit_Itest;
	QFVI_CHANNEL_e ch;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	double credit = 0; 
	double time = 0;
	char name[256];
	char t_name[256];


	#define MAX_NUM_MSR_SAMPLES 4095
    
	#define NUM_Test_Chans 4
    
    #define START_I_RAMP 1.0 //A
	#define ACTUAL_RES_VALUE 12.0   

    //dlog_text("Credit System Test") 
	//hw.CBITS->initialize(alias.CBITS_23);
	//hw.QFVI->initialize(alias.QFVI_F3_L14);
	hw.vi->disable_alarm_checking();

    Llimit_Itest = START_I_RAMP * ACTUAL_RES_VALUE * 0.9;
    Ulimit_Itest = START_I_RAMP * ACTUAL_RES_VALUE * 1.1;       

    hw.relay->close(pin.CBIT31); //close digital cbit FX_CBIT16
    hw.relay->close(pin.CBIT25); //close digital cbit FX_CBIT10 -- 12ohms
	UF.Timer.Delay(0.002); //wait(2ms)

	for(m = 1; m <= NUM_Test_Chans; m++)
	{
		//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, (1 << (m-1)), 5e-6);

		if (m == 1)
		{
			ch = QFVI_CH_1;
			hw.relay->close(pin.CBIT20);				//Connect QFVI Chan to Res Bus
			Qfvi_ch = pin.QFVI_CH1_HF;					//Qfvi_ch
			Qfvi_ch_connect = pin_group.QFVI_CHAN1;	
			index = 1;
		}
        else if (m == 2)
		{
			ch = QFVI_CH_2;
            hw.relay->close(pin.CBIT21);
			Qfvi_ch = pin.QFVI_CH2_HF;
			Qfvi_ch_connect = pin_group.QFVI_CHAN2;
            index = 3;
		}
        else if (m == 3)
		{
			ch = QFVI_CH_3;
            hw.relay->close(pin.CBIT22); 
			Qfvi_ch = pin.QFVI_CH3_HF;
			Qfvi_ch_connect = pin_group.QFVI_CHAN3;
            index = 5;
		}
        else
		{
			ch = QFVI_CH_4;
            hw.relay->close(pin.CBIT23); 
			Qfvi_ch = pin.QFVI_CH4_HF; 
			Qfvi_ch_connect = pin_group.QFVI_CHAN4;
            index = 7;
		}

		
        hw.vi->set_power_region(Qfvi_ch, -15, 15); //set qfvi Qfvi_ch rails to min -15V max 15V
 		hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate);
		hw.QFVI->enable_measure_filter(alias.QFVI_F3_L14,ch);

		msBool status(Qfvi_ch);
		hw.vi->is_instrument_ready(Qfvi_ch, 100e-3, status); //wait for qfvi Qfvi_ch rails ready 
		if (status == 0)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s: timed out while waiting for rails ready",name);
			UF.Common.InfoMessage(t_name);
			continue;
		}
		hw.vi->force_v(Qfvi_ch, 0.0, 5.0, -0.1, 0.1); //set qfvi Qfvi_ch to fv 0.0V max 5v
		hw.vi->connect(Qfvi_ch_connect);	//connect qfvi Qfvi_ch remote 
 		UF.Timer.Delay(0.001);				//wait(1ms)

		hw.vi->force_i(Qfvi_ch, 0.1, 0.1, -15.0, 15.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 15v vmin -15v
		hw.vi->set_bandwidth(Qfvi_ch, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz;
		hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -1, 1); //set qfvi Qfvi_ch irange to 1a iclamps to imax 1a imin -1a
        //set qfvi Qfvi_ch to measure v max 20v
		hw.vi->gate_on(Qfvi_ch); //gate qfvi Qfvi_ch on
		UF.Timer.Delay(0.001); //wait(1ms)
		
		credit = 0;
		time = 0;
	
		hw.vi->clear_alarm_status(Qfvi_ch); //clear qfvi Qfvi_ch alarms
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
		
		hw.vi->force_i(Qfvi_ch, 1.0, 5.0, -15.0, 15.0); //set qfvi Qfvi_ch to fi 1a max 5a
		//UF.Timer.Delay(0.0002); //wait(200us)        
		//measure qfvi Qfvi_ch for MAX_NUM_MSR_SAMPLES samples every MSR_SAMPLE_RATE -- averaged into i_force_t1
		//read qfvi Qfvi_ch for MAX_NUM_MSR_SAMPLES samples into i_meas_array count into fifo_count
		//Start_timer 
		msDouble v_meas_array(Qfvi_ch, MAX_NUM_MSR_SAMPLES);
		hw.vi->measure_voltage(Qfvi_ch, v_meas_array, 200e-6); //measure qfvi Qfvi_ch for MAX_NUM_MSR_SAMPLES samples every MSR_SAMPLE_RATE into v_meas_array
		//Print_timer("Measure QFVI ")
		hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, ch, credit); //qfvi_credit_report(Qfvi_ch, 0.5, 100us, remaining_credit)
		//Print_timer("QFVI Credit Report ")
                            
		hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -1, 1); //set qfvi Qfvi_ch to fv 0.0V

		UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, Llimit_Itest, Ulimit_Itest);
		UF.DataLog.smartDatalog(v_meas_array, POWER_UNIT, index++, Qfvi_ch);

		UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, 0.5, 1.0);
		UF.DataLog.simpleDatalog(credit, POWER_UNIT, index, 1);

		UF.Timer.Delay(0.001); //wait(1ms)
		hw.vi->gate_off(Qfvi_ch); //gate qfvi Qfvi_ch off
		hw.vi->disconnect(Qfvi_ch_connect); //disconnect qfvi Qfvi_ch
		hw.relay->open(pin.CBIT20); //open digital cbit FX_CBIT5
		hw.relay->open(pin.CBIT21); //open digital cbit FX_CBIT6
		hw.relay->open(pin.CBIT22); //open digital cbit FX_CBIT7
		hw.relay->open(pin.CBIT23); //open digital cbit FX_CBIT8
		//open digital cbit FX_CBIT10 -- 12ohms
		UF.Timer.Delay(0.002); //wait(2ms)
	}
	hw.relay->open(pin.CBIT25); //open digital cbit <: FX_CBIT10, FX_CBIT16 :>
	hw.relay->open(pin.CBIT31);
	UF.Timer.Delay(0.002); //wait(2ms)       
////////////////////////////end Credit_System//////////////////////////////////
}
