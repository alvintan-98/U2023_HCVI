//==============================================================================
// Regulation.cpp (User function)
//
//	void Regulation_user_init(test_function& func)
//	void Regulation(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Regulation.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Regulation_user_init(test_function& func)
{
	Regulation_params *ours;
	ours = (Regulation_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Regulation(test_function& func)
{
	// The two lines below must be the first two in the function.
	Regulation_params *ours;
	ours = (Regulation_params *)func.params;


	TimeMarker_t tmz = UF.Timer.GetTimeMarker(0);// Time Marker tmz reference
	msDouble TT_Store(pin.DummyPin);

	// Smart Variables
	msDouble line_meas1(pin_group.OUTP, ours->count), 
			 line_meas2(pin_group.OUTP, ours->count), 
			 line_rslt(pin_group.OUTP,ours->count);
	msDouble load_meas1(pin_group.OUTP, ours->count), 
			 load_meas2(pin_group.OUTP, ours->count), 
			 load_rslt(pin_group.OUTP, ours->count);
	
	hw.vi->connect(pin_group.all_pins);
	UF.Timer.Delay(1e-3);
	hw.vi->set_dc(pin_group.INP, ours->v2, 10, ours->i1, 150e-3);
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin_group.OUTP, ours->v2, 10,ours->i2, 150e-3);
	//enable device
	UF.Timer.Delay(500e-6);
	hw.vi->set_dc(pin_group.SHDN, 2.4, 5, 10.0e-6, 10.0e-6);
	UF.Timer.Delay(2e-3);

	//Line regulation
	hw.vi->set_dc(pin_group.INP,  ours->v2, 10.0, 90.0e-3, 150.0e-3);
	hw.vi->set_dc(pin_group.OUTP, ours->v6, 10.0,  1.0e-3, 150.0e-3); //Iout=1mA
	UF.Timer.Delay(1e-3);
	hw.vi->measure_voltage(pin_group.OUTP, line_meas1, 0.5e-3);
	hw.vi->set_dc(pin_group.INP, ours->v1, 10.0, 90.0e-3, 150.0e-3); //Vin=6.5v
	UF.Timer.Delay(1e-3); 
	hw.vi->measure_voltage(pin_group.OUTP, line_meas2, 0.5e-3);
//	line_rslt = (((line_meas2-line_meas1)/line_meas1)*100) /(6.5-5.1);
	line_rslt = line_meas2-line_meas1;
	smartDatalog(line_rslt, POWER_MILLI, 1, pin.OUT_S);

	//Load regulation
	hw.vi->set_dc(pin_group.OUTP, ours->v6, 10.0, ours->i6, 100e-3); //Iout=1mA
	hw.vi->set_dc(pin_group.INP,  ours->v4, 10.0, ours->i1, 100e-3); //
	UF.Timer.Delay(1e-3);
	hw.vi->measure_voltage(pin_group.OUTP, load_meas1, 0.5e-3);

	hw.vi->set_dc(pin_group.OUTP, ours->v6, 10.0, ours->i3, 100e-3); //Iout=80mA
	UF.Timer.Delay(1e-3); 
	hw.vi->measure_voltage(pin_group.OUTP, load_meas2, 0.5e-3);
	hw.vi->set_dc(pin_group.OUTP, 4.5, 5.0, 1e-3, 3e-3); //shut down current
	// calculate load regulation
	//	load_rslt = (((load_meas2-load_meas1)/load_meas1)*100)/(80-1);
	load_rslt = load_meas1-load_meas2;

	smartDatalog(load_rslt, POWER_MILLI, 2, pin.OUT_S);
	hw.vi->disconnect(pin_group.all_pins);
	UF.Timer.Delay(0.5e-3);

	TT_Store = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
	// printf(" Function TT = %G\n", d0); 
	smartDatalog(TT_Store, POWER_MILLI, 3, pin.DummyPin, DATALOG_AVG);

}

