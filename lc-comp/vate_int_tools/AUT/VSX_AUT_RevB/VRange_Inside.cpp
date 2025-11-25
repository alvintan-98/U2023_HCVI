//==============================================================================
// VRange_Inside.cpp (User function)
//
//	void VRange_Inside_user_init(test_function& func)
//	void VRange_Inside(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "VRange_Inside.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void VRange_Inside_user_init(test_function& func)
{
	VRange_Inside_params *ours;
	ours = (VRange_Inside_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void VRange_Inside(test_function& func)
{
	// The two lines below must be the first two in the function.
	VRange_Inside_params *ours;
	ours = (VRange_Inside_params *)func.params;

	msDouble MeasV_inside_125V(pin.VSX1_F_A, 10);
	msDouble MeasV_inside_1250V(pin.VSX1_F_A, 10);
	msDouble MeasI_inside_125V(pin.VSX1_F_A, 10);
	msDouble MeasI_inside_1250V(pin.VSX1_F_A, 10);

	msBool	 vsx_status_a (pin.VSX1_F_A,1);
//    vsx_status_a =  VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA, pin_group.ALL_MA); //single pin for board init, pins to connect 
//	UF.Timer.Delay(10e-3);

	hw.vi->set_bandwidth(pin.VSX1_F_A, 800);
	hw.vi->force_v(pin.VSX1_F_A, 125*0.95, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX1_F_A, MeasV_inside_125V, 200e-6, 125);
	hw.vi->measure_current(pin.VSX1_F_A, MeasI_inside_125V, 200e-6, 10e-3);

	hw.vi->force_v(pin.VSX1_F_A, 1250*0.95, 1250, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX1_F_A, MeasV_inside_1250V, 200e-6, 1250);
	hw.vi->measure_current(pin.VSX1_F_A, MeasI_inside_1250V, 200e-6, 10e-3);

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);
	hw.vi->gate_off(pin.VSX1_F_A);

	smartDatalog(MeasV_inside_125V,  POWER_UNIT,  1, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(MeasI_inside_125V,  POWER_MILLI, 2, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(MeasV_inside_1250V, POWER_UNIT,  3, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(MeasI_inside_1250V, POWER_MILLI, 4, pin.VSX1_F_A, DATALOG_AVG, 7); 

	//HVSX_EOT(pin_group.ALL_FB,pin_group.ALL_MB,pin_group.ALL_CBITS);

}
