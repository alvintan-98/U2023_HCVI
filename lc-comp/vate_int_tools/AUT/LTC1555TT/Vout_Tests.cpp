//==============================================================================
// Vout_Tests.cpp (User function)
//
//	void Vout_Tests_user_init(test_function& func)
//	void Vout_Tests(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Vout_Tests.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Vout_Tests_user_init(test_function& func)
{
	Vout_Tests_params *ours;
	ours = (Vout_Tests_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Vout_Tests(test_function& func)
{
	// The two lines below must be the first two in the function.
	Vout_Tests_params *ours;
	ours = (Vout_Tests_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	//msVar declaration
	msDouble vcc_v(pin.VCC, 100);
	msDouble isc_i(pin.VCC, 100);

	//connect dc
	hw.vi->connect(pin_group.Vin);
	hw.vi->connect(pin_group.Dvcc);
	hw.vi->connect(pin_group.Vcc);
	hw.vi->connect(pin_group.m0);
	hw.vi->connect(pin_group.m1);
	hw.vi->connect(pin_group.ss);

	//connect 10uF cap to VCC
	hw.relay->open(pin.MUX_CAP);
	hw.relay->close(pin_group.vcc_vin_10uF);
	hw.MUX->close_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->close_relay(alias.MUX_16, MUX_2_GND);
	UF.Timer.Delay(1e-3);
	
	hw.vi->set_dc(pin.VIN, 2.7, 0.2);
	hw.vi->set_dc(pin.DVCC, 3.0, 0.02);
	hw.vi->set_dc(pin.M0, 3.0, 0.02);
	hw.vi->set_dc(pin.M1, 3.0, 0.02);
	hw.vi->set_dc(pin.SS, 3.0, 0.02);
	hw.vi->set_dc(pin.VCC, 4.0, 1e-3);

	UF.Timer.Delay(3.5e-3);

	hw.vi->measure_voltage(pin.VCC, vcc_v, 500e-6);
	
	smartDatalog(vcc_v, POWER_UNIT, 1, pin.VCC, DATALOG_AVG);

	//VIN 3V
	hw.vi->set_dc(pin.VIN, 3.0, 0.2);
	hw.vi->set_dc(pin.VCC, 4.0, 20e-3);

	UF.Timer.Delay(0.8e-3);

	hw.vi->measure_voltage(pin.VCC, vcc_v, 200e-6);
	
	smartDatalog(vcc_v, POWER_UNIT, 2, pin.VCC, DATALOG_AVG);

	//VIN 10V
	hw.vi->set_dc(pin.VIN, 10.0, 0.2);

	UF.Timer.Delay(0.8e-3);

	hw.vi->measure_voltage(pin.VCC, vcc_v, 200e-6);
	
	smartDatalog(vcc_v, POWER_UNIT, 3, pin.VCC, DATALOG_AVG);

	//***************3V Tests*******************
	hw.relay->close(pin.MUX_CAP);
	hw.vi->set_dc(pin.VIN, 6.0, 10, 0.2, 0.2);//10V range
	UF.Timer.Delay(1e-3);
	hw.vi->set_dc(pin.VIN, 2.7, 10,  0.2, 0.2);;//10V range
	hw.vi->set_dc(pin.M1, 0.0, 0.02);
	hw.vi->set_dc(pin.VCC, 2.5, 0.01);

	UF.Timer.Delay(4.8e-3);

	hw.vi->measure_voltage(pin.VCC, vcc_v, 200e-6);
	
	smartDatalog(vcc_v, POWER_UNIT, 4, pin.VCC, DATALOG_AVG);
	
	//VCC I 20mA
	hw.vi->set_dc(pin.VCC, 2.5, 0.02);

	UF.Timer.Delay(0.8e-3);

	hw.vi->measure_voltage(pin.VCC, vcc_v, 200e-6);
	
	smartDatalog(vcc_v, POWER_UNIT, 5, pin.VCC, DATALOG_AVG);

	//VIN 10V
	hw.vi->set_dc(pin.VIN, 10.0, 0.2);

	UF.Timer.Delay(0.8e-3);

	hw.vi->measure_voltage(pin.VCC, vcc_v, 200e-6);
	
	smartDatalog(vcc_v, POWER_UNIT, 6, pin.VCC, DATALOG_AVG);

	hw.vi->set_dc(pin.VIN, 6.0, 10, 0.2, 200e-3);//10V range
	UF.Timer.Delay(1e-3);
	hw.vi->set_dc(pin.VIN, 3.0, 10, 0.2, 200e-3);;//10V range

	UF.Timer.Delay(2.8e-3);

	hw.vi->measure_voltage(pin.VCC, vcc_v, 200e-6);
	
	smartDatalog(vcc_v, POWER_UNIT, 7, pin.VCC, DATALOG_AVG);

	//***************ISC***********************
	hw.vi->set_dc(pin.VIN, 2.7, 0.2);
	hw.vi->set_dc(pin.VCC, 0.0, 0.1);
	hw.vi->set_dc(pin.SS, 0.0, 0.02);
	
	UF.Timer.Delay(0.8e-3);

	hw.vi->measure_current(pin.VCC, isc_i, 200e-6);


	//VIN 10V
	hw.vi->set_dc(pin.VIN, 10.0, 0.2);

	UF.Timer.Delay(0.8e-3);

	hw.vi->measure_current(pin.VCC, isc_i, 200e-6);

	smartDatalog(isc_i, POWER_MILLI, 8, pin.VCC, DATALOG_AVG);

	hw.vi->set_dc(pin.VIN, 2.7, 0.2);
	hw.vi->set_dc(pin.DVCC, 3.0, 0.02);
	hw.vi->set_dc(pin.M0, 3.0, 0.02);
	hw.vi->set_dc(pin.M1, 3.0, 0.02);
	hw.vi->set_dc(pin.SS, 3.0, 0.02);
	hw.vi->set_dc(pin.VCC, 4.0, 1e-3);
	
	UF.Timer.Delay(2.8e-3);

	hw.vi->measure_voltage(pin.VCC, vcc_v, 200e-6);
	
	smartDatalog(vcc_v, POWER_UNIT, 9, pin.VCC, DATALOG_AVG);

	power_down();
	//Discharge Cap
	hw.vi->set_dc(pin.VCC, 0.0, 200e-3);
	UF.Timer.Delay(1e-3);
	//disconnect
	hw.relay->open(pin_group.vcc_vin_10uF);
	hw.MUX->open_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->open_relay(alias.MUX_16, MUX_2_GND);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 10, pin.DummyPin);
}
