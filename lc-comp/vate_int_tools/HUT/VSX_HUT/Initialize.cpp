//==============================================================================
// Initialize.cpp (User function)
//
//	void Initialize_user_init(test_function& func)
//	void Initialize(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Initialize.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Initialize_user_init(test_function& func)
{
	Initialize_params *ours;
	ours = (Initialize_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************
extern void log_rele_mask(UINT16 mask_1,UINT16 mask_2,UINT16 pin_count,msBool& status);
void Initialize(test_function& func)
{
	// The two lines below must be the first two in the function.
	Initialize_params *ours;
	ours = (Initialize_params *)func.params;
	printf("\n Initialize\n");
	int test_no = 1;
	UINT16 mask_1, mask_2;
	stop_message = true;
	msBool status(pin_group.ForceHi);
	double settlingTime = 10e-3;
	double holdoff = 10e-3;
	msDouble meas_v_hv(pin_group.ForceHi, 1);
	msDouble meas_v_mh(pin_group.MeasHi, 1);
	msDouble meas_v_ml(pin_group.MeasLo, 1);
	msDouble meas_v_hv_500(pin_group.ForceHi, 500);

//	TimeMarker_t tmz;// Time Marker tmz reference
	msDouble TT1(pin.DummyPin);
	msDouble TT2(pin.DummyPin);

	UINT16	pin_count = status.get_pin_count();
	msBool fun_status = TRUE;
	if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
		hw.VSX->initialize(alias.VSX_2);
	if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))	
		hw.VSX->initialize(alias.VSX_1);

	////hw.VSX->initialize(alias.VSX_1);
	////hw.VSX->initialize(alias.VSX_2);
	fun_status = hw.vi->force_v(pin_group.ForceHi,0.125);
	status = fun_status;
	//1 BULK STATUS 
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
	//smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
	// check that short meas relays are open
	//2-3

	if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
		hw.VSX->get_relay_state(alias.VSX_2,mask_1);
	if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
		hw.VSX->get_relay_state(alias.VSX_1,mask_2);
	
	////hw.VSX->get_relay_state(alias.VSX_1,mask_1);
	////hw.VSX->get_relay_state(alias.VSX_2,mask_2);
	log_rele_mask(mask_1,mask_2,pin_count,status);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
	//5-6 check that MEAS+H and MEAS_Lo are disconnected
	hw.vi->measure_voltage(pin_group.MeasHi, meas_v_mh, holdoff);
	smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_1);
	smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_2);
	//7-8
	hw.vi->measure_voltage(pin_group.MeasLo, meas_v_ml, holdoff);
	smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_1);
	smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_2);
	//9 alarm checking
	g_alarms = 0;
	//BULK POWER turn on
	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);
	UF.Timer.Delay(2);
	//hw.vi->enable_alarm_checking();
	//generate out of energy
	hw.vi->measure_current(pin_group.ForceHi, meas_v_hv, 2500e-3);
	if(g_alarms == 0)
		TT1 = 0;
		else
			TT1 = 1;
	
	smartDatalog(TT1, POWER_UNIT, test_no++, pin.DummyPin);
	hw.vi->force_v(pin_group.ForceHi,0, 1250);
	hw.vi->clear_alarm_status();
	UF.Timer.Delay(5);
	hw.vi->clear_alarm_status();
	hw.vi->enable_alarm_checking();
	stop_message = false;
}
