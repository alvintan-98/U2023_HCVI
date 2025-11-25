//==============================================================================
// disconnect.cpp (User function)
//
//	void disconnect_user_init(test_function& func)
//	void disconnect(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "disconnect.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void disconnect_user_init(test_function& func)
{
	disconnect_params *ours;
	ours = (disconnect_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void disconnect(test_function& func)
{
	// The two lines below must be the first two in the function.
	disconnect_params *ours;
	ours = (disconnect_params *)func.params;
////////////////////////////////////////////////////////////////////////////////////////
//	Connect channel
//	Force any voltage value
//  Connect and disconnect inputs
//	Measure average voltage on the ForceA, MeasHi and MeasLo pins.
//	Measure multiple samples.
//	Measure with defined range and without range definition
/////////////////////////////////////////////////////////////////////////////////////////
	//printf("\n disconnect\n");
	int test_no = 1;
	msDouble meas_v_hv(pin_group.ForceHi, 10);
	msDouble meas_v_mh(pin_group.MeasHi, 10);
	msDouble meas_v_ml(pin_group.MeasLo, 10);
	msDouble force_v(pin_group.ForceHi, 10);
	msDouble meas_FM(pin_group.ForceAndMeas, 10);
	double v_range;
	msBool   status(pin_group.ForceHi);
	char     msg[256] = {0};
	double settlingTime = 10e-3;
	double holdoff = 500e-6;
	//stop_message = true;
	hw.vi->disable_alarm_checking();

	hw.vi->clear_alarm_status();
	hw.vi->set_bandwidth(pin_group.ForceHi, 200);
	UF.Timer.Delay(1);
	hw.vi->connect(pin_group.ForceAndMeas);
	hw.dig->stop();
	hw.dig->release_all_waveforms(pin_group.ForceAndMeas);

	UF.Timer.Delay(settlingTime);
	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
		//1-2.
		force_v = 100.0; 
		v_range = 125.0;
		hw.vi->force_v(pin_group.ForceHi,force_v, v_range);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceAndMeas, meas_FM, holdoff,v_range);
		//hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, holdoff,v_range);
		smartDatalog(meas_FM, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_FM, POWER_UNIT, test_no++, pin.FH_2);
		//3-4
		//UF.Timer.Delay(settlingTime);
		//		hw.vi->measure_voltage(pin_group.MeasHi, meas_v_mh, holdoff,v_range);
		smartDatalog(meas_FM, POWER_UNIT, test_no++, pin.MH_1);
		smartDatalog(meas_FM, POWER_UNIT, test_no++, pin.MH_2);
		//5-6
		//UF.Timer.Delay(settlingTime);
		//hw.vi->measure_voltage(pin_group.MeasLo, meas_v_ml, holdoff,v_range);
		smartDatalog(meas_FM, POWER_UNIT, test_no++, pin.ML_1);
		smartDatalog(meas_FM, POWER_UNIT, test_no++, pin.ML_2);
		//w.vi->connect(pin_group.ForceHi);
		hw.dig->disconnect(pin_group.MeasLo);

		//7-8
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, holdoff,v_range);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//9-10
		hw.vi->measure_voltage(pin_group.MeasHi, meas_v_mh, holdoff,v_range);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_1);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_2);
		//11-12
		
		hw.vi->measure_voltage(pin_group.MeasLo, meas_v_ml, holdoff,v_range);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_1);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_2);
		//13-14
		hw.dig->disconnect(pin_group.MeasHi);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, holdoff,v_range);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//15-16
		
		hw.vi->measure_voltage(pin_group.MeasHi, meas_v_mh, holdoff,v_range);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_1);
		smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_2);
		//17-18
	
		hw.vi->measure_voltage(pin_group.MeasLo, meas_v_ml, holdoff,v_range);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_1);
		smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_2);
		//
		hw.vi->force_v(pin_group.ForceHi,0);
		hw.dig->disconnect(pin_group.ForceAndMeas);
	}
	else
	{
		{
			sprintf(msg, "Disconnect. Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.dig->disconnect(pin_group.ForceAndMeas);
	}
	
}
