//==============================================================================
// Diff_Meas_MH_ML.cpp (User function)
//
//	void Diff_Meas_MH_ML_user_init(test_function& func)
//	void Diff_Meas_MH_ML(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Diff_Meas_MH_ML.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Diff_Meas_MH_ML_user_init(test_function& func)
{
	Diff_Meas_MH_ML_params *ours;
	ours = (Diff_Meas_MH_ML_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Diff_Meas_MH_ML(test_function& func)
{
	// The two lines below must be the first two in the function.
	Diff_Meas_MH_ML_params *ours;
	ours = (Diff_Meas_MH_ML_params *)func.params;

	msDouble MH_ML_result_125V(pin.VSX1_MH_A, 10);
	msDouble MH_ML_result_250V(pin.VSX1_MH_A, 10);
	msDouble MH_ML_result_625V(pin.VSX1_MH_A, 10);
	msDouble MH_ML_result_1250V(pin.VSX1_MH_A, 10);
	msBool	 vsx_status_a (pin.VSX1_F_A,1);

	//vsx_status_a = VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA, pin_group.ALL_MA); //single pin for board init, pins to connect 

	hw.vi->set_bandwidth(pin.VSX1_F_A, 800);
	hw.vi->connect(pin.VSX1_F_A);
	hw.vi->connect(pin.VSX1_MH_A);
	hw.vi->connect(pin.VSX1_ML_A);

	hw.relay->close(pin.k105_205);
	hw.relay->close(pin.U103_203);
	hw.relay->close(pin.U104_204);
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(pin.VSX1_F_A, 125, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_diff_voltage(pin.VSX1_MH_A, pin.VSX1_ML_A, MH_ML_result_125V, 125, 200e-6);

	hw.vi->force_v(pin.VSX1_F_A, 250, 250, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_diff_voltage(pin.VSX1_MH_A, pin.VSX1_ML_A, MH_ML_result_250V, 260, 200e-6);

	hw.vi->force_v(pin.VSX1_F_A, 625, 625, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_diff_voltage(pin.VSX1_MH_A, pin.VSX1_ML_A, MH_ML_result_625V, 725, 200e-6);

	hw.vi->force_v(pin.VSX1_F_A, 1250, 1250, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_diff_voltage(pin.VSX1_MH_A, pin.VSX1_ML_A, MH_ML_result_1250V, 1250, 200e-6);

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);

	hw.relay->open(pin.k105_205);
	hw.relay->open(pin.U103_203);
	hw.relay->open(pin.U104_204);

	smartDatalog(MH_ML_result_125V,  POWER_UNIT, 1, pin.VSX1_MH_A, DATALOG_AVG, 7); 
	smartDatalog(MH_ML_result_250V,  POWER_UNIT, 2, pin.VSX1_MH_A, DATALOG_AVG, 7); 
	smartDatalog(MH_ML_result_625V,  POWER_UNIT, 3, pin.VSX1_MH_A, DATALOG_AVG, 7); 
	smartDatalog(MH_ML_result_1250V, POWER_UNIT, 4, pin.VSX1_MH_A, DATALOG_AVG, 7); 

	//HVSX_EOT(pin_group.ALL_FB,pin_group.ALL_MB,pin_group.ALL_CBITS);
}
