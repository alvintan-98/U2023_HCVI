//==============================================================================
// pv3_PulsedI.cpp (User function)
//
//	void pv3_PulsedI_user_init(test_function& func)
//	void pv3_PulsedI(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "pv3_PulsedI.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void pv3_PulsedI_user_init(test_function& func)
{
	pv3_PulsedI_params *ours;
	ours = (pv3_PulsedI_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void pv3_PulsedI(test_function& func)
{
	// The two lines below must be the first two in the function.
	pv3_PulsedI_params *ours;
	ours = (pv3_PulsedI_params *)func.params;

	TimeMarker_t tmz = UF.Timer.GetTimeMarker(0);// Time Marker tmz reference
	msDouble TT(pin.DummyPin);


//***disconnect XVI from resistor****
	hw.vi->disconnect(pin_group.allpins);
//***********************************
	BOOL api_OK = false;

//---initiate cap bank charging
	hw.vi->gate_off(pin_group.R);
	UF.Timer.Delay(100e-3);// added jp

	msBool status(pin.RH_s);

	//hw.PV3->curr_compensation(alias.IPULSE_1, PV3_CURR_FAST); 
	hw.PV3->curr_compensation(alias.IPULSE_2, PV3_CURR_FAST); 
	hw.PV3->curr_compensation(alias.IPULSE_3, PV3_CURR_FAST); 
	//hw.PV3->curr_compensation(alias.IPULSE_4, PV3_CURR_FAST); 


	hw.vi->connect_high(pin_group.RH);
	hw.vi->connect_low (pin_group.RL);
	UF.Timer.Delay(1e-3);

	api_OK = hw.vi->setup_gate(pin.RH_f, ours->dut_v, 40, ours->dut_i, 100, 300e-6, 0.2);// 300us, 0.1 ohms +0.1 ohm path
	if (!api_OK) printf("API not OK \n");

//***turn PV3 on and measure*******************************
	msDouble RH_rslt(pin.RH_s);
	api_OK = hw.vi->is_instrument_ready(pin.RH_s, 200e-3, status);
	if (!api_OK) printf("Instrument not ready \n");
//	UF.Timer.Delay(1000e-3);

	api_OK = hw.vi->gate_on(pin.RH_f);
	hw.vi->measure_current(pin.RH_s, RH_rslt, ours->delay_10us*10e-6);

//***turn PV3 off******************************************
	hw.vi->gate_off(pin.RH_f);
	hw.vi->disconnect(pin_group.R);
	UF.Timer.Delay(1e-3);
	
//---datalog the results
	smartDatalog(RH_rslt, POWER_UNIT, 1, pin.RH_s, DATALOG_AVG, 5);

	TT  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
	smartDatalog(TT, POWER_MILLI, 2, pin.DummyPin, DATALOG_AVG);
}
