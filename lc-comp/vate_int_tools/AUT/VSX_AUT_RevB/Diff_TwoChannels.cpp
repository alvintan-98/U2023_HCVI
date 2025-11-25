//==============================================================================
// Diff_TwoChannels.cpp (User function)
//
//	void Diff_TwoChannels_user_init(test_function& func)
//	void Diff_TwoChannels(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Diff_TwoChannels.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Diff_TwoChannels_user_init(test_function& func)
{
	Diff_TwoChannels_params *ours;
	ours = (Diff_TwoChannels_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Diff_TwoChannels(test_function& func)
{
	// The two lines below must be the first two in the function.
	Diff_TwoChannels_params *ours;
	ours = (Diff_TwoChannels_params *)func.params;

	msDouble MH_ML_result_75V(pin.VSX2_MH_A, 10);
	//msBool	 vsx_status_a (pin.VSX1_F_A,1);
    //vsx_status_a =  VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA,pin_group.ALL_MA); //single pin for board init, pins to connect 

	hw.vi->set_bandwidth(pin.VSX1_F_A, 800);
	hw.vi->set_bandwidth(pin.VSX2_F_A, 800);

	hw.vi->connect(pin.VSX1_F_A);
	hw.vi->connect(pin.VSX2_F_A);
	hw.vi->connect(pin.VSX2_MH_A);
	hw.vi->connect(pin.VSX2_ML_A);

	hw.relay->close(pin.k106_206);
	hw.relay->close(pin.U107_207);
	hw.relay->close(pin.U105_205);
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(pin.VSX1_F_A, 200, 250, -10e-3, 10e-3);
	hw.vi->force_v(pin.VSX2_F_A, 125, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_diff_voltage(pin.VSX2_MH_A, pin.VSX2_ML_A, MH_ML_result_75V, 125, 200e-6);

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);
	hw.vi->force_v(pin.VSX2_F_A, 0, 125, -10e-3, 10e-3);

	hw.vi->disconnect(pin.VSX1_F_A);
	hw.vi->disconnect(pin.VSX2_F_A);
	hw.vi->disconnect(pin.VSX2_MH_A);
	hw.vi->disconnect(pin.VSX2_ML_A);

	hw.relay->open(pin.k106_206);
	hw.relay->open(pin.U107_207);
	hw.relay->open(pin.U105_205);

	smartDatalog(MH_ML_result_75V, POWER_UNIT, 1, pin.VSX2_MH_A, DATALOG_AVG, 7); 

	//VSX_EOT(pin_group.ALL_FB,pin_group.ALL_MB);  //end of test
}
