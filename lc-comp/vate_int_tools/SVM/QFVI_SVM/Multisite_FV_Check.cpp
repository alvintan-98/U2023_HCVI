//==============================================================================
// Multisite_FV_Check.cpp (User function)
//
//	void Multisite_FV_Check_user_init(test_function& func)
//	void Multisite_FV_Check(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Multisite_FV_Check.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Multisite_FV_Check_user_init(test_function& func)
{
	Multisite_FV_Check_params *ours;
	ours = (Multisite_FV_Check_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Multisite_FV_Check(test_function& func)
{
	// The two lines below must be the first two in the function.
	Multisite_FV_Check_params *ours;
	ours = (Multisite_FV_Check_params *)func.params;

	#define NUM_Test_Chans 4

    int index; // Qfvi_ch, Qfvi_ch_connect;
	int NumSamples = 100;
//	double Llimit, Ulimit;
	QFVI_CHANNEL_e ch;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	double credit = 0; 
	double time = 0;
	msDouble Meas_Current(pin.VSUPPLY_HF, NumSamples);
	msDouble Impedance(pin.VSUPPLY_HF, NumSamples);

	//DataLog("Multisite FV Test"); 
	//hw.QFVI->initialize(alias.QFVI_F3_L14);
	hw.vi->disable_alarm_checking();

	hw.vi->force_v(pin.VSUPPLY_HF, 0.0, 60.0, -50.0e-3, 50.0e-3);//set qfvi Qfvi_ch to fv 60.0v max r60v; irange to r5ua iclamps to imax 5ua imin -5ua;
	UF.Timer.Delay(2.0e-3);
	hw.relay->close(pin.SS_LoadR_Relay);
	UF.Timer.Delay(2.0e-3);

	for(int i = 1; i <= NUM_Test_Chans; i++)
	{
		if(i == 1)
		{
			ch = QFVI_CH_1;
			hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 15.1
		    //Qfvi_ch = pin.QFVI_CH1_HF;
			//Qfvi_ch_connect  = pin_group.QFVI_CHAN1;//Qfvi_ch  = QFVI_9
		    index = 1;
	    }
	    else if(i == 2)
	    {
			ch = QFVI_CH_2;
			hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate); // 15.1
			//Qfvi_ch = pin.QFVI_CH2_HF;
		    //Qfvi_ch_connect  = pin_group.QFVI_CHAN2;//Qfvi_ch  = QFVI_10
	    }
	    else if(i == 3)
	    {
			ch = QFVI_CH_3;
			hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate);
			//Qfvi_ch = pin.QFVI_CH3_HF;
		    //Qfvi_ch_connect  = pin_group.QFVI_CHAN3;//Qfvi_ch  = QFVI_11
	    }
	    else
	    {
			ch = QFVI_CH_4;
			hw.QFVI->set_sample_period(alias.QFVI_F3_L14, ch, SampleRate);
			//Qfvi_ch = pin.QFVI_CH4_HF;
		    //Qfvi_ch_connect  = pin_group.QFVI_CHAN4;//Qfvi_ch  = QFVI_12
	    }

	}

	hw.vi->set_power_region(pin.VSUPPLY_HF, -1, 60); //set qfvi Qfvi_ch rails to min -1V max 60V;
	hw.vi->connect(pin_group.VSUPPLY);//connect qfvi Qfvi_ch remote; 
	UF.Timer.Delay(0.002); //wait(2ms);
	    //hw.vi->force_i(Qfvi_ch, 5e-6, 5e-6, -1.0, 60.0); //set qfvi Qfvi_ch vrange to r60v vclamps to vmax 60v vmin -1v;irange to r5ua
		//hw.vi->set_dc(Qfvi_ch, 0.0, 60.0, 5.0e-6, 5.0e-6);//gate qfvi Qfvi_ch on;iclamps to imax 5ua imin -5ua;
	hw.vi->set_bandwidth(pin.VSUPPLY_HF, bandwidth); //set qfvi Qfvi_ch bandwidth to 80KHz;
	
	hw.vi->set_dc(pin.VSUPPLY_HF, ours->Force_Voltage, 60.0, 500.0e-3, 500.0e-3);//gate qfvi Qfvi_ch on;iclamps to imax 5ua imin -5ua;
	UF.Timer.Delay(0.002); //wait(2ms)        
 
	hw.vi->measure_current(pin.VSUPPLY_HF, Meas_Current, 200e-6); //measure qfvi Qfvi_ch for 10 samples every 5.1us averaged into i_force_t2

	//SetSubtestLimitMinMaxDouble(index, 1, 1, Llimit, Ulimit);
	smartDatalog(Meas_Current, POWER_MILLI, index, pin.VSUPPLY_HF);

index += 1;
Impedance = 1.1;
Impedance = ours->Force_Voltage/Meas_Current;

	smartDatalog(Impedance, POWER_UNIT, index, pin.VSUPPLY_HF);

// *******************************************************
	//Reset Hardware
// *******************************************************
	hw.vi->force_v(pin.VSUPPLY_HF, 0.0, 60.0, -5.0e-6, 5.0e-6);//set qfvi Qfvi_ch to fv 60.0v max r60v; irange to r5ua iclamps to imax 5ua imin -5ua;
	UF.Timer.Delay(2.0e-3);
	hw.relay->open(pin.SS_LoadR_Relay); //close digital cbit FX_CBIT16;
	UF.Timer.Delay(2.0e-3);

}
