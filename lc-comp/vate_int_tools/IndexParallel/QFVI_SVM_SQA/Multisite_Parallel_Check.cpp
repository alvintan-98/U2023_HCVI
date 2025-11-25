//==============================================================================
// Multisite_Parallel_Check.cpp (User function)
//
//	void Multisite_Parallel_Check_user_init(test_function& func)
//	void Multisite_Parallel_Check(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Multisite_Parallel_Check.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Multisite_Parallel_Check_user_init(test_function& func)
{
	Multisite_Parallel_Check_params *ours;
	ours = (Multisite_Parallel_Check_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Multisite_Parallel_Check(test_function& func)
{
	// The two lines below must be the first two in the function.
	Multisite_Parallel_Check_params *ours;
	ours = (Multisite_Parallel_Check_params *)func.params;

    int index; // , Qfvi_ch1, Qfvi_ch2, Qfvi_ch3, Qfvi_ch4;
	int NumSamples = 100;
	//QFVI_CHANNEL_e ch;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	//double ForceCurrent = 0.25;	// A
	double LoadR = 12.0;		// Ohms
	double VRange = 1.0;
	double credit = 0; 
	double time = 0;
	char name[256];
	char t_name[256];

	//double LLimitIMax = ForceCurrent * 0.95;		// A
    //double ULimitImax = ForceCurrent * 1.05; 
    //double LLimitVMax = ForceCurrent * LoadR * 0.95;	// V
    //double ULimitVmax = ForceCurrent * LoadR * 1.05;

    msDouble Meas_Imax(pin.VSUPPLY_DPAR_HF, NumSamples);
    msDouble Meas_Vmax(pin.VSUPPLY_DPAR_HF, NumSamples);

	//dlog_text("Qfvi Dual Site Parallel Test")
	VRange = ours->Force_Current * LoadR;
	index = 1;
	//hw.CBITS->initialize(alias.CBITS_23);
	hw.QFVI->initialize(alias.QFVI_F4_L13);
	hw.vi->disable_alarm_checking();
	hw.vi->connect(pin_group.QFVI4_ALL_pins);
    UF.Timer.Delay(0.2); //wait(200ms)

	hw.QFVI->set_sample_period(alias.QFVI_F4_L13, QFVI_CH_1, SampleRate);
	hw.QFVI->set_sample_period(alias.QFVI_F4_L13, QFVI_CH_2, SampleRate);
	hw.QFVI->set_sample_period(alias.QFVI_F4_L13, QFVI_CH_3, SampleRate);
	hw.QFVI->set_sample_period(alias.QFVI_F4_L13, QFVI_CH_4, SampleRate);
// ---------------------------------------------------------------------------------------------------
//CASE 1 : Ch 5 Master; Ch 6 Slave in parallel OR Ch 7 Master; Ch 8 Slave in parallel
// ---------------------------------------------------------------------------------------------------
	//Closing relays to make configuration possible 
    hw.relay->close(pin.PAR_DUAL_Relay); //close  digital cbit FX_CBIT15
    UF.Timer.Delay(0.002); //wait(2ms)
    
    //hw.vi->configure(pin_group.QFVI4_CH1_CH3, 60, 10); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> to ganged vmax 60V imax 10A    
	//hw.vi->disable_alarm_checking();
	//hw.vi->clear_alarm_status(pin_group.QFVI4_CH1_CH3);
    //hw.vi->set_power_region(pin_group.QFVI4_CH1_CH3, -1, 60); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> rails to min -1V max 60V
	//hw.vi->force_i(pin_group.QFVI4_CH1_CH3, 0.0, 10.0, 0, 60);
	//hw.vi->set_bandwidth(pin.QFVI4_CH1_HF, 80e3); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> bandwidth to 80KHz
	//hw.vi->set_bandwidth(pin.QFVI4_CH3_HF, 80e3); 
 
    hw.vi->configure(pin.VSUPPLY_DPAR_HF, 60, 10); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> to ganged vmax 60V imax 10A    
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin.VSUPPLY_DPAR_HF);
    hw.vi->set_power_region(pin.VSUPPLY_DPAR_HF, -1, 60); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> rails to min -1V max 60V
	hw.vi->force_i(pin.VSUPPLY_DPAR_HF, 0.0, 10.0, 0, 60);
	hw.vi->set_bandwidth(pin.VSUPPLY_DPAR_HF, 80e3); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> bandwidth to 80KHz
	hw.vi->set_gate_off_mode(pin_group.QFVI4_ALL_pins, VI_GATE_OFF_LOW_Z);

	UF.Timer.Delay(0.002);
	hw.vi->set_dc(pin.VSUPPLY_DPAR_HF, 0.0, 60.0, 10, 10); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> vrange to r60v vclamps to vmax 60v vmin 0v 
	hw.vi->gate_off(pin.VSUPPLY_DPAR_HF);       
	
    //set qfvi <:Qfvi_ch5,Qfvi_ch7:> to measure i             
    //gate qfvi <:Qfvi_ch5,Qfvi_ch7:> on
   // UF.Timer.Delay(0.001); //wait(1ms)    
    
    while (credit + 1e-9 < 1 && time < 80e-3)
	{
		time += 100e-6;
		UF.Timer.Delay(0.0001);
		hw.QFVI->get_gate_credit(alias.QFVI_F4_L13, QFVI_CH_1, credit); //wait for qfvi pin.QFVI4_CH1_HF pulse ready;
	}
	if (credit + 1e-9 < 1)
	{
		UF.Common.GetPinName(pin.VSUPPLY_DPAR_HF, 12, name);
		sprintf(t_name, " %s: timed out while waiting for credit",name);
		UF.Common.InfoMessage(t_name);
	}
	else
	{
		credit = 0;
		time = 0;
		while (credit + 1e-9 < 1 && time < 80e-3)
		{
			time += 100e-6;
			UF.Timer.Delay(0.0001);
			hw.QFVI->get_gate_credit(alias.QFVI_F4_L13, QFVI_CH_3, credit); //wait for qfvi pin.QFVI4_CH3_HF pulse ready;
		}
		if (credit + 1e-9 < 1)
		{
			UF.Common.GetPinName(pin.VSUPPLY_DPAR_HF, 12, name);
			sprintf(t_name, " %s: timed out while waiting for credit",name);
			UF.Common.InfoMessage(t_name);
		}
		else
		{

			//hw.vi->force_i(pin.VSUPPLY_DPAR_HF, ForceCurrent, 10.0, 0, 60); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> to fi CASE1_TARGET
			//hw.vi->force_i(pin.VSUPPLY_DPAR_HF, ForceCurrent, 10.0, 0, 60); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> to fi CASE1_TARGET
			hw.vi->force_i(pin.VSUPPLY_DPAR_HF, ours->Force_Current, ours->Force_Current * 1.1, 0, VRange); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> to fi CASE1_TARGET

			hw.vi->clear_alarm_status(pin.VSUPPLY_DPAR_HF);
			hw.vi->gate_on(pin.VSUPPLY_DPAR_HF);  
			//UF.Timer.Delay(0.005); //wait(2.5ms)
			hw.vi->measure_current(pin.VSUPPLY_DPAR_HF, Meas_Imax, 0.0026); //measure qfvi Qfvi_ch5 for 10 samples every 5.1us averaged into i_chan5 
			//hw.vi->measure_current(pin.QFVI4_CH3_HF, i_chan3, 0); //120e-6measure qfvi Qfvi_ch7 for 10 samples every 5.1us averaged into i_chan7 
			//hw.vi->measure_voltage(pin.VSUPPLY_DPAR_HF, Meas_Vmax, 0.0065, 60.0); //py120e-6measure qfvi Qfvi_ch1/3 for 10 samples every 5.1us averaged into v_chan1
			hw.vi->measure_voltage(pin.VSUPPLY_DPAR_HF, Meas_Vmax, 0.0065, VRange); //py120e-6measure qfvi Qfvi_ch1/3 for 10 samples every 5.1us averaged into v_chan1

			hw.vi->force_v(pin.VSUPPLY_DPAR_HF, 0.0, 60.0, -5.0e-6, 5.0e-6);//set qfvi Qfvi_ch to fv 60.0v max r60v; irange to r5ua iclamps to imax 5ua imin -5ua;
			UF.Timer.Delay(0.001); //wait(1ms)

			//hw.vi->force_i(pin.VSUPPLY_DPAR_HF, 0.0, 10.0, 0, 60); //set qfvi <:Qfvi_ch5,Qfvi_ch7:> to fi 0.0ma
			hw.vi->gate_off(pin.VSUPPLY_DPAR_HF); //gate qfvi <:Qfvi_ch5,Qfvi_ch7:> off
			UF.Timer.Delay(0.001); //wait(1ms)

			//SetSubtestLimitMinMaxDouble(index, 1, 1, LLimitIMax, ULimitImax);
			smartDatalog(Meas_Imax, POWER_MILLI, index++, pin.VSUPPLY_DPAR_HF);    
			    
			//SetSubtestLimitMinMaxDouble(index, 1, 1, LLimitVMax, ULimitVmax);
			smartDatalog(Meas_Vmax, POWER_UNIT, index++, pin.VSUPPLY_DPAR_HF);					               
			//UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE1, HIGH_LIMIT_CASE1);
			//UF.DataLog.smartDatalog(i_chan1, POWER_UNIT, index++, pin.QFVI4_CH1_HF); 
			//UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LOW_LIMIT_CASE1, HIGH_LIMIT_CASE1);
			//UF.DataLog.smartDatalog(i_chan3, POWER_UNIT, index++, pin.QFVI4_CH3_HF);
		}
	}

	// Reset 
    hw.relay->open(pin.PAR_DUAL_Relay); //open  digital cbit FX_CBIT15
    UF.Timer.Delay(0.002); //wait(2ms)
 
	hw.vi->configure(pin_group.QFVI4_ALL_pins, 60, 5); //set qfvi  vmax 60V imax 5A
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin_group.QFVI4_ALL_pins);
	hw.vi->set_power_region(pin_group.QFVI4_ALL_pins, -1.0, 60.0);//set qfvi <:Qfvi_ch1,Qfvi_ch3:> rails to min -1V max 120V
	//hw.vi->force_v(pin_group.QFVI4_ALL_pins, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch to fv 0.0v max r60v;

	// Turn Off QFVI Slot3_14
	hw.vi->force_v(pin.QFVI4_CH1_HF, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch to fv 0.0v max r60v;
	hw.vi->force_v(pin.QFVI4_CH2_HF, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch to fv 0.0v max r60v;
	hw.vi->force_v(pin.QFVI4_CH3_HF, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch to fv 0.0v max r60v;
	hw.vi->force_v(pin.QFVI4_CH4_HF, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch to fv 0.0v max r60v;

}


