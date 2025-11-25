//==============================================================================
// swing_dual.cpp (User function)
//
//	void swing_dual_user_init(test_function& func)
//	void swing_dual(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "swing_dual.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void swing_dual_user_init(test_function& func)
{
	swing_dual_params *ours;
	ours = (swing_dual_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void swing_dual(test_function& func)
{
	// The two lines below must be the first two in the function.
	swing_dual_params *ours;
	ours = (swing_dual_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	msDouble swing(pin_group.OP_LOAD_SNSE,ours->Nsamples);
	msDouble vid_v(pin_group.OUT_PINS);
	msDouble load(pin_group.OUT_PINS);

	vid_v = ours->Vin;
	load = ours->Load;

	//connect external meter(DVI) to DUT output  (through MUX)
	hw.relay->close(pin_group.CONNECT_LOAD);		
	hw.opamp->force(pin_group.INN_PINS,0.0);

	START_SITE_LOOP
		if (SiteI == 1){
			hw.DVI->set_voltmeter_mode(alias.DVI13, DVI_CHANNEL_0, 40);
			hw.DVI->set_voltmeter_mode(alias.DVI13, DVI_CHANNEL_1, 40);
			hw.OAL->close_relay(alias.OAL1,OAL_CH1_OUT_OUT);
		}else{
			hw.DVI->set_voltmeter_mode(alias.DVI19, DVI_CHANNEL_0, 40);
			hw.DVI->set_voltmeter_mode(alias.DVI19, DVI_CHANNEL_1, 40);
			hw.OAL->close_relay(alias.OAL2,OAL_CH1_OUT_OUT);
		}
	END_SITE_LOOP

	hw.opamp->setup_output_drive_test(pin_group.OUT_PINS,-vid_v, load);

	//switch on DUT
	hw.vi->connect(pin_group.VPS_PINS);
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp,VPSP_RNG);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn,VPSN_RNG);
	UF.Timer.Delay(2e-3);

	//set DUT input voltage using DOAL DAC positive
	hw.opamp->force(pin_group.INN_PINS,ours->Vin/2);
	UF.Timer.Delay(ours->MeasDelay);
	
	hw.vi->measure_voltage(pin_group.OP_LOAD_SNSE, swing, 200e-6);

	smartDatalog(swing, POWER_UNIT,1, pin_group.OP_LOAD_SNSE, DATALOG_AVG);

	//set DUT input voltage using DOAL DAC negative
	hw.opamp->force(pin_group.INN_PINS,-ours->Vin/2);
	UF.Timer.Delay(ours->MeasDelay);

	hw.vi->measure_voltage(pin_group.OP_LOAD_SNSE, swing, 200e-6);

	smartDatalog(swing, POWER_UNIT, 3, pin_group.OP_LOAD_SNSE, DATALOG_AVG);

	//***************************************
	InstrumentSetup(); 
	//***************************************
	hw.vi->set_dc(pin_group.OP_LOAD,0.0,1.5e-6);//dvi13, dvi19
	hw.vi->disconnect(pin_group.OP_LOAD);//dvi13, dvi19
	hw.relay->open(pin_group.CONNECT_LOAD);		

	START_SITE_LOOP
		if (SiteI == 1){
			hw.OAL->open_relay(alias.OAL1,OAL_CH1_OUT_OUT);
		}else{
			hw.OAL->open_relay(alias.OAL2,OAL_CH1_OUT_OUT);
	}
	END_SITE_LOOP

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 5, pin.DummyPin);	
}
