//==============================================================================
// Multisite_Serial_Check.cpp (User function)
//
//	void Multisite_Serial_Check_user_init(test_function& func)
//	void Multisite_Serial_Check(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Multisite_Serial_Check.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Multisite_Serial_Check_user_init(test_function& func)
{
	Multisite_Serial_Check_params *ours;
	ours = (Multisite_Serial_Check_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Multisite_Serial_Check(test_function& func)
{
	// The two lines below must be the first two in the function.
	Multisite_Serial_Check_params *ours;
	ours = (Multisite_Serial_Check_params *)func.params;

    int index; // , Qfvi_ch1, Qfvi_ch2, Qfvi_ch3, Qfvi_ch4;
	int NumSamples = 100;
	//QFVI_CHANNEL_e ch;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	//double ForceVoltage = 2.0;	// Volts
	double LoadR = 22.0;		// Ohms
	double credit = 0; 
	double time = 0;
	char name[256];
	char t_name[256];

    //#define LLimitIMax //A
	//double LLimitIMax = ForceVoltage / LoadR * 0.9;		// A
    //double ULimitImax = ForceVoltage / LoadR * 1.05; 
    //double LLimitVMax = ForceVoltage * 0.95;	// V
    //double ULimitVmax = ForceVoltage * 1.05;

	//dlog_text("Qfvi Dual Site Series Test")
    index = 1;
	//hw.CBITS->initialize(alias.CBITS_23);
	//hw.QFVI->initialize(alias.QFVI_F3_L14);
	hw.vi->disable_alarm_checking();
                              
    msDouble Meas_Imax(pin.VSUPPLY_DSER_HF, NumSamples);
    msDouble Meas_Vmax(pin.VSUPPLY_DSER_HF, NumSamples);

	//Ch 1 Master; Ch 2 Slave AND Ch 3 Master; Ch 4 Slave
	hw.vi->disconnect(pin.DVI_CH0_F);
	hw.vi->disconnect(pin.DVI_CH0_S);
 	hw.vi->connect(pin_group.QFVI3_ALL_pins);

		//Closing relays to make configuration possible 
		hw.relay->close(pin.SER_STACK_Relay); //close CBIT 7 
		hw.relay->close(pin.SER_SOURCE_Relay); //close CBIT 2

		UF.Timer.Delay(0.002); //wait(2ms) 
		//hw.vi->configure(pin_group.QFVI3_CH1_CH3, 120.0, 5.0);
		//hw.vi->disable_alarm_checking();
		//hw.vi->clear_alarm_status(pin_group.QFVI3_CH1_CH3);//py
		//hw.vi->set_power_region(pin_group.QFVI3_CH1_CH3, -2.0, 120.0);//set qfvi <:Qfvi_ch1,Qfvi_ch3:> rails to min -1V max 120V
		//hw.vi->set_bandwidth(pin_group.QFVI3_CH1_CH3, bandwidth);//set qfvi <:Qfvi_ch1,Qfvi_ch3:> bandwidth to 80KHz
		hw.vi->configure(pin.VSUPPLY_DSER_HF, 120.0, 5.0);
		hw.vi->disable_alarm_checking();
		hw.vi->clear_alarm_status(pin.VSUPPLY_DSER_HF);//py
		hw.vi->set_power_region(pin.VSUPPLY_DSER_HF, -2.0, 120.0);//set qfvi <:Qfvi_ch1,Qfvi_ch3:> rails to min -1V max 120V
		hw.vi->set_bandwidth(pin.VSUPPLY_DSER_HF, bandwidth);//set qfvi <:Qfvi_ch1,Qfvi_ch3:> bandwidth to 80KHz

		hw.vi->force_v(pin.VSUPPLY_DSER_HF, 0.0, 120.0, -5.0, 5.0);//set qfvi <:Qfvi_ch1,Qfvi_ch3:> irange to 5a iclamps to imax 5a imin -5a
		UF.Timer.Delay(0.002); //wait(2ms)
	
		//set qfvi <:Qfvi_ch1,Qfvi_ch3:> to measure v max 120V    
		//set qfvi <:Qfvi_ch1,Qfvi_ch3:> to measure i -- debug
		hw.vi->clear_alarm_status(pin.VSUPPLY_DSER_HF);//clear qfvi <:Qfvi_ch1, Qfvi_ch3:> alarms
		//gate qfvi <:Qfvi_ch1, Qfvi_ch3:> on
	   // hw.vi->gate_on(pin_group.QFVI3_CH1_CH3);//py

		credit = 0;
		time = 0;
		while (credit + 1e-9 < 1 && time < 80e-3)
		{
			time += 100e-6;
			UF.Timer.Delay(0.0001);
			hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, QFVI_CH_1, credit); //wait for qfvi Qfvi_ch pulse ready;
		}
		if (credit + 1e-9 < 1)
		{
			UF.Common.GetPinName(pin.VSUPPLY_DSER_HF, 11, name);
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
				hw.QFVI->get_gate_credit(alias.QFVI_F3_L14, QFVI_CH_3, credit); //wait for qfvi Qfvi_ch pulse ready;
			}
			if (credit + 1e-9 < 1)
			{
				UF.Common.GetPinName(pin.VSUPPLY_DSER_HF, 11, name);
				sprintf(t_name, " %s: timed out while waiting for credit",name);
				UF.Common.InfoMessage(t_name);
			}
			else
			{
				hw.QFVI->set_sample_period(alias.QFVI_F3_L14, QFVI_CH_1 | QFVI_CH_3, SampleRate);
				//hw.vi->force_v(pin_group.QFVI3_CH1_CH3, ForceVoltage, 120, -5, 5); //set qfvi <:Qfvi_ch1,Qfvi_ch3:> to fv CASE3_TARGET
				//hw.vi->gate_on(pin_group.QFVI3_CH1_CH3);//py
				//hw.vi->clear_alarm_status(pin_group.QFVI3_CH1_CH3);//py
				//hw.vi->force_v(pin.VSUPPLY_DSER_HF, ForceVoltage, 120, -5, 5); //set qfvi <:Qfvi_ch1,Qfvi_ch3:> to fv CASE3_TARGET
				hw.vi->force_v(pin.VSUPPLY_DSER_HF, ours->Force_Voltage, ours->Force_Voltage*1.1, -0.5, 0.5); //set qfvi <:Qfvi_ch1,Qfvi_ch3:> to fv CASE3_TARGET

				hw.vi->gate_on(pin.VSUPPLY_DSER_HF);//py
				hw.vi->clear_alarm_status(pin.VSUPPLY_DSER_HF);

				//UF.Timer.Delay(0.0065); //py wait(6.5ms)			                    
				//hw.vi->measure_voltage(pin_group.QFVI3_CH1_CH3, Meas_Vmax, 0.0065, 120.0); //py120e-6measure qfvi Qfvi_ch1/3 for 10 samples every 5.1us averaged into v_chan1
				//hw.vi->measure_voltage(pin.VSUPPLY_DSER_HF, Meas_Vmax, 0.0065, 120.0); //py120e-6measure qfvi Qfvi_ch1/3 for 10 samples every 5.1us averaged into v_chan1
				hw.vi->measure_voltage(pin.VSUPPLY_DSER_HF, Meas_Vmax, 0.0065, ours->Force_Voltage*1.1); //py120e-6measure qfvi Qfvi_ch1/3 for 10 samples every 5.1us averaged into v_chan1

				//set qfvi <:Qfvi_ch1, Qfvi_ch3:> to measure i                            
				//wait(100us)
				//UF.Timer.Delay(0.1);//py
				hw.vi->clear_alarm_status(pin.VSUPPLY_DSER_HF);//py
				//hw.vi->measure_current(pin_group.QFVI3_CH1_CH3, Meas_Imax,0.0000001 ); //py120e-6measure qfvi Qfvi_ch1/3 for 10 samples every 5.1us averaged into i_chan1    
				hw.vi->measure_current(pin.VSUPPLY_DSER_HF, Meas_Imax,0.0000001 ); //py120e-6measure qfvi Qfvi_ch1/3 for 10 samples every 5.1us averaged into i_chan1    

		//Meas_Imax.SaveToFile("VSUPPLY Serial_Current");

				hw.vi->force_v(pin.VSUPPLY_DSER_HF, 0.0, 120.0, -5.0, 5.0);//set qfvi <:Qfvi_ch1,Qfvi_ch3:> to fv 0.0
				//UF.Timer.Delay(0.0025); //py wait(2.5ms)
				hw.vi->gate_off(pin.VSUPPLY_DSER_HF); //gate qfvi <:Qfvi_ch1,Qfvi_ch3:> off
				
				//SetSubtestLimitMinMaxDouble(index, 1, 1, LLimitIMax, ULimitImax);
				smartDatalog(Meas_Imax, POWER_MILLI, index++, pin.VSUPPLY_DSER_HF);    
			    
				//SetSubtestLimitMinMaxDouble(index, 1, 1, LLimitVMax, ULimitVmax);
				smartDatalog(Meas_Vmax, POWER_UNIT, index++, pin.VSUPPLY_DSER_HF);
			    
			}
		}

// Reset
		hw.relay->open(pin.SER_STACK_Relay);	//close CBIT 7 
		hw.relay->open(pin.SER_SOURCE_Relay);	//close CBIT 2
	
		//hw.vi->configure(pin.VSUPPLY_DSER_HF, 60.0, 5.0);
		hw.vi->configure(pin_group.QFVI3_ALL_pins, 60, 5); //set qfvi Qfvi_ch1 to ganged vmax 60V imax 5A
		hw.vi->disable_alarm_checking();
		hw.vi->clear_alarm_status(pin_group.QFVI3_ALL_pins);
		hw.vi->set_power_region(pin_group.QFVI3_ALL_pins, -1.0, 60.0);//set qfvi <:Qfvi_ch1,Qfvi_ch3:> rails to min -1V max 120V
		//hw.vi->set_power_region(pin.VSUPPLY_DSER_HF, -1.0, 60.0);//set qfvi <:Qfvi_ch1,Qfvi_ch3:> rails to min -1V max 120V

	// Turn Off QFVI Slot3_14
		hw.vi->force_v(pin.QFVI_CH1_HF, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch to fv 0.0v max r60v;
		hw.vi->force_v(pin.QFVI_CH2_HF, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch to fv 0.0v max r60v;
		hw.vi->force_v(pin.QFVI_CH3_HF, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch to fv 0.0v max r60v;
		hw.vi->force_v(pin.QFVI_CH4_HF, 0.0, 60.0, -5e-6, 5e-6); //set qfvi Qfvi_ch to fv 0.0v max r60v;

		//hw.QFVI->initialize(alias.QFVI_F3_L14);

}
