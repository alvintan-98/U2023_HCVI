//==============================================================================
// DVCC_Current.cpp (User function)
//
//	void DVCC_Current_user_init(test_function& func)
//	void DVCC_Current(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "DVCC_Current.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void DVCC_Current_user_init(test_function& func)
{
	DVCC_Current_params *ours;
	ours = (DVCC_Current_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void DVCC_Current(test_function& func)
{
	// The two lines below must be the first two in the function.
	DVCC_Current_params *ours;
	ours = (DVCC_Current_params *)func.params;

	//variable declarations
	msDouble dvcc_i1(pin.DVCC, 20);
	msDouble dvcc_i2(pin.DVCC, 50);
	double vhi = 0;
	double vlo = 0;
	unsigned long next_addr = 0;

	//Connect DC, DDD, and DDD DRV1 to CIN pin
	hw.vi->connect(pin_group.All_dc);
	hw.dpin->connect(pin_group.All_Dpin);
	hw.relay->close(pin_group.DDD_Cin);

	//set up DDD
	vhi = 5.0;	//set Vhi level
	vlo = 0.0/	//set Vlo level
	hw.dpin->set_drive_levels(pin_group.All_Dpin, vhi, vlo);
	hw.dpin->set_frequency(6e6);
	
	hw.dpin->run_pattern("P1MHz", 0, 2, DPIN_RUN_PATTERN_RETURN_AFTER_PATTERN_START);//outputs low

	//Connect cap
	hw.relay->close(pin.MUX_CAP);
	hw.MUX->close_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->close_relay(alias.MUX_16, MUX_2_GND);
	UF.Timer.Delay(1e-3);

	//set DC
	hw.vi->set_dc(pin.VIN, 5.5, 0.02);
	hw.vi->set_dc(pin.VCC, 0.0, 20e-6);
	hw.vi->set_dc(pin.DVCC, 1.8, 0.02);
	hw.vi->set_dc(pin.DATA, 1.85, 0.02);
	hw.vi->set_dc(pin.M0, 1.8, 0.02);
	hw.vi->set_dc(pin.M1, 1.8, 0.02);
	hw.vi->set_dc(pin.SS, 1.8, 0.02);
	hw.vi->set_dc(pin.IO, 1.8, 0.02);
	hw.vi->set_dc(pin.DDRV, 1.8, 0.02);
	hw.vi->set_dc(pin.RIN, 0.0, 0.02);
	
	hw.dpin->run_pattern("P1MHz", DPIN_RUN_PATTERN_LOOP_PATTERN);	//1Mhz on CIN
	
	UF.Timer.Delay(800e-6);

	hw.vi->set_dc(pin.DVCC, 1.8, 200e-6);

	UF.Timer.Delay(2.75e-3);

	hw.vi->measure_current(pin.DVCC, dvcc_i1, 250e-6);

	smartDatalog(dvcc_i1, POWER_MICRO, 1, pin.DVCC, DATALOG_AVG);

	hw.dpin->stop_pattern();

	//**********************5.5V*************************//

	hw.vi->set_dc(pin.DVCC, 5.5, 0.02);
	hw.vi->set_dc(pin.DATA, 5.55, 0.02);
	hw.vi->set_dc(pin.M0, 5.5, 0.02);
	hw.vi->set_dc(pin.M1, 5.5, 0.02);
	hw.vi->set_dc(pin.SS, 5.5, 0.02);
	hw.vi->set_dc(pin.DDRV, 5.5, 0.02);
	hw.vi->set_dc(pin.IO, 5.5, 1e-6);

	hw.dpin->run_pattern("P1MHz", DPIN_RUN_PATTERN_LOOP_PATTERN);	//1Mhz on CIN

	UF.Timer.Delay(800e-6);

	hw.vi->set_dc(pin.DVCC, 5.5, 20e-6);

	UF.Timer.Delay(2e-3);

	hw.vi->measure_current(pin.DVCC, dvcc_i2, 1e-3);

	smartDatalog(dvcc_i2, POWER_MICRO, 2, pin.DVCC, DATALOG_AVG);

	hw.dpin->stop_pattern();

	hw.vi->set_dc(pin.DVCC, 0.0, 200e-3);

	//disconnect DDD and connect OVI to power down CIN pin
	hw.relay->open(pin.MUX_DddCin);
	hw.relay->close(pin.MUX_CIN_VI);
	//disconnect cap
	hw.relay->open(pin.MUX_CAP);
	hw.MUX->open_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->open_relay(alias.MUX_16, MUX_2_GND);

	power_down();
	

}
