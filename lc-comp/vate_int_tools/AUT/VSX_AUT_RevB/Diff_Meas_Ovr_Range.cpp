//==============================================================================
// Diff_Meas_Ovr_Range.cpp (User function)
//
//	void Diff_Meas_Ovr_Range_user_init(test_function& func)
//	void Diff_Meas_Ovr_Range(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Diff_Meas_Ovr_Range.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Diff_Meas_Ovr_Range_user_init(test_function& func)
{
	Diff_Meas_Ovr_Range_params *ours;
	ours = (Diff_Meas_Ovr_Range_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Diff_Meas_Ovr_Range(test_function& func)
{
	// The two lines below must be the first two in the function.
	Diff_Meas_Ovr_Range_params *ours;
	ours = (Diff_Meas_Ovr_Range_params *)func.params;

	msDouble Diff_OverRange_result_125V(pin.VSX1_MH_A, 1);
	msDouble Diff_OverRange_result_250V(pin.VSX1_MH_A, 1);
	msDouble Diff_OverRange_result_625V(pin.VSX1_MH_A, 1);
	msDouble Diff_OverRange_result_1250V(pin.VSX1_MH_A, 1);
	msBool	 vsx_status_a (pin.VSX1_F_A,1);

	hw.vi->set_bandwidth(pin.VSX1_F_A, 800);
	hw.vi->disable_alarm_checking();

	hw.vi->connect(pin.VSX1_F_A);
	hw.vi->connect(pin.VSX1_MH_A);

    //vsx_status_a =  VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA,pin_group.ALL_MA); //single pin for board init, pins to connect 

	hw.relay->close(pin.k105_205);
	hw.relay->close(pin.U103_203);
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(pin.VSX1_F_A, 140, 250, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX1_MH_A, Diff_OverRange_result_125V, 200e-6, 125);
	//hw.vi->measure_voltage(pin.VSX1_MH_A, Diff_OverRange_result_125V, 200e-6, 1250);

	hw.vi->force_v(pin.VSX1_F_A, 270, 625, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX1_MH_A, Diff_OverRange_result_250V, 200e-6, 250);
	//hw.vi->measure_voltage(pin.VSX1_MH_A, Diff_OverRange_result_250V, 200e-6, 1250);

	hw.vi->force_v(pin.VSX1_F_A, 645, 1250, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX1_MH_A, Diff_OverRange_result_625V, 200e-6, 625);
	//hw.vi->measure_voltage(pin.VSX1_MH_A, Diff_OverRange_result_625V, 200e-6, 1250);

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);
	hw.vi->gate_off(pin.VSX1_F_A);

	hw.relay->open(pin.k105_205);
	hw.relay->open(pin.U103_203);
	
	hw.vi->disconnect(pin.VSX1_F_A);
	hw.vi->disconnect(pin.VSX1_MH_A);

	hw.vi->enable_alarm_checking();

	//HVSX_EOT(pin_group.ALL_FB,pin_group.ALL_MB,pin_group.ALL_CBITS);
	
	smartDatalog(Diff_OverRange_result_125V,  POWER_UNIT, 1, pin.VSX1_MH_A, DATALOG_AVG, 7); 
	smartDatalog(Diff_OverRange_result_250V,  POWER_UNIT, 2, pin.VSX1_MH_A, DATALOG_AVG, 7); 
	smartDatalog(Diff_OverRange_result_625V,  POWER_UNIT, 3, pin.VSX1_MH_A, DATALOG_AVG, 7); 

}
