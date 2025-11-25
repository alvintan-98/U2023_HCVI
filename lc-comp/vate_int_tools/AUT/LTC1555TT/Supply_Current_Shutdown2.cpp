//==============================================================================
// Supply_Current_Shutdown2.cpp (User function)
//
//	void Supply_Current_Shutdown2_user_init(test_function& func)
//	void Supply_Current_Shutdown2(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Supply_Current_Shutdown2.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Supply_Current_Shutdown2_user_init(test_function& func)
{
	Supply_Current_Shutdown2_params *ours;
	ours = (Supply_Current_Shutdown2_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Supply_Current_Shutdown2(test_function& func)
{
	// The two lines below must be the first two in the function.
	Supply_Current_Shutdown2_params *ours;
	ours = (Supply_Current_Shutdown2_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	//variable declarations
	msDouble imeas(pin.VIN, 10);
	msDouble vcc_v(pin.VCC, 10);
	msDouble rst_v(pin.RST_CLK, 10);
	msDouble dvcc_i(pin.DVCC, 50);

	//disconnect cap
	hw.relay->open(pin.MUX_CAP);

	//dc set up
	hw.vi->connect(pin_group.Vin);
	hw.vi->connect(pin_group.Vcc);
	hw.vi->connect(pin_group.Dvcc);
	hw.vi->connect(pin_group.m0);
	hw.vi->connect(pin_group.m1);
	hw.vi->connect(pin_group.ss);
	hw.vi->connect(pin_group.data);
	hw.vi->connect(pin_group.cin);
	UF.Timer.Delay(1e-3);
	hw.vi->set_dc(pin.VIN, 5.5, 0.2);
	hw.vi->set_dc(pin.DVCC, 5.5, 0.02);
	hw.vi->set_dc(pin.M0, 0.0, 0.02);
	hw.vi->set_dc(pin.M1, 0.0, 0.02);
	hw.vi->set_dc(pin.DATA, 5.5, 0.02);
	hw.vi->set_dc(pin.SS, 5.5, 0.02);
	hw.vi->set_dc(pin.VCC, 5.5, 1e-6);
	UF.Timer.Delay(2e-3);
	hw.vi->set_dc(pin.VIN, 5.0, 200e-6);
	UF.Timer.Delay(14e-3);

	hw.vi->measure_current(pin.VIN, imeas, 1e-3);
	
	smartDatalog(imeas, POWER_NANO, 1, pin.VIN);

	hw.vi->set_dc(pin.DVCC, 0.0, 0.02);
	UF.Timer.Delay(2e-3);

	hw.vi->measure_current(pin.VIN, imeas, 0);

	hw.vi->set_dc(pin.VCC, 1.0, 1e-3);
	UF.Timer.Delay(0.5e-3);

	hw.vi->measure_voltage(pin.VCC, vcc_v, 0.5e-3);//change measure mode req. delay

	smartDatalog(vcc_v, POWER_UNIT, 1, pin.VCC, DATALOG_AVG);

	hw.vi->set_dc(pin.DVCC, 5.5, 0.02);
	hw.vi->set_dc(pin.VIN, 10.0, 200e-6);
	UF.Timer.Delay(10e-3);

	hw.vi->measure_current(pin.VIN, imeas, 0);


	//connect RST to DVI
	hw.relay->close(pin_group.MUX_RST);
	UF.Timer.Delay(1e-3);
	hw.vi->set_dc(pin.VIN, 5.0, 0.2);
	hw.vi->set_dc(pin.RST_CLK, 1.0, 200e-6);
	UF.Timer.Delay(0.5e-3);

	hw.vi->measure_voltage(pin.RST_CLK, rst_v, 0.5e-3);

	smartDatalog(rst_v, POWER_UNIT, 2, pin.RST_CLK, DATALOG_AVG);
	
	//connect ClK to DVI
	hw.relay->open(pin.MUX_RST_VI);
	hw.relay->close(pin.MUX_CLK1);
	UF.Timer.Delay(1e-3);

	hw.vi->measure_voltage(pin.RST_CLK, rst_v, 0);

	smartDatalog(rst_v, POWER_UNIT, 3, pin.RST_CLK, DATALOG_AVG);
	hw.vi->set_dc(pin.VIN, 3.0, 0.2);
	hw.vi->set_dc(pin.CIN, 5.5, 0.02);
	hw.vi->set_dc(pin.DVCC, 5.5, 0.02);
	UF.Timer.Delay(1e-3);
	hw.vi->set_dc(pin.DVCC, 5.5, 200e-6);
	UF.Timer.Delay(9e-3);

	hw.vi->measure_current(pin.DVCC, dvcc_i, 1e-3);
	
	hw.vi->set_dc(pin.VIN, 0.0, 0.2);
	
	power_down();
	hw.relay->open(pin_group.MUX_RST);
	hw.relay->open(pin.MUX_CLK1);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 4, pin.DummyPin);
}
