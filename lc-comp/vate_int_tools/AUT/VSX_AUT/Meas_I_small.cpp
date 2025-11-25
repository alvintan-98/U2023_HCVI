Administrator//==============================================================================
// Meas_I_small.cpp (User function)
//
//	void Meas_I_small_user_init(test_function& func)
//	void Meas_I_small(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Meas_I_small.h"

// !!!! User #includes and externs can be placed between the comments
double saved_i[4] ={0.0,0.0,0.0,0.0};
// !!!!

// *************************************************************************

void Meas_I_small_user_init(test_function& func)
{
	Meas_I_small_params *ours;
	ours = (Meas_I_small_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Meas_I_small(test_function& func)
{
	 // Site 2 must be disabled to run !
	// The two lines below must be the first two in the function.
	Meas_I_small_params *ours;
	ours = (Meas_I_small_params *)func.params;

	int test_no = 1;
	int j = 0;
	double raw_i[4];

	msDouble meas_v_hf_internal(pin.VSX1_F_B, 100);
	msDouble meas_i_internal(pin.VSX1_F_B, 100);
	msDouble meas_v_hf(pin.VSX1_F_B, 100);
	msDouble meas_i(pin.VSX1_F_B, 100);

//	msDouble saved_i(pin.VSX1_F_B,1);
	msDouble nulled_i(pin.VSX1_F_B,1);

	msBool	 vsx_state (pin.VSX1_F_B,1);
	hw.vi->is_instrument_ready(pin.VSX1_F_B,3,vsx_state);
	
	hw.vi->disable_alarm_checking();
	hw.vi->set_bandwidth(pin.VSX1_F_B, 800);
	hw.vi->disconnect(pin.VSX1_F_B);
	UF.Timer.Delay(2e-3);

	hw.vi->force_v(pin.VSX1_F_B, ours->F_Voltage, ours->F_Voltage);
	UF.Timer.Delay(5e-3);

	hw.vi->measure_voltage(pin.VSX1_F_B, meas_v_hf_internal, 1e-3);
	hw.vi->measure_current(pin.VSX1_F_B, meas_i_internal,1e-3,20e-6);

	hw.vi->force_v(pin.VSX1_F_B,0.0, 100.0);
	UF.Timer.Delay(2e-3);

	hw.vi->connect(pin.VSX1_F_B);
	UF.Timer.Delay(2e-3);

	hw.vi->force_v(pin.VSX1_F_B, ours->F_Voltage, ours->F_Voltage);
	UF.Timer.Delay(ours->Soak_Time);

	hw.vi->measure_voltage(pin.VSX1_F_B, meas_v_hf, 1e-3);
	hw.vi->measure_current(pin.VSX1_F_B, meas_i,1e-3,200e-6);

	UF.Timer.Delay(1e-3);
			
	hw.vi->force_v(pin.VSX1_F_B,0.0, 100.0);
	UF.Timer.Delay(1e-3);

	hw.vi->disconnect(pin.VSX1_F_B);

	if (!ours->Apply_Nulling) {
		saved_i[0] = 0.0;
		saved_i[1] = 0.0;
		saved_i[2] = 0.0;
		saved_i[3] = 0.0;
	}

	raw_i[0] = 0.0;
	meas_i.get_avg(2,pin.VSX1_F_B,&raw_i[1]);
	meas_i.get_avg(3,pin.VSX1_F_B,&raw_i[2]);
	meas_i.get_avg(4,pin.VSX1_F_B,&raw_i[3]);

	nulled_i.set_site_pin_value(2,pin.VSX1_F_B,(raw_i[1]-saved_i[1]));
	nulled_i.set_site_pin_value(3,pin.VSX1_F_B,(raw_i[2]-saved_i[2]));
	nulled_i.set_site_pin_value(4,pin.VSX1_F_B,(raw_i[3]-saved_i[3]));

	smartDatalog(meas_v_hf_internal, POWER_UNIT, test_no, pin.VSX1_F_B);
	smartDatalog(meas_i_internal, POWER_NANO, ++test_no, pin.VSX1_F_B);
	smartDatalog(meas_v_hf, POWER_UNIT, ++test_no, pin.VSX1_F_B);
	smartDatalog(meas_i, POWER_NANO, ++test_no, pin.VSX1_F_B);

	if (ours->Apply_Nulling){
		smartDatalog(nulled_i, POWER_NANO, ++test_no, pin.VSX1_F_B);
	}

	if (!ours->Apply_Nulling) {
		meas_i.get_avg(2,pin.VSX1_F_B,&saved_i[1]);
		meas_i.get_avg(3,pin.VSX1_F_B,&saved_i[2]);
		meas_i.get_avg(4,pin.VSX1_F_B,&saved_i[3]);
	}

}
