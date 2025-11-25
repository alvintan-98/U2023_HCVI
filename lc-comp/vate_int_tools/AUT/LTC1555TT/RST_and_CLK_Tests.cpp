//==============================================================================
// RST_and_CLK_Tests.cpp (User function)
//
//	void RST_and_CLK_Tests_user_init(test_function& func)
//	void RST_and_CLK_Tests(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "RST_and_CLK_Tests.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void RST_and_CLK_Tests_user_init(test_function& func)
{
	RST_and_CLK_Tests_params *ours;
	ours = (RST_and_CLK_Tests_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void RST_and_CLK_Tests(test_function& func)
{
	// The two lines below must be the first two in the function.
	RST_and_CLK_Tests_params *ours;
	ours = (RST_and_CLK_Tests_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	//variable declarations
	msDouble vcc_io(pin.DummyPin, 10);
	double temp_io = 0;
	double temp_vcc = 0;
	unsigned short site_count;
	msDouble vcc_v(pin.VCC, 10);
	msDouble io_v(pin.IO, 10);
	msDouble io_i(pin.IO, 10);
	msDouble vo(pin.RST_CLK, 10);

	site_count = vcc_v.get_site_count();

	//connect RST to DVI
	hw.relay->close(pin_group.MUX_RST);

	//connect bypass cap
	hw.relay->close(pin.MUX_CAP);
	hw.MUX->close_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->close_relay(alias.MUX_16, MUX_2_GND);

	//dc set up
	hw.vi->connect(pin_group.Vin);
	hw.vi->connect(pin_group.Dvcc);
	hw.vi->connect(pin_group.m0);
	hw.vi->connect(pin_group.m1);
	hw.vi->connect(pin_group.ss);
	hw.vi->connect(pin_group.Vcc);
	hw.vi->connect(pin_group.data);
	hw.vi->connect(pin_group.ddrv);
	hw.vi->connect(pin_group.io);
	hw.vi->connect(pin_group.Vcc);
	UF.Timer.Delay(1e-3);
	hw.vi->set_dc(pin.VIN, 3.0, 0.2);
	hw.vi->set_dc(pin.DVCC, 3.0, 0.02);
	hw.vi->set_dc(pin.M0, 3.0, 0.02);
	hw.vi->set_dc(pin.M1, 3.0, 0.02);
	hw.vi->set_dc(pin.SS, 3.0, 0.02);
	hw.vi->set_dc(pin.DATA, 3.0, 0.02);
	hw.vi->set_dc(pin.DDRV, 3.0, 0.02);
	hw.vi->set_dc(pin.IO, 3.0, 1e-3);
	hw.vi->set_dc(pin.VCC, 4.0, 10, 1e-6, 1e-6);

	UF.Timer.Delay(4.4e-3);
	hw.vi->measure_voltage(pin.VCC, vcc_v, 900e-6);
	hw.vi->measure_voltage(pin.IO, io_v, 500e-6);

	vcc_io = vcc_v - io_v;

	smartDatalog(vcc_io, POWER_UNIT, 1, pin.DummyPin, DATALOG_AVG);
	hw.vi->measure_current(pin.IO, io_i, 100e-6);

	//To avoid dividing by 0 (temp_io) in the case
	//of an inactive site, loop serially
	START_SERIALIZATION
		io_i.get_avg(SiteI, pin.IO, &temp_io);
		vcc_io.get_avg(SiteI, pin.DummyPin, &temp_vcc);
		temp_io = temp_vcc / -temp_io;
		io_i.set_site_value(SiteI, temp_io);
		temp_io = 0;
	END_SERIALIZATION
	
	smartDatalog(io_i, POWER_KILO, 2, pin.IO);

	//connect 10uF at VCC MUX_14/16_2_1
	hw.relay->close(pin.MUX_CAP_VCC);
	hw.MUX->close_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->close_relay(alias.MUX_16, MUX_2_GND);

	hw.vi->set_dc(pin.M1, 0.0, 0.02);
	hw.vi->set_dc(pin.VCC, 2.5, 0.03);
	hw.vi->set_dc(pin.RIN, 2.07, 20e-3);
	hw.vi->set_dc(pin.RST_CLK, 2.5, -20e-6);
	UF.Timer.Delay(1e-3);
	hw.vi->set_dc(pin.VCC, 2.5, 1e-6);

	UF.Timer.Delay(4.8e-3);

	hw.vi->measure_voltage(pin.VCC, vcc_v, 200e-6);
	smartDatalog(vcc_v, POWER_UNIT, 3, pin.VCC, DATALOG_AVG);

	hw.vi->measure_voltage(pin.RST_CLK, vo, 100e-6);
	smartDatalog(vo, POWER_UNIT, 4, pin.RST_CLK, DATALOG_AVG);
	
	hw.vi->set_dc(pin.RIN, 0.63, 20e-3);//jp
	hw.vi->set_dc(pin.RST_CLK, 0.5, 200e-6);//jp
	UF.Timer.Delay(0.8e-3);

	hw.vi->measure_voltage(pin.RST_CLK, vo, 200e-6);
	smartDatalog(vo, POWER_UNIT, 5, pin.RST_CLK, DATALOG_AVG);

	//connect CLK to DVI
	hw.relay->open(pin.MUX_RST_VI);
	hw.relay->close(pin.MUX_CLK1);

	//connect CIN to OVI
	hw.relay->close(pin.MUX_CIN);
	hw.relay->close(pin.MUX_CIN_VI);

	hw.vi->set_dc(pin.CIN, 2.07, 20e-3);
	hw.vi->set_dc(pin.RST_CLK, 2.5, -20e-6);
	UF.Timer.Delay(0.8e-3);

	hw.vi->measure_voltage(pin.RST_CLK, vo, 200e-6);
	smartDatalog(vo, POWER_UNIT, 6, pin.RST_CLK, DATALOG_AVG);

	hw.vi->set_dc(pin.RST_CLK, 2.5, -1e-3);
	UF.Timer.Delay(0.8e-3);

	hw.vi->measure_voltage(pin.RST_CLK, vo, 200e-6);
	smartDatalog(vo, POWER_UNIT, 7, pin.RST_CLK, DATALOG_AVG);

	hw.vi->set_dc(pin.CIN, 0.3, 20e-3);
	hw.vi->set_dc(pin.RST_CLK, 0.5, 200e-6);
	UF.Timer.Delay(0.8e-3);

	hw.vi->measure_voltage(pin.RST_CLK, vo, 200e-6);

	hw.vi->set_dc(pin.RST_CLK, 0.5, 1e-3);
	UF.Timer.Delay(0.8e-3);

	hw.vi->measure_voltage(pin.RST_CLK, vo, 200e-6);
	smartDatalog(vo, POWER_UNIT, 8, pin.RST_CLK, DATALOG_AVG);

	power_down();
	hw.vi->set_dc(pin.VCC, 0.0, 0.2);
	hw.MUX->initialize(alias.MUX_14);
	hw.MUX->initialize(alias.MUX_16);
	
	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 9, pin.DummyPin);	

}
