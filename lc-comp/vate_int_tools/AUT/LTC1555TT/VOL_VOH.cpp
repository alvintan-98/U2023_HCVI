//==============================================================================
// VOL_VOH.cpp (User function)
//
//	void VOL_VOH_user_init(test_function& func)
//	void VOL_VOH(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "VOL_VOH.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void VOL_VOH_user_init(test_function& func)
{
	VOL_VOH_params *ours;
	ours = (VOL_VOH_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void VOL_VOH(test_function& func)
{
	// The two lines below must be the first two in the function.
	VOL_VOH_params *ours;
	ours = (VOL_VOH_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	//variable declarations
	msDouble vo(pin.IO, 100);
	msDouble vo2(pin.IO, 10);
	msDouble vo_data(pin.DATA, 10);
	msDouble imeas(pin.DATA, 10);
	msDouble vcc_ref(pin.VCC, 10);
	msDouble v_force(pin.IO);
	msDouble i_force(pin.IO);
	double temp;
	i_force = 20e-3;
	
	//disconnect cap
	hw.relay->open(pin.MUX_CAP);
	//connect mux cap to gnd
	hw.relay->close(pin.MUX_CAP_VCC);
	hw.MUX->close_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->close_relay(alias.MUX_16, MUX_2_GND);
	hw.vi->connect(pin_group.All_dc);
	//dc set up
	hw.vi->set_dc(pin.VIN, 3.0, 0.2);
	hw.vi->set_dc(pin.DVCC, 3.0, 0.02);
	hw.vi->set_dc(pin.M0, 0.63, 0.02);
	hw.vi->set_dc(pin.M1, 0.63, 0.02);
	hw.vi->set_dc(pin.SS, 3.0, 0.02);
	hw.vi->set_dc(pin.VCC, 0.5, 0.2);
	hw.vi->set_dc(pin.DDRV, 2.07, 0.02);
	hw.vi->set_dc(pin.DATA, 3.0, 1e-6);
	hw.vi->set_dc(pin.IO, 1.0, 1e-6);
	UF.Timer.Delay(900e-6);
	
	hw.vi->measure_voltage(pin.IO, vo, 100e-6);

	smartDatalog(vo, POWER_UNIT, 1, pin.IO, DATALOG_AVG);
	
	hw.vi->set_dc(pin.VCC, 5.0, 0.2);
	hw.vi->set_dc(pin.M0, 3.0, 0.02);
	hw.vi->set_dc(pin.M1, 4.0, 0.02);
	hw.vi->set_dc(pin.IO, 4.0, 1e-6);
	
	UF.Timer.Delay(900e-6);

	hw.vi->measure_voltage(pin.IO, vo, 100e-6);

	smartDatalog(vo, POWER_UNIT, 2, pin.IO, DATALOG_AVG);

	hw.vi->set_dc(pin.DDRV, 0.63, 0.02);
	hw.vi->set_dc(pin.IO, 1.0, 1e-6);

	UF.Timer.Delay(900e-6);

	hw.vi->measure_voltage(pin.IO, vo2, 100e-6);

	smartDatalog(vo2, POWER_UNIT, 3, pin.IO, DATALOG_AVG);

	hw.vi->set_dc(pin.DDRV, 3.0, 0.02);
	hw.vi->set_dc(pin.DATA, 2.37, 0.02);
	hw.vi->set_dc(pin.IO, 4.0, 1e-6);
	UF.Timer.Delay(900e-6);

	hw.vi->measure_voltage(pin.IO, vo2, 100e-6);

	smartDatalog(vo2, POWER_UNIT, 4, pin.IO, DATALOG_AVG);

	hw.vi->set_dc(pin.DATA, 0.43, 0.02);
	hw.vi->set_dc(pin.IO, 1.0, 1e-6);

	hw.vi->measure_voltage(pin.IO, vo2, 1e-3);

	smartDatalog(vo2, POWER_UNIT, 5, pin.IO, DATALOG_AVG);

	hw.vi->set_dc(pin.DATA, 2.1, -20e-6);

	hw.vi->measure_voltage(pin.DATA, vo_data, 1e-3);

	smartDatalog(vo_data, POWER_UNIT, 6, pin.DATA, DATALOG_AVG);

	hw.vi->set_dc(pin.IO, 0.0, 0.02);
	hw.vi->set_dc(pin.DATA, 0.5, 200e-6);

	hw.vi->measure_voltage(pin.DATA, vo_data, 1e-3);

	smartDatalog(vo_data, POWER_UNIT, 7, pin.DATA, DATALOG_AVG);

	hw.vi->set_dc(pin.M0, 0.0, 0.02);
	hw.vi->set_dc(pin.M1, 0.0, 0.02);
	hw.vi->set_dc(pin.DATA, 0.0, 250e-6);

	hw.vi->measure_current(pin.DATA, imeas, 1e-3);

	//To avoid dividing by 0 (temp) in the case of an inactive
	//site, loop serially.
	START_SERIALIZATION
		imeas.get_avg(SiteI, pin.DATA, &temp);
		temp = 3.0/-temp;//calculate Pull up Resist. DVCC to DATA
		imeas.set_site_value(SiteI, temp);
	END_SERIALIZATION

	smartDatalog(imeas, POWER_KILO, 8, pin.DATA, DATALOG_AVG);

	hw.vi->set_dc(pin.IO, 0.43, 20e-3);
	hw.vi->set_dc(pin.M0, 3.0, 0.02);
	hw.vi->set_dc(pin.M1, 3.0, 0.02);
	hw.vi->set_dc(pin.VCC, 4.0, 1e-6);
	hw.vi->set_dc(pin.DATA, 0.0, 1e-6);
	UF.Timer.Delay(800e-6);
	
//	hw.vi->measure_voltage(pin.VCC, vcc_ref, 100e-6);
	hw.vi->measure_voltage(pin.VCC, vcc_ref, 10e-3);	
	//msDouble vcc_ref2(pin.VCC, 20);
	//hw.vi->measure_voltage(pin.VCC, vcc_ref2, 100e-6);
	//sync_pulse(50e-6);//debugging
	//hw.vi->measure_voltage(pin.VCC, vcc_ref, 8000e-6);
	hw.vi->measure_voltage(pin.DATA, vo_data, 100e-6);

	smartDatalog(vcc_ref, POWER_UNIT, 9, pin.VCC, DATALOG_AVG);
	smartDatalog(vo_data, POWER_UNIT, 10, pin.DATA, DATALOG_AVG);
	
	//calculate IO v_force based on measurement
	START_SERIALIZATION
		vcc_ref.get_avg(SiteI, pin.VCC, &temp);
		temp = 0.715 * temp;
		if(temp > 16){
			printf("VOL_VOH Error, v_force on IO exceeds max voltage:%d \n", temp);
			temp = 0;
		}
		else{
			v_force.set_site_pin_value(SiteI, pin.IO, temp);//set voltage
		}
		temp = 0;
	END_SERIALIZATION

	hw.vi->set_dc(pin.IO, v_force, i_force);
	hw.vi->set_dc(pin.DATA, 2.5, 1e-6);

	hw.vi->measure_voltage(pin.DATA, vo_data, 1e-3);

	smartDatalog(vo_data, POWER_UNIT, 11, pin.DATA, DATALOG_AVG);

	hw.vi->set_dc(pin.IO, 4.0, -20e-6);
	hw.vi->set_dc(pin.DATA, 3.0, 0.02);
	UF.Timer.Delay(900e-6);

	hw.vi->measure_voltage(pin.IO, vo, 100e-6);
	smartDatalog(vo, POWER_UNIT, 12, pin.IO, DATALOG_AVG);

	hw.vi->set_dc(pin.IO, 1.0, 0.001);
	hw.vi->set_dc(pin.DATA, 0.0, 0.02);
	UF.Timer.Delay(900e-6);

	hw.vi->measure_voltage(pin.IO, vo, 100e-6);
	smartDatalog(vo, POWER_UNIT, 13, pin.IO, DATALOG_AVG);

	hw.vi->set_dc(pin.DATA, 3.0, 0.02);
	hw.vi->set_dc(pin.IO, 4.0, -20e-6);
	hw.vi->set_dc(pin.DDRV, 3.0, 0.02);
	UF.Timer.Delay(900e-6);

	hw.vi->measure_voltage(pin.IO, vo, 100e-6);

	smartDatalog(vo, POWER_UNIT, 14, pin.IO, DATALOG_AVG);

	hw.vi->set_dc(pin.M0, 0.0, 0.02);
	hw.vi->set_dc(pin.M1, 0.0, 0.02);
	hw.vi->set_dc(pin.DATA, 0.0, 0.02);
	hw.vi->set_dc(pin.IO, 1.0, 0.001);
	hw.vi->set_dc(pin.DDRV, 0.0, 0.02);
	UF.Timer.Delay(900e-6);

	hw.vi->measure_voltage(pin.IO, vo, 100e-6);

	smartDatalog(vo, POWER_UNIT, 15, pin.IO, DATALOG_AVG);
	
	power_down();
	hw.vi->set_dc(pin.VCC, 0.0, 0.2);
	UF.Timer.Delay(1e-3);
	//disconnect mux cap to gnd
	hw.relay->open(pin.MUX_CAP_VCC);
	hw.MUX->open_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->open_relay(alias.MUX_16, MUX_2_GND);


	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 16, pin.DummyPin);


}
