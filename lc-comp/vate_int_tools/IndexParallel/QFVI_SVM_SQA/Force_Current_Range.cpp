//==============================================================================
// Force_Current_Range.cpp (User function)
//
//	void Force_Current_Range_user_init(test_function& func)
//	void Force_Current_Range(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Force_Current_Range.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Force_Current_Range_user_init(test_function& func)
{
	Force_Current_Range_params *ours;
	ours = (Force_Current_Range_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Force_Current_Range(test_function& func)
{
	// The two lines below must be the first two in the function.
	Force_Current_Range_params *ours;
	ours = (Force_Current_Range_params *)func.params;

///////////////////Force_Current_Range//////////////////////////////////
//test to show device can function well throughout entire current range

    int i, m, index_i, index_v, Qfvi_ch, Qfvi_ch_connect;  
	int NumSamples = 100;
	double Llimit, Ulimit;
    double force_current, force_voltage, current_stage;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	char name[256];
	char t_name[256];
	QFVI_CHANNEL_e ch;
	double credit = 0;
	double time = 0;

	#define NUM_I_STEPS 21		// Number of Steps per Range
	#define NUM_Test_Chans 4	// 4 Number of Test Channels 
    
    #define START_5A_RAMP 0.0       
    #define END_5A_RAMP 5 
    #define CURR_RAMP_STEP 0.25
    
    #define NUM_V_STEPS 11     
    #define START_V_RAMP 0.0
    #define END_V_RAMP 36 
    #define V_RAMP_STEP 3.6 
    
    #define START_I_RAMP 0.0
//    #define END_I_RAMP 5
//    #define I_RAMP_STEP 0.5   

    #define ACTUAL_RES_VALUE 12.0
    
    //dlog_text("Force Current Range Test") 
    //hw.QFVI->initialize(alias.QFVI_F3_L14);
	hw.vi->disable_alarm_checking();
     
    hw.relay->close(pin.CBIT31); //close digital cbit FX_CBIT16
    UF.Timer.Delay(0.002); //wait(2ms)
	
	for(m = 1; m <= NUM_Test_Chans; m++)
	{
		if (m == 1)
		{
			ch = QFVI_CH_1;
			//hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate);
			//hw.QFVI->enable_measure_filter(alias.QFVI_F3_L14,ch);
			hw.relay->close(pin.CBIT20);				//Connect QFVI Chan to Res Bus	
		    Qfvi_ch = pin.QFVI_CH1_HF;
			Qfvi_ch_connect  = pin_group.QFVI_CHAN1;	//Qfvi_ch
			index_i = 1;
			index_v = 22;
		}
		else if (m == 2)
		{
			ch = QFVI_CH_2;
			hw.relay->close(pin.CBIT21);
			Qfvi_ch = pin.QFVI_CH2_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN2;
			index_i = 33;
			index_v = 54;
		}
		else if (m == 3)
		{
			ch = QFVI_CH_3;
			hw.relay->close(pin.CBIT22);
			Qfvi_ch = pin.QFVI_CH3_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN3;
			index_i = 65;
			index_v = 86;
		}
		else
		{
			ch = QFVI_CH_4;
			hw.relay->close(pin.CBIT23);
			Qfvi_ch = pin.QFVI_CH4_HF;
		    Qfvi_ch_connect  = pin_group.QFVI_CHAN4;
			index_i = 97;
			index_v = 118;
		}

		hw.vi->set_power_region(Qfvi_ch, -25, 25); //set qfvi Qfvi_ch rails to min -25V max 25V
		hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate);
		hw.QFVI->enable_measure_filter(alias.QFVI_F3_L14,ch);
		msBool status(Qfvi_ch);
		hw.vi->is_instrument_ready(Qfvi_ch, 100e-3, status); //wait for qfvi Qfvi_ch rails ready 
		if (status == 0)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s:  timed out while waiting for rails ready",name);
			UF.Common.InfoMessage(t_name);
			continue;
		}

		hw.vi->set_bandwidth(Qfvi_ch, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz
		hw.vi->connect(Qfvi_ch_connect); //connect qfvi Qfvi_ch remote  
		hw.vi->gate_on(Qfvi_ch); //gate qfvi Qfvi_ch on
        
	//check accuracy of forcing current for 5A range 
		force_current = START_5A_RAMP;
		hw.vi->force_i(Qfvi_ch, force_current, 5, -25.0, 25.0); //set qfvi Qfvi_ch to fi force_current max r5a
		UF.Timer.Delay(0.001); //wait(1ms)
		msDouble i_force_t1(Qfvi_ch, NumSamples);
    
		for(i = 1; i <= NUM_I_STEPS; i++)
		{
			//wait for qfvi Qfvi_ch pulse ready;
			credit = 0;
			time = 0;
			//QFVICreditReport(int BrdAlias, QFVI_CHANNEL_e BrdChan, float DutyCycleThresh, double OnTime)
			//QFVICreditReport(alias.QFVI_F3_L14, ch, 0.5, 80e-3);
			credit = QFVICreditReport(alias.QFVI_F3_L14, ch, Qfvi_ch, 0.5, 80e-3);


			while (credit + 1e-9 < 1.0  && time < 80e-3)
			{
				time += 100e-6;
				UF.Timer.Delay(0.0001);
				hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, ch, credit); 
			}
			if (credit + 1e-9 < 1.0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: timed out while waiting for credit",name);
				UF.Common.InfoMessage(t_name);
				break;  
			}

			if (i == 1)
			{
				hw.vi->force_i(Qfvi_ch, force_current, 50.0e-3, -25.0, 25.0); //set qfvi Qfvi_ch to fi force_current max r50ma
				Llimit = force_current + (-(0.003*force_current) - (0.002*(50e-3)));
				Ulimit = force_current + ((0.003*force_current) + (0.002*(50e-3)));
			}
			else if (i == 2 || i == 3)
			{
				hw.vi->force_i(Qfvi_ch, force_current, 500.0e-3, -25.0, 25.0); //set qfvi Qfvi_ch to fi force_current max r500ma
			    Llimit = force_current + (-(0.003*force_current) - (0.002*(500e-3)));
				Ulimit = force_current + ((0.003*force_current) + (0.002*(500e-3)));
			}
			else
			{
			    hw.vi->force_i(Qfvi_ch, force_current, 5, -25.0, 25.0); //set qfvi Qfvi_ch to fi force_current max r5a
				Llimit = force_current + (-(0.003*force_current) - (0.002*5));
				Ulimit = force_current + ((0.003*force_current) + (0.002*5));
			}
            
			//UF.Timer.Delay(0.0002); //wait(200us)        
			hw.vi->measure_current(Qfvi_ch, i_force_t1, 200e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_force_t1
            
			if (i == 1)
			{
				SetSubtestLimitMinMaxDouble(index_i, 1, 1, Llimit, Ulimit);
				smartDatalog(i_force_t1, POWER_MICRO, index_i, Qfvi_ch);
			    
            }
			else if (i == 2 || i == 3)
			{
				SetSubtestLimitMinMaxDouble(index_i, 1, 1, Llimit, Ulimit);
				smartDatalog(i_force_t1, POWER_MILLI, index_i, Qfvi_ch);
			    
            }
			else
			{
				SetSubtestLimitMinMaxDouble(index_i, 1, 1, Llimit, Ulimit);
				smartDatalog(i_force_t1, POWER_UNIT, index_i, Qfvi_ch);
			   
		    }
                        
			force_current = force_current + CURR_RAMP_STEP;
			hw.vi->force_i(Qfvi_ch, 0.0, 5, -25.0, 25.0); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a        
			//set qfvi Qfvi_ch to fi 0.0ma max r5a
			//set qfvi Qfvi_ch to fv 0.0V -- max 60V
			hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -5.0, 5.0);
			++index_i;            
		}
		//hw.relay->open(pin.CBIT36); //close digital cbit FX_CBIT10 -- 12ohms
		UF.Timer.Delay(0.01); //wait(10ms)

// *******************************************************
	//check accuracy of forcing voltage for 5A range
// *******************************************************
		hw.relay->close(pin.CBIT31); //close digital cbit FX_CBIT10 -- 12ohms
		hw.vi->set_power_region(Qfvi_ch, -1, 60); //set qfvi Qfvi_ch rails to min -1V max 60V
		hw.vi->is_instrument_ready(Qfvi_ch, 100e-3, status); //wait for qfvi Qfvi_ch rails ready 
		if (status == 0)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s:  timed out while waiting for rails ready",name);
			UF.Common.InfoMessage(t_name);
			continue;
		}
		//hw.vi->force_i(Qfvi_ch, 0.0, 5, -1.0, 60.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 60v vmin -1v
		hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, 5, 5); //set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a

		hw.relay->close(pin.CBIT25); //close digital cbit FX_CBIT10 -- 12ohms
		UF.Timer.Delay(0.002); //wait(2ms)
		force_voltage = START_V_RAMP;
		current_stage = START_I_RAMP;
		//hw.vi->force_v(Qfvi_ch, force_voltage, 60.0, -5, 5); //set qfvi Qfvi_ch to fv force_voltage max r60v
		//set qfvi Qfvi_ch to measure i 
		//set qfvi Qfvi_ch irange to r5a iclamps to imax 5a imin -5a
		//UF.Timer.Delay(0.001); //wait(1ms)
		msDouble i_force_t2(Qfvi_ch, NumSamples);
    
		for(i = 1; i <= NUM_V_STEPS; i++)
		{
			 //wait for qfvi Qfvi_ch pulse ready;
			credit = 0;
			time = 0;
			while (credit + 1e-9 < 1.0  && time < 80e-3)
			{
				time += 100e-6;
				UF.Timer.Delay(0.0001);
				hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, ch, credit);
			}
			if (credit + 1e-9 < 1.0)
			{
				UF.Common.GetPinName(Qfvi_ch, 11, name);
				sprintf(t_name, " %s: timed out while waiting for credit",name);
				UF.Common.InfoMessage(t_name);
				break;
			}
			hw.vi->force_v(Qfvi_ch, force_voltage, 60.0, -5, 5); //set qfvi Qfvi_ch to fv force_voltage max r60v
			UF.Timer.Delay(0.002); //wait(2ms)        
 
			hw.vi->measure_current(Qfvi_ch, i_force_t2, 200e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_force_t2
			//set qfvi Qfvi_ch to fv 0.0v max r60v
			//errors added up                --measure value error--   --measure range error-- --force value error-- -- force range error--       --Resistor error = 1% --correction factor for loadboard resistance--  
			Llimit = current_stage + (-(0.0015*current_stage) - (0.001*5)) + (-((0.001*force_voltage) + (0.001*60.0))/(ACTUAL_RES_VALUE * 1.01)) + (-0.24);
			Ulimit = current_stage + ((0.0015*current_stage) + (0.001*5)) + (((0.001*force_voltage) + (0.001*60.0))/(ACTUAL_RES_VALUE * 1.01)) + (0.24);
            
			if (i == 1)
			{
				SetSubtestLimitMinMaxDouble(index_v, 1, 1, Llimit, Ulimit);
				smartDatalog(i_force_t2, POWER_MILLI, index_v, Qfvi_ch);				
		    }
			else if (i == 2 || i == 3 )
			{
				SetSubtestLimitMinMaxDouble(index_v, 1, 1, Llimit, Ulimit);
				smartDatalog(i_force_t2, POWER_UNIT, index_v, Qfvi_ch);
			}
			else
			{
				SetSubtestLimitMinMaxDouble(index_v, 1, 1, Llimit, Ulimit);
				smartDatalog(i_force_t2, POWER_UNIT, index_v, Qfvi_ch);
			}
        
			force_voltage = force_voltage + V_RAMP_STEP;
			//current_stage = current_stage + I_RAMP_STEP 
			current_stage = current_stage + (V_RAMP_STEP/ACTUAL_RES_VALUE); 
			hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -5, 5); //set qfvi Qfvi_ch to fv 0.0v max r60v
			UF.Timer.Delay(0.003); //wait(3ms)
            ++index_v; 
		}

		UF.Timer.Delay(0.001); //wait(1ms)
		hw.vi->gate_off(Qfvi_ch); //gate qfvi Qfvi_ch off
		hw.vi->disconnect(Qfvi_ch_connect); //disconnect qfvi Qfvi_ch
       
		hw.relay->open(pin.CBIT20); //open digital cbit FX_CBIT5
		hw.relay->open(pin.CBIT21); //open digital cbit FX_CBIT6
		hw.relay->open(pin.CBIT22); //open digital cbit FX_CBIT7
		hw.relay->open(pin.CBIT23); //open digital cbit FX_CBIT8
		hw.relay->open(pin.CBIT25); //open digital cbit FX_CBIT10 -- 12ohms
		UF.Timer.Delay(0.002); //wait(2ms)
	}
    hw.relay->open(pin.CBIT31); //open digital cbit FX_CBIT16
    UF.Timer.Delay(0.002); //wait(2ms)
/////////////////////////////////end Force_Current_Range////////////////////////////////////
}
