//==============================================================================
// continuity.cpp (User function)
//
//	void continuity_user_init(test_function& func)
//	void continuity(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "continuity.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void continuity_user_init(test_function& func)
{
	continuity_params *ours;
	ours = (continuity_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void continuity(test_function& func)
{
	// The two lines below must be the first two in the function.
	continuity_params *ours;
	ours = (continuity_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);


	opamp_init(); //kb
	opamp_close_relay(OAL_EXT_RLY_DRV); //kb

	msDouble Meas_SP(pin.VPSP_F);
	msDouble Meas_SN(pin.VPSN_F);

	hw.vi->connect(pin_group.VPS);

	hw.vi->set_dc(pin.VPSP_F, ours->Vccp, 10e-3);
	hw.vi->set_dc(pin.VPSN_F, ours->Vccn, 15e-3);

	hw.vi->connect(pin_group.VPS);
	UF.Timer.Delay(5e-3);

	hw.vi->measure_current(pin.VPSP_F, Meas_SP, 200e-6);
	hw.vi->measure_current(pin.VPSN_F, Meas_SN, 200e-6);

	smartDatalog(Meas_SP, POWER_MILLI, 1, pin.VPSP_F, DATALOG_AVG);
	smartDatalog(Meas_SN, POWER_MILLI, 2, pin.VPSN_F, DATALOG_AVG);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 3, pin.DummyPin);	

}
