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

	msDouble MeasIout_sinkA(pin.A_OP_LOAD_F,ours->Nsamples);
	msDouble MeasIout_sourceA(pin.A_OP_LOAD_F,ours->Nsamples);
	msDouble MeasIout_sinkB(pin.B_OP_LOAD_F,ours->Nsamples);
	msDouble MeasIout_sourceB(pin.B_OP_LOAD_F,ours->Nsamples);
	msDouble vidA_v(pin.A_OUT);
	msDouble vidB_v(pin.B_OUT);
	vidA_v = vidB_v = ours->Vin;
	msDouble loadA(pin.A_OUT);
	msDouble loadB(pin.B_OUT);
	loadA = loadB = 0;

	hw.opamp->setup_output_drive_test(pin.A_OUT, vidA_v, loadA);//to set up relays
	hw.opamp->setup_output_drive_test(pin.B_OUT, vidB_v, loadB);
	//initialize DUT input voltage using DOAL DAC
	hw.opamp->force(pin_group.INN_PINS,0.0);
	//connect external load(DVI) to DUT output (through MUX)
	hw.relay->close(pin_group.CONNECT_LOAD);
	//initialize DVI load on output
	hw.vi->set_dc(pin_group.OP_LOAD,0.0,80e-3);
	hw.vi->connect(pin_group.OP_LOAD); ////kb
	//switch on DUT
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp,100e-3);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn,120e-3);
	//set DUT input voltage using DOAL DAC
	hw.opamp->force(pin_group.INN_PINS,ours->Vin/2);
	UF.Timer.Delay(ours->MeasDelay);
	hw.vi->measure_current(pin.A_OP_LOAD_F,MeasIout_sinkA,200e-6);
	hw.vi->measure_current(pin.B_OP_LOAD_F,MeasIout_sinkB,200e-6);
	//set DUT input voltage using DOAL DAC
	hw.opamp->force(pin_group.INN_PINS,-ours->Vin/2);
	UF.Timer.Delay(ours->MeasDelay);
	hw.vi->measure_current(pin.A_OP_LOAD_F,MeasIout_sourceA,200e-6);
	hw.vi->measure_current(pin.B_OP_LOAD_F,MeasIout_sourceB,200e-6);

	MeasIout_sinkA = -MeasIout_sinkA;		//change sign(sink current flows into the DUT's output)
	MeasIout_sinkB = -MeasIout_sinkB;		//change sign(sink current flows into the DUT's output)
	MeasIout_sourceA = -MeasIout_sourceA;	//change sign(source current flows out of the DUT's output)
	MeasIout_sourceB = -MeasIout_sourceB;	//change sign(source current flows out of the DUT's output)

	//remove DUT input voltage using DOAL DAC
	hw.opamp->force(pin_group.INN_PINS,0.0);
	//switch off DUT
	hw.vi->set_dc(pin_group.VPSP,0.0,10e-3);
	hw.vi->set_dc(pin_group.VPSN,0.0,15e-3);
	//reset DVI meter on output
	hw.vi->set_dc(pin_group.OP_LOAD,0.0,100e-6);
	hw.vi->connect(pin_group.OP_LOAD); ////kb
	//disconnect load
	hw.relay->open(pin_group.CONNECT_LOAD);
	//reset DOAL internal path
	hw.opamp->reset();

	smartDatalog(MeasIout_sinkA, POWER_MILLI, 1, pin.A_OP_LOAD_F, DATALOG_AVG);
	smartDatalog(MeasIout_sourceA, POWER_MILLI, 2, pin.A_OP_LOAD_F, DATALOG_AVG);
	smartDatalog(MeasIout_sinkB, POWER_MILLI, 3, pin.B_OP_LOAD_F, DATALOG_AVG);
	smartDatalog(MeasIout_sourceB, POWER_MILLI, 4, pin.B_OP_LOAD_F, DATALOG_AVG);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 5, pin.DummyPin);	

}
