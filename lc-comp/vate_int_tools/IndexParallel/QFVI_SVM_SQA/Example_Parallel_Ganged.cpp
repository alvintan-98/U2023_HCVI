//==============================================================================
// Example_Parallel_Ganged.cpp (User function)
//
//	void Example_Parallel_Ganged_user_init(test_function& func)
//	void Example_Parallel_Ganged(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Example_Parallel_Ganged.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Example_Parallel_Ganged_user_init(test_function& func)
{
	Example_Parallel_Ganged_params *ours;
	ours = (Example_Parallel_Ganged_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Example_Parallel_Ganged(test_function& func)
{
	// The two lines below must be the first two in the function.
	Example_Parallel_Ganged_params *ours;
	ours = (Example_Parallel_Ganged_params *)func.params;

    int index;
	int NumSamples = 10;
	//QFVI_CHANNEL_e ch;
	double bandwidth = 80e3;
	double SampleRate = 5.0e-6;
	double PulseTime = 10.0e-3;
	double credit = 0; 
	double time = 0;
	char name[256];
	char t_name[256];

	double LLIMIT_V, ULIMIT_V;
	double LLIMIT_I, ULIMIT_I;

	#define LOAD_R 6

    // Set Limits based on input Current and Load   
	index = 1;
	LLIMIT_V = ours->ForceI * LOAD_R * 0.97;
	ULIMIT_V = ours->ForceI * LOAD_R * 1.03;
	LLIMIT_I = ours->ForceI * 0.97;
	ULIMIT_I = ours->ForceI * 1.03;

	// Initialize Loadboard Relays and QFVI Channels
	//hw.CBITS->initialize(alias.CBITS_23);
	hw.vi->disable_alarm_checking();
	hw.vi->gate_off(pin_group.QFVI4_ALL_pins);

	hw.vi->force_v(pin_group.QFVI4_ALL_pins, 0.0, 60.0, 0, 0.5); // Set qfvi to benign state             
	hw.vi->connect(pin_group.QFVI4_ALL_pins);

	// Declare Measurement Variables
	msDouble v_chan1(pin.QFVI4_CH1_HF, NumSamples);
	msDouble i_chan1(pin.QFVI4_CH1_HF, NumSamples);
    msBool   status(pin.QFVI4_CH1_HF);

// ---------------------------------------------------------------------------------------------------
// Ch 1 Master; Ch 6,7,8 Slaves in parallel    
// ---------------------------------------------------------------------------------------------------
    hw.relay->close(pin.CBIT10);						// Connect QFVI Channels in parallel
	hw.relay->close(pin.CBIT15);
  
    hw.vi->configure(pin.QFVI4_CH1_HF, 60, 20);			// Set qfvi Channels to ganged vmax 60V imax 20A 
	hw.vi->disable_alarm_checking();
	hw.vi->set_power_region(pin.QFVI4_CH1_HF, -1, 60);
	hw.QFVI->set_sample_period(alias.QFVI_F4_L13, QFVI_CH_1, SampleRate);
	hw.vi->set_bandwidth(pin.QFVI4_CH1_HF, bandwidth);	// Set qfvi bandwidth to 80KHz  

	hw.vi->force_i(pin.QFVI4_CH1_HF, 0.0, 20, 0, 60);	//Set qfvi irange to imax 20A 
	hw.vi->clear_alarm_status(pin.QFVI4_CH1_HF);

	// Check to Verify that the QFVI is Ready for Gate Pulse
	hw.vi->setup_gate(pin.QFVI4_CH1_HF, 60, 60, ours->ForceI, 20, PulseTime);	// Setup pulse mode
	hw.vi->is_instrument_ready(pin.QFVI4_CH1_HF, 80e-3, status);				// Verify enough credit and rails ready
	if (status == 0)
	{
		UF.Common.GetPinName(pin.QFVI4_CH1_HF, 11, name);
		sprintf(t_name, " %s: instrument is not ready",name);
		UF.Common.InfoMessage(t_name);
	}
	else
	{
		// Execute Current Pulse 
		hw.vi->force_i(pin.QFVI4_CH1_HF, ours->ForceI, 20.0, 0, 60);				// set qfvi to fi
		hw.vi->gate_on(pin.QFVI4_CH1_HF);											// Gate qfvi on for pulse duration
		UF.Timer.Delay(1.0e-3);
		hw.vi->measure_current(pin.QFVI4_CH1_HF, i_chan1, 1.0e-6);					// Measure qfvi current for X samples
		hw.vi->measure_voltage(pin.QFVI4_CH1_HF, v_chan1, 0, 60 );					// Measure qfvi voltage for X samples
		UF.Timer.Delay(0.1);	    
		hw.vi->force_i(pin.QFVI4_CH1_HF, 0.0, 20.0, 0, 60);							//set qfvi to fi 0.0ma		             
 
		hw.vi->gate_off(pin.QFVI4_CH1_HF); //gate qfvi Qfvi_ch5 off
		UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LLIMIT_V, ULIMIT_V);
		UF.DataLog.smartDatalog(v_chan1, POWER_UNIT, index++, pin.QFVI4_CH1_HF);
		UF.DataLog.SetSubtestLimitMinMaxDouble(index, 1, 1, LLIMIT_I, ULIMIT_I);
		UF.DataLog.smartDatalog(i_chan1, POWER_UNIT, index, pin.QFVI4_CH1_HF);
	}

	hw.vi->configure(pin.QFVI4_CH1_HF, 60, 5);	// set qfvi all channels independent
	hw.vi->disable_alarm_checking();
	hw.vi->disconnect(pin_group.QFVI4_ALL_pins);
}
