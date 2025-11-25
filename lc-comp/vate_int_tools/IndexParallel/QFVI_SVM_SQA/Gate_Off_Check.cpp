//==============================================================================
// Gate_Off_Check.cpp (User function)
//
//	void Gate_Off_Check_user_init(test_function& func)
//	void Gate_Off_Check(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Gate_Off_Check.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Gate_Off_Check_user_init(test_function& func)
{
	Gate_Off_Check_params *ours;
	ours = (Gate_Off_Check_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Gate_Off_Check(test_function& func)
{
	// The two lines below must be the first two in the function.
	Gate_Off_Check_params *ours;
	ours = (Gate_Off_Check_params *)func.params;

    int index, Qfvi_ch, Qfvi_Gate_ch; //, Qfvi_ch_connect;  
	int NumSamples = 100;
	//double Llimit_LoZ, Ulimit_LoZ, Llimit_HiZ, Ulimit_HiZ;
    //double force_voltage = 1.0;
    double force_current= 0.1e-3;
	double SampleRate = 5.0e-6;	
	double bandwidth = 80e3;
	char name[256];
	char t_name[256];
	QFVI_CHANNEL_e ch, gate_ch;
	double credit = 0;
	double time = 0;

   //dlog_text("Force Current Range Test") 
	//hw.CBITS->initialize(alias.CBITS_23);
	//hw.QFVI->initialize(alias.QFVI_F3_L14);
	hw.vi->disable_alarm_checking();
     
    UF.Timer.Delay(0.002); //wait(2ms)

	// Setup Source Channel
	ch = QFVI_CH_1;
	Qfvi_ch = pin.QFVI_CH1_HF;
	hw.vi->force_v(Qfvi_ch, 0.0, 10.0, -.5, 0.5); //set qfvi Qfvi_ch irange to 5a iclamps to imax 5a imin -5a

	//hw.vi->force_v(pin.QFVI_CH1_HF, 0.0, 60.0, -50.0e-3, 50.0e-3);//set qfvi Qfvi_ch to fv 60.0v max r60v; irange to r5ua iclamps to imax 5ua imin -5ua;

	//hw.vi->force_v(Qfvi_ch, 0.0, 60.0, -50.0e-3, 50.0e-3);//set qfvi Qfvi_ch to fv 60.0v max r60v; irange to r5ua iclamps to imax 5ua imin -5ua;
	hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate);
	hw.relay->close(pin.CBIT7);//connect QFVI 1 in series w QFVI 2	and 22 Ohms
	hw.relay->close(pin.CBIT2);//connect QFVI 2 to Gnd
	//Qfvi_ch_connect  = pin_group.QFVI_CHAN1;//Qfvi_ch  = QFVI_9

	//hw.relay->close(pin.CBIT36); //close digital cbit FX_CBIT10 -- 12ohms
	hw.vi->set_power_region(Qfvi_ch, -25, 25); //set qfvi Qfvi_ch rails to min -25V max 25V
	hw.vi->clear_alarm_status(Qfvi_ch);

	// Setup Gate OFF mode Channel
	gate_ch = QFVI_CH_1;
	Qfvi_Gate_ch = pin.QFVI_CH2_HF;
	hw.vi->force_v(Qfvi_Gate_ch, 0.0, 10.0, -.5, 0.5); //set qfvi Qfvi_ch irange to 5a iclamps to imax 5a imin -5a

	hw.QFVI->set_sample_period(alias.QFVI_F3_L14, gate_ch, SampleRate); // 13.1
	hw.vi->set_power_region(Qfvi_Gate_ch, -25, 25); //set qfvi Qfvi_ch rails to min -25V max 25V
	hw.vi->clear_alarm_status(Qfvi_Gate_ch);

	msBool status(Qfvi_ch);
		hw.vi->is_instrument_ready(Qfvi_ch, 100e-3, status); //wait for qfvi Qfvi_ch rails ready 
		if (status == 0)
		{
			UF.Common.GetPinName(Qfvi_ch, 11, name);
			sprintf(t_name, " %s:  timed out while waiting for rails ready Gate OFF",name);
			UF.Common.InfoMessage(t_name);
			//continue;
		}

		//set qfvi Source Qfvi_ch to fv 0.0V max 60V
		hw.vi->force_v(Qfvi_ch, 0.0, 10.0, -.5, 0.5); //set qfvi Qfvi_ch irange to 5a iclamps to imax 5a imin -5a
	    //hw.vi->force_i(Qfvi_ch, 0.0, 0.5, -1.0, 10.0); //set qfvi Qfvi_ch to fi 0.0ma max r5a;vclamps to vmax 25v vmin -25v
		hw.vi->set_bandwidth(Qfvi_ch, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz
		hw.vi->connect(pin_group.QFVI_CHAN1); //connect qfvi Qfvi_ch remote  
		hw.vi->gate_on(Qfvi_ch); //gate qfvi Qfvi_ch on
		hw.vi->clear_alarm_status(Qfvi_ch);
		// Setup Gate Channel
		hw.vi->force_v(Qfvi_Gate_ch, 0.0, 10.0, -0.5, 0.5); //set qfvi Qfvi_ch irange to 5a iclamps to imax 5a imin -5a
		hw.vi->set_bandwidth(Qfvi_Gate_ch, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz
		hw.vi->connect(pin_group.QFVI_CHAN2); //connect qfvi Qfvi_ch remote  
		hw.vi->gate_on(Qfvi_Gate_ch); //gate qfvi Qfvi_ch on
		hw.vi->clear_alarm_status(Qfvi_Gate_ch);

// *******************************************************
	//check FV to Gate OFF Low Z Mode
// *******************************************************
		hw.vi->force_v(Qfvi_ch, ours->Force_Voltage, 10.0, -0.5, 0.5); //set qfvi Qfvi_ch irange to 5a iclamps to imax 5a imin -5a

		UF.Timer.Delay(0.001); //wait(1ms)
		msDouble measi_loz(Qfvi_ch, NumSamples);

		//hw.vi->set_gate_off_mode(Qfvi_ch, VI_GATE_OFF_MODE_e VI_GATE_OFF_HIGH_Z);
		hw.vi->set_gate_off_mode(Qfvi_Gate_ch, VI_GATE_OFF_LOW_Z);
		hw.vi->gate_off(Qfvi_Gate_ch); //gate qfvi Qfvi_ch off

		UF.Timer.Delay(0.001); //wait(1ms)      
		hw.vi->measure_current(Qfvi_ch, measi_loz, 200e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_force_t1

		index = 1; 
		smartDatalog(measi_loz, POWER_MILLI, index++, Qfvi_ch);

// *******************************************************
	//check FI to Gate OFF Low Z Mode
// *******************************************************
		hw.vi->gate_on(Qfvi_Gate_ch); //gate qfvi Qfvi_ch on
		hw.vi->force_i(Qfvi_Gate_ch, force_current, 0.5, -ours->Force_Voltage, 10.0); //set qfvi Qfvi_ch to fi force_current max r5a

		UF.Timer.Delay(0.001); //wait(1ms)
		hw.vi->gate_off(Qfvi_Gate_ch); //gate qfvi Qfvi_ch off

		UF.Timer.Delay(0.001); //wait(1ms)     
		hw.vi->measure_current(Qfvi_ch, measi_loz, 200e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_force_t1

		smartDatalog(measi_loz, POWER_MILLI, index++, Qfvi_ch);

// *******************************************************
	//check FV to Gate OFF High Z Mode
// *******************************************************
		hw.vi->force_v(Qfvi_Gate_ch, 0.0, 10.0, -0.5, 0.5); //set qfvi Qfvi_ch irange to 5a iclamps to imax 5a imin -5a
		hw.vi->gate_on(Qfvi_Gate_ch); //gate qfvi Qfvi_ch on

		UF.Timer.Delay(0.001); //wait(1ms)
		msDouble measi_hiz(Qfvi_ch, NumSamples);

		hw.vi->set_gate_off_mode(Qfvi_Gate_ch, VI_GATE_OFF_HIGH_Z);
		hw.vi->gate_off(Qfvi_Gate_ch); //gate qfvi Qfvi_ch off

		UF.Timer.Delay(0.001); //wait(1ms)       
		hw.vi->measure_current(Qfvi_ch, measi_hiz, 20e-3); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_force_t1

		smartDatalog(measi_hiz, POWER_MILLI, index++, Qfvi_ch);

// *******************************************************
	//check FI to Gate OFF High Z Mode
// *******************************************************
		//hw.vi->force_v(Qfvi_Gate_ch, 0.0, 10.0, -0.5, 0.5); //set qfvi Qfvi_ch irange to 5a iclamps to imax 5a imin -5a
		hw.vi->force_i(Qfvi_Gate_ch, force_current, 0.5, -ours->Force_Voltage, 10.0); //set qfvi Qfvi_ch to fi force_current max r5a
		hw.vi->gate_on(Qfvi_Gate_ch); //gate qfvi Qfvi_ch on

		UF.Timer.Delay(0.001); //wait(1ms)
		hw.vi->gate_off(Qfvi_Gate_ch); //gate qfvi Qfvi_ch off

		UF.Timer.Delay(0.001); //wait(1ms)        
		hw.vi->measure_current(Qfvi_ch, measi_hiz, 200e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_force_t1

		smartDatalog(measi_hiz, POWER_MILLI, index++, Qfvi_ch);

// *******************************************************
	//Reset Hardware
// *******************************************************
		// Reset Source Channel
		hw.vi->force_v(Qfvi_ch, 0.0, 10.0, -0.5, 0.5); //set qfvi Qfvi_ch irange to 5a iclamps to imax 5a imin -5a
		hw.vi->gate_off(Qfvi_ch); //gate qfvi Qfvi_ch off
		hw.vi->disconnect(pin_group.QFVI_CHAN1); //disconnect qfvi Qfvi_ch

		// Setup Gate OFF mode Channel
		hw.vi->force_v(Qfvi_Gate_ch, 0.0, 10.0, -0.5, 0.5); //set qfvi Qfvi_ch irange to 5a iclamps to imax 5a imin -5a
		hw.vi->gate_off(Qfvi_Gate_ch); //gate qfvi Qfvi_ch off
		hw.vi->disconnect(pin_group.QFVI_CHAN2); //disconnect qfvi Qfvi_ch
       
	hw.relay->open(pin.CBIT7);//connect QFVI 1 in series w QFVI 2
	hw.relay->open(pin.CBIT2);//connect QFVI 2 to Gnd
}
