//==============================================================================
// Meas_Verify_External.cpp (User function)
//
//	void Meas_Verify_External_user_init(test_function& func)
//	void Meas_Verify_External(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Meas_Verify_External.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Meas_Verify_External_user_init(test_function& func)
{
	Meas_Verify_External_params *ours;
	ours = (Meas_Verify_External_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Meas_Verify_External(test_function& func)
{
	// The two lines below must be the first two in the function.
	Meas_Verify_External_params *ours;
	ours = (Meas_Verify_External_params *)func.params;

	msDouble MH_ML_result_100V(pin.VSX1_MH_A,10);
	msDouble MH_ML_result_50V(pin.VSX1_MH_A,10);
	msDouble MH_ML_result_0V(pin.VSX1_MH_A,10);
	msDouble DVM_verify_result_100V(pin.VSX1_MH_A, 1);
	msDouble DVM_verify_result_50V(pin.VSX1_MH_A, 1);
	msDouble DVM_verify_result_0V(pin.VSX1_MH_A, 1);
	msBool	 vsx_status_a (pin.VSX1_F_A,1);
	double	 result;

	//vsx_status_a = VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA,pin_group.ALL_MA); //single pin for board init, pins to connect 

	hw.vi->set_bandwidth(pin.VSX1_F_A, 800);

	hw.vi->connect(pin.VSX1_F_A);
	hw.vi->connect(pin.VSX1_MH_A);
	hw.vi->connect(pin.VSX1_ML_A);

	hw.relay->close(pin.k105_205);
	hw.relay->close(pin.U103_203);
	hw.relay->close(pin.U104_204);
	hw.relay->close(pin.k1_2);
	//hw.relay->close(pin.k3_4);
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(pin.VSX1_F_A, 100, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_diff_voltage(pin.VSX1_MH_A, pin.VSX1_ML_A, MH_ML_result_100V, 125, 200e-6);
	
	result = 5;
	dc_voltage_read(&result);	// measure again using the DVM into DVM_verify_result_100V
	DVM_verify_result_100V.set_site_pin_sample_value(1, pin.VSX1_MH_A, 1, result);

	hw.vi->force_v(pin.VSX1_F_A, 50, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_diff_voltage(pin.VSX1_MH_A, pin.VSX1_ML_A, MH_ML_result_50V, 125, 200e-6);
	// measure again using the DVM into DVM_verify_result_50V

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_diff_voltage(pin.VSX1_MH_A, pin.VSX1_ML_A, MH_ML_result_0V, 125, 200e-6);
	// measure again using the DVM into DVM_verify_result_0V

	hw.vi->gate_off(pin.VSX1_F_A);

	hw.relay->open(pin.k105_205);
	hw.relay->open(pin.U103_203);
	hw.relay->open(pin.U104_204);
	hw.relay->open(pin.k1_2);
	//hw.relay->open(pin.k3_4);

	//HVSX_EOT(pin_group.ALL_FB,pin_group.ALL_MB,pin_group.ALL_CBITS);

	smartDatalog(MH_ML_result_100V, POWER_UNIT, 1, pin.VSX1_MH_A, DATALOG_AVG, 7); 
	smartDatalog(DVM_verify_result_100V, POWER_UNIT, 2, pin.VSX1_MH_A, DATALOG_AVG, 7); 
	smartDatalog(MH_ML_result_50V, POWER_UNIT, 3, pin.VSX1_MH_A, DATALOG_AVG, 7); 
	//smartDatalog(DVM_verify_result_50V, POWER_UNIT, 4, pin.VSX1_MH_A, DATALOG_AVG, 7); 
	smartDatalog(MH_ML_result_0V, POWER_UNIT, 5, pin.VSX1_MH_A, DATALOG_AVG, 7); 
	//smartDatalog(DVM_verify_result_0V, POWER_UNIT, 6, pin.VSX1_MH_A, DATALOG_AVG, 7); 

}
