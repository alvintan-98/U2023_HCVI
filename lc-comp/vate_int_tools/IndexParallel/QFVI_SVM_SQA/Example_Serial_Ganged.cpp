//==============================================================================
// Example_Serial_Ganged.cpp (User function)
//
//	void Example_Serial_Ganged_user_init(test_function& func)
//	void Example_Serial_Ganged(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Example_Serial_Ganged.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Example_Serial_Ganged_user_init(test_function& func)
{
	Example_Serial_Ganged_params *ours;
	ours = (Example_Serial_Ganged_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Example_Serial_Ganged(test_function& func)
{
	// The two lines below must be the first two in the function.
	Example_Serial_Ganged_params *ours;
	ours = (Example_Serial_Ganged_params *)func.params;

////////////////////////////QFVI_Series//////////////////////////////////

    int index;
	int NumSamples = 10;
	//QFVI_CHANNEL_e ch;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	double credit = 0; 
	double time = 0;
	char name[256];
	char t_name[256];

	double LLIMIT_V, ULIMIT_V;
	double LLIMIT_I, ULIMIT_I;

	#define LOAD_R 44
 
	//hw.CBITS->initialize(alias.CBITS_23);
	hw.vi->set_gate_off_mode(pin.VSUPPLY_HF, VI_GATE_OFF_LOW_Z);
	hw.vi->set_gate_off_mode(pin_group.QFVI3_ALL_pins, VI_GATE_OFF_LOW_Z);
	hw.vi->gate_off(pin.VSUPPLY_HF);								// gate qfvi off
	hw.vi->gate_off(pin_group.QFVI3_ALL_pins);								// gate qfvi off
	//hw.vi->disable_alarm_checking();

    index = 1;
	LLIMIT_V = ours->Force_V * 0.97;
	ULIMIT_V = ours->Force_V * 1.03;
	LLIMIT_I = ours->Force_V / LOAD_R * 0.97;
	ULIMIT_I = ours->Force_V / LOAD_R * 1.03;

    msDouble v_chan1(pin.VSUPPLY_HF, NumSamples);
	msDouble i_chan1(pin.VSUPPLY_HF, NumSamples);

	//Ch 1 Master; Ch 2, 3, 4 Slaves
	//Closing relays to make configuration possible 
	hw.vi->connect(pin_group.QFVI3_ALL_pins);
	hw.relay->close(pin.CBIT7); //Connect QFVI Chans 1 - 2
	hw.relay->close(pin.CBIT3); //Connect Chan 2 - 3 
    hw.relay->close(pin.CBIT5); //Connect Chan 3 - 4 
    hw.relay->close(pin.CBIT6); //Connect QFVI Chan 4 LF to GND Reference  
    UF.Timer.Delay(0.002); //wait(2ms)
    
	hw.vi->configure(pin.VSUPPLY_HF, 240, 0.5);			// Set qfvi to ganged mode vmax 240V imax 5A 
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin.VSUPPLY_HF);
	hw.vi->set_power_region(pin.VSUPPLY_HF, -4, 240);	// Set qfvi rails to min -1V max 240V
	//hw.vi->set_gate_off_mode(pin.VSUPPLY_HF, VI_GATE_OFF_LOW_Z);
	hw.vi->set_bandwidth(pin.VSUPPLY_HF, bandwidth);	// Set qfvi bandwidth to 80KHz
	hw.QFVI->set_sample_period(alias.QFVI_F3_L14, QFVI_CH_1, SampleRate);
	hw.vi->force_v(pin.VSUPPLY_HF, 0.0, 240.0, -5.0, 5.0);	// Set qfvi Qfvi_ch1 irange to r5a iclamps to imax 5a imin -5a         
	hw.vi->clear_alarm_status(pin.VSUPPLY_HF);				// Clear qfvi Qfvi_ch1 alarms   

	// Check to Verify that the QFVI is Ready
    msBool status(pin.VSUPPLY_HF);
	hw.vi->is_instrument_ready(pin.VSUPPLY_HF, 100e-3, status);
	if (status == 0)
	{
		UF.Common.GetPinName(pin.VSUPPLY_HF, 11, name);
		sprintf(t_name, " %s: instrument is not ready",name);
		UF.Common.InfoMessage(t_name);
	}
	else
	{
		hw.vi->clear_alarm_status(pin.VSUPPLY_HF);
		hw.vi->force_v(pin.VSUPPLY_HF, ours->Force_V, 240, -5.0, 5.0); //set qfvi to fv

		hw.vi->gate_on(pin.VSUPPLY_HF);									// Gate qfvi on
		UF.Timer.Delay(2.0e-3); 
		hw.vi->measure_voltage(pin.VSUPPLY_HF, v_chan1, 0.0065, 240);	// Measure qfvi voltage for X samples v_chan1
                 
		hw.vi->measure_current(pin.VSUPPLY_HF, i_chan1,0.0000001 );		// Measure qfvi current for X samples i_chan1 
		hw.vi->force_v(pin.VSUPPLY_HF, 0.0, 240, -0.5, 0.5);			// Set qfvi to fv 0.0
		hw.vi->gate_off(pin.VSUPPLY_HF);								// gate qfvi off
		hw.vi->clear_alarm_status(pin.VSUPPLY_HF);

		// Datalog
		UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LLIMIT_V, ULIMIT_V);
		UF.DataLog.smartDatalog(v_chan1, POWER_UNIT, index++, pin.VSUPPLY_HF);

		UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LLIMIT_I, ULIMIT_I);
		UF.DataLog.smartDatalog(i_chan1, POWER_UNIT, index, pin.VSUPPLY_HF);		        
	}	// End of Board Status

	hw.vi->configure(pin.VSUPPLY_HF, 60, 5);	// set qfvi all channels independent 
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin.VSUPPLY_HF);

	hw.relay->open(pin.CBIT7);					// Reset Loadboard relays
	hw.relay->open(pin.CBIT3);
	hw.relay->open(pin.CBIT5);
	hw.relay->open(pin.CBIT6);
}
