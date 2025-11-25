//==============================================================================
// iout_dual.cpp (User function)
//
//	void iout_dual_user_init(test_function& func)
//	void iout_dual(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "iout_dual.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void iout_dual_user_init(test_function& func)
{
	iout_dual_params *ours;
	ours = (iout_dual_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void iout_dual(test_function& func)
{
	// The two lines below must be the first two in the function.
	iout_dual_params *ours;
	ours = (iout_dual_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	msDouble MeasIout(pin_group.OP_LOAD_FORCE, ours->Nsamples);
	msDouble vid_v(pin_group.OUT_PINS);
	msDouble load(pin_group.OUT_PINS);

	vid_v = ours->Vin;
	load = 0;

	hw.vi->connect(pin_group.OP_LOAD);//dvi13, dvi19

	hw.opamp->setup_output_drive_test(pin_group.OUT_PINS, vid_v, load);//to set up relays
	
	//initialize DUT input voltage using DOAL DAC
	hw.opamp->force(pin_group.INN_PINS,0.0);
	
	//initialize DVI load on output
	//connect external load(DVI) to DUT output (through MUX)
	hw.relay->close(pin_group.CONNECT_LOAD);//close MUX pins
	hw.vi->set_dc(pin_group.OP_LOAD,0.0,80e-3);//dvi13, dvi19

	//switch on DUT
	hw.vi->connect(pin_group.VPS_PINS);				//dvi9, dvi11
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp,100e-3);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn,120e-3);
	UF.Timer.Delay(2e-3);
	
	//set DUT input voltage using DOAL DAC
	hw.opamp->force(pin_group.INN_PINS,ours->Vin/2);
	UF.Timer.Delay(ours->MeasDelay);

	hw.vi->measure_current(pin_group.OP_LOAD_FORCE,MeasIout,200e-6);//dvi13, dvi19
	MeasIout = -MeasIout;				//change sign(sink current flows into the DUT's output)

	smartDatalog(MeasIout,	POWER_MILLI, 1, pin_group.OP_LOAD_FORCE, DATALOG_AVG);

	//set DUT input voltage using DOAL DAC
	hw.opamp->force(pin_group.INN_PINS,-ours->Vin/2);
	UF.Timer.Delay(ours->MeasDelay);

	hw.vi->measure_current(pin_group.OP_LOAD_FORCE,MeasIout,200e-6);//dvi13, dvi19
	MeasIout = -MeasIout;				//change sign(source current flows out of the DUT's output)

	smartDatalog(MeasIout,	POWER_MILLI, 3, pin_group.OP_LOAD_FORCE, DATALOG_AVG);

	//***************************************
	InstrumentSetup(); 
	//***************************************
	hw.vi->set_dc(pin_group.OP_LOAD,0.0,1.5e-6);//dvi13, dvi19
	hw.vi->disconnect(pin_group.OP_LOAD);//dvi13, dvi19

	//disconnect load
	hw.relay->open(pin_group.CONNECT_LOAD);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 5, pin.DummyPin);	
}
