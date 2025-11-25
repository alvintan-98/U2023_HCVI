//==============================================================================
// IMeasRange.cpp (User function)
//
//	void IMeasRange_user_init(test_function& func)
//	void IMeasRange(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "IMeasRange.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void IMeasRange_user_init(test_function& func)
{
	IMeasRange_params *ours;
	ours = (IMeasRange_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void IMeasRange(test_function& func)
{
	// The two lines below must be the first two in the function.
	IMeasRange_params *ours;
	ours = (IMeasRange_params *)func.params;

    msBool	 vsx_status_a (pin.VSX1_F_A,1);
//    vsx_status_a =  VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA,pin_group.ALL_MA); //single pin for board init, pins to connect 
	hw.VSX->set_sample_period(alias.Slot_17_VSX, 0x0F, 50e-6, VSX_MEASURE_I);

	msDouble MeasV_10ma(pin.VSX1_F_A, 10);
	msDouble MeasI_10ma(pin.VSX1_F_A, 10);
	msDouble MeasV_2ma(pin.VSX1_F_A, 10);
	msDouble MeasI_2ma(pin.VSX1_F_A, 10);
	msDouble MeasV_200ua(pin.VSX1_F_A, 10);
	msDouble MeasI_200ua(pin.VSX1_F_A, 10);
	msDouble MeasV_20ua(pin.VSX1_F_A, 10);
	msDouble MeasI_20ua(pin.VSX1_F_A, 10);

	hw.vi->set_bandwidth(pin.VSX1_F_A, 800);
	hw.vi->connect(pin.VSX1_F_A);

	hw.relay->close(pin.k105_205);
	hw.relay->close(pin.k101_201);
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(pin.VSX1_F_A, 50, 125, -10e-3, 10e-3);
	UF.Timer.Delay(20e-3);
	hw.vi->measure_voltage(pin.VSX1_F_A, MeasV_10ma, 200e-6, 125);
	hw.vi->measure_current(pin.VSX1_F_A, MeasI_10ma, 200e-6, 10e-3);

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.relay->open(pin.k101_201);
	hw.relay->close(pin.k102_202);
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(pin.VSX1_F_A, 95, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX1_F_A, MeasV_2ma, 200e-6, 125);
	hw.vi->measure_current(pin.VSX1_F_A, MeasI_2ma, 200e-6, 2e-3);

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.relay->open(pin.k102_202);
	hw.relay->close(pin.k103_203);
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(pin.VSX1_F_A, 57, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX1_F_A, MeasV_200ua, 200e-6, 125);
	hw.vi->measure_current(pin.VSX1_F_A, MeasI_200ua, 200e-6, 200e-6);

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.relay->open(pin.k103_203);
	hw.relay->close(pin.k104_204);
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(pin.VSX1_F_A, 19, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX1_F_A, MeasV_20ua, 200e-6, 125);
	hw.vi->measure_current(pin.VSX1_F_A, MeasI_20ua, 200e-6, 20e-6);

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);	
	hw.vi->disconnect(pin.VSX1_F_A);

	hw.relay->open(pin.k105_205);
	hw.relay->open(pin.k104_204); 
    	
	smartDatalog(MeasV_10ma,  POWER_UNIT,  1, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(MeasI_10ma,  POWER_MILLI, 2, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(MeasV_2ma,   POWER_UNIT,  3, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(MeasI_2ma,   POWER_MILLI, 4, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(MeasV_200ua, POWER_UNIT,  5, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(MeasI_200ua, POWER_MICRO, 6, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(MeasV_20ua,  POWER_UNIT,  7, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(MeasI_20ua,  POWER_MICRO, 8, pin.VSX1_F_A, DATALOG_AVG, 7); 

	//HVSX_EOT(pin.VSX1_F_A,pin_group.ALL_MA,pin_group.ALL_CBITS); //
}
