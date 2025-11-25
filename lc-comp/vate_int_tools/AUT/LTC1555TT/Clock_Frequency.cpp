//==============================================================================
// Clock_Frequency.cpp (User function)
//
//	void Clock_Frequency_user_init(test_function& func)
//	void Clock_Frequency(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Clock_Frequency.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Clock_Frequency_user_init(test_function& func)
{
	Clock_Frequency_params *ours;
	ours = (Clock_Frequency_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Clock_Frequency(test_function& func)
{
	// The two lines below must be the first two in the function.
	Clock_Frequency_params *ours;
	ours = (Clock_Frequency_params *)func.params;

	//variable declaration
	double temp = 0;
	msDouble freq(pin.C1_TMU);
	msDouble period(pin.C1_TMU);
	msInt tmu_status(pin.C1_TMU);

	//dc set up
	hw.vi->connect(pin_group.Vin);
	hw.vi->connect(pin_group.Dvcc);
	hw.vi->connect(pin_group.m0);
	hw.vi->connect(pin_group.m1);
	hw.vi->connect(pin_group.ss);
	hw.vi->connect(pin_group.Vcc);
	hw.time->connect(pin.C1_TMU);

	//connect cap
	hw.relay->close(pin.MUX_CAP);
	hw.MUX->close_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->close_relay(alias.MUX_16, MUX_2_GND);
	
	//setup TMU
	hw.time->setup_start_trigger(pin.C1_TMU, 1.2, TIME_SLOPE_POSITIVE, 2.5);
	hw.time->setup_stop_trigger(pin.C1_TMU, 1.0, TIME_SLOPE_POSITIVE, 2.5);
	UF.Timer.Delay(1e-3);
	

	//set DC
	hw.vi->set_dc(pin.VIN, 3.0, 0.2);
	hw.vi->set_dc(pin.DVCC, 3.0, 0.02);
	hw.vi->set_dc(pin.M0, 3.0, 0.02);
	hw.vi->set_dc(pin.M1, 3.0, 0.02);
	hw.vi->set_dc(pin.SS, 3.0, 0.02);
	hw.vi->set_dc(pin.VCC, 4.5, 0.1);
	UF.Timer.Delay(4e-3);

	//serialize TMU measurement
	START_SERIALIZATION
	
	if (SiteI == 2){
		hw.relay->close(pin.RELAY_CLK_TMU);//DVI DRV1 switches s1 s2
		UF.Timer.Delay(1e-3);
	}
	//arm and delay
	hw.time->arm_immediate(pin.C1_TMU);
	UF.Timer.Delay(100e-6);
	
	//read and calc freq
	hw.time->read(pin.C1_TMU, period, 0.002, tmu_status);
	period.get_avg(SiteI, pin.C1_TMU, &temp);
	if(temp < 1e-8)
		temp = 1e-8;
	temp = 1.0 / temp;
	
	//store calc freq
	freq.set_site_pin_value(SiteI, pin.C1_TMU, temp);
	temp = 0;

	END_SERIALIZATION

	smartDatalog(freq, POWER_KILO, 1, pin.C1_TMU);
	
	power_down();
	
	//disconnect cap
	hw.relay->open(pin.MUX_CAP);
	hw.MUX->open_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->open_relay(alias.MUX_16, MUX_2_GND);
	//disconnect TMU
	hw.time->disconnect(pin.C1_TMU);


}
