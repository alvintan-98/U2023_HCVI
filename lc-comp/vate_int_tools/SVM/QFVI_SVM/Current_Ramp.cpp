//==============================================================================
// Current_Ramp.cpp (User function)
//
//	void Current_Ramp_user_init(test_function& func)
//	void Current_Ramp(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Current_Ramp.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Current_Ramp_user_init(test_function& func)
{
	Current_Ramp_params *ours;
	ours = (Current_Ramp_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Current_Ramp(test_function& func)
{
	// The two lines below must be the first two in the function.
	Current_Ramp_params *ours;
	ours = (Current_Ramp_params *)func.params;

    int index; // Qfvi_ch, Qfvi_ch_connect;
	int NumSamples = 100;

	QFVI_CHANNEL_e ch;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	double ForceCurrent = 0.;
	double StartI = 0.5, StopI = 2.5;
	double Resolution, StepTime, RampOnTime = 20e-3;

	double credit = 0; 
	double time = 0;
	msDouble Meas_Current(pin.VSUPPLY_HF, NumSamples);
	msDouble Impedance(pin.VSUPPLY_HF, NumSamples);

	//DataLog("Current Ramp Test"); 
	//hw.QFVI->initialize(alias.QFVI_F3_L14);
	hw.vi->disable_alarm_checking();

	hw.vi->force_v(pin.VSUPPLY_HF, 0.0, 25.0, -5, 5);//set qfvi Qfvi_ch to fv 60.0v max r60v; irange to r5ua iclamps to imax 5ua imin -5ua;
	UF.Timer.Delay(2.0e-3);
	// 5 ohm
    hw.relay->close(pin.CBIT20); // Channel 1
	hw.relay->close(pin.CBIT31); 
	hw.relay->close(pin.CBIT26); 	
	UF.Timer.Delay(2.0e-3);

	index = 1;
	ch = QFVI_CH_1;
	hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 15.1
	//Qfvi_ch = pin.QFVI_CH1_HF;
	//Qfvi_ch_connect  = pin_group.QFVI_CHAN1;//Qfvi_ch  = QFVI_9
	hw.vi->set_gate_off_mode(pin.VSUPPLY_HF, VI_GATE_OFF_LOW_Z);
	hw.vi->set_power_region(pin.VSUPPLY_HF, -25, 25); //set qfvi Qfvi_ch rails to min -25V max 25V;
	hw.vi->set_bandwidth(pin.VSUPPLY_HF, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz;
	hw.vi->connect(pin_group.VSUPPLY);//connect qfvi Qfvi_ch remote;
	UF.Timer.Delay(0.002); //wait(2ms);
	hw.vi->gate_on(pin.VSUPPLY_HF); //gate qfvi Qfvi_ch on
	UF.Timer.Delay(0.002); //wait(2ms);

	Resolution = (StopI - StartI) / ours->NumSteps;
	StepTime = RampOnTime / ours->NumSteps;
	for(int loop = 1; loop <= ours->NumSteps; loop++)
	{
		ForceCurrent = StartI + (Resolution * (loop-1));
		hw.vi->force_i(pin.VSUPPLY_HF, ForceCurrent, 5, -25.0, 25.0);
		//hw.vi->force_i(pin.VSUPPLY_HF, 0.1, 5, -25.0, 25.0);
		UF.Timer.Delay(StepTime);         
		//hw.vi->force_v(pin.VSUPPLY_HF, 1.0, 60.0, -5.0, 5.0);//set qfvi
	}
 	hw.vi->measure_current(pin.VSUPPLY_HF, Meas_Current, 0e-6); //measure qfvi Qfvi_ch      
	hw.vi->force_v(pin.VSUPPLY_HF, 0.0, 60.0, -5.0e-3, 5.0e-3);//set qfvi Qfvi_ch to fv 0.0v 

	//SetSubtestLimitMinMaxDouble(index, 1, 1, Llimit, Ulimit);
	smartDatalog(Meas_Current, POWER_MILLI, index, pin.VSUPPLY_HF);

// *******************************************************
	//Reset Hardware
// *******************************************************
	hw.vi->force_v(pin.VSUPPLY_HF, 0.0, 60.0, -5.0e-6, 5.0e-6);//set qfvi Qfvi_ch to fv 60.0v max r60v; irange to r5ua iclamps to imax 5ua imin -5ua;
	UF.Timer.Delay(2.0e-3);
    hw.relay->open(pin.CBIT21);
	hw.relay->open(pin.CBIT31); 
	hw.relay->open(pin.CBIT26);
	UF.Timer.Delay(2.0e-3);
	hw.vi->gate_off(pin.VSUPPLY_HF); //gate qfvi Qfvi_ch off



}
