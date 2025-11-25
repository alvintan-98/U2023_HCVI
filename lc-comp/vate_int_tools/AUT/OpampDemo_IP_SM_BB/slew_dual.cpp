//==============================================================================
// slew_dual.cpp (User function)
//
//	void slew_dual_user_init(test_function& func)
//	void slew_dual(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "slew_dual.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void slew_dual_user_init(test_function& func)
{
	slew_dual_params *ours;
	ours = (slew_dual_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void slew_dual(test_function& func)
{
	// The two lines below must be the first two in the function.
	slew_dual_params *ours;
	ours = (slew_dual_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	msInt tmu_statusA(pin.A_OP_TIMING),tmu_statusB(pin.B_OP_TIMING);
	msDouble slew_posA(pin.A_OP_TIMING);
	msDouble slew_negA(pin.A_OP_TIMING);
	msDouble slew_posB(pin.B_OP_TIMING);
	msDouble slew_negB(pin.B_OP_TIMING);
	msInt statusA(pin.A_OP_TIMING);
	msInt statusB(pin.B_OP_TIMING);
	msDouble v_out(pin_group.OUT_PINS);
	msDouble load(pin_group.OUT_PINS);

	load = ours->Load;
	hw.opamp->force(pin_group.INN_PINS,0.0);
	//connect load
	hw.opamp->setup_slew_rate_test(pin_group.OUT_PINS, v_out, load);
	v_out = 0;

	//switch on DUT
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp-ours->Vcm,10e-3);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn-ours->Vcm,15e-3);


	START_SERIALIZATION
		hw.time->connect(pin.A_OP_TIMING);
		//set up TMU levels for risetime
		hw.time->setup_start_trigger(pin.A_OP_TIMING, ours->LoTh, TIME_SLOPE_POSITIVE,5);
		hw.time->setup_stop_trigger(pin.A_OP_TIMING, ours->HiTh, TIME_SLOPE_POSITIVE,5);		
		//set DUT input voltage using DOAL DAC (output goes to neg rail)
		hw.opamp->force(pin.A_INN,ours->Vin/2);
		UF.Timer.Delay(1e-3);
		//prepare tmu to make measurement
		hw.time->arm_immediate(pin.A_OP_TIMING);
		UF.Timer.Delay(100e-6);
		//set DUT input voltage using DOAL DAC (output goes to pos rail)
		hw.opamp->force(pin.A_INN,-ours->Vin/2);
		UF.Timer.Delay(ours->MeasDelay);
		//read 
		hw.time->read(pin.A_OP_TIMING, slew_posA, 0.002, tmu_statusA);

		//set up TMU levels for falltime
		hw.time->setup_start_trigger(pin.A_OP_TIMING, ours->HiTh, TIME_SLOPE_NEGATIVE, 5);
		hw.time->setup_stop_trigger(pin.A_OP_TIMING, ours->LoTh, TIME_SLOPE_NEGATIVE, 5);		
		//prepare tmu to make measurement
		hw.time->arm_immediate(pin.A_OP_TIMING);
		UF.Timer.Delay(100e-6);
		//set DUT input voltage using DOAL DAC (output goes to neg rail)
		hw.opamp->force(pin.A_INN,ours->Vin/2);
		UF.Timer.Delay(ours->MeasDelay);
		//read 
		hw.time->read(pin.A_OP_TIMING, slew_negA, 0.002, tmu_statusA);
		hw.time->disconnect(pin.A_OP_TIMING);

		if(slew_posA == 0.0)
			slew_posA = 1e-12;	
		if(slew_negA == 0.0)
			slew_negA = 1e-12;	

	END_SERIALIZATION


	START_SERIALIZATION
		hw.time->connect(pin.B_OP_TIMING);

		//set up TMU levels for risetime
		hw.time->setup_start_trigger(pin.B_OP_TIMING, ours->LoTh, TIME_SLOPE_POSITIVE, 5);
		hw.time->setup_stop_trigger(pin.B_OP_TIMING, ours->HiTh, TIME_SLOPE_POSITIVE, 5);		
		//set DUT input voltage using DOAL DAC (output goes to neg rail)
		hw.opamp->force(pin.B_INN,ours->Vin/2);
		UF.Timer.Delay(1e-3);
		//prepare tmu to make measurement
		hw.time->arm_immediate(pin.B_OP_TIMING);
		UF.Timer.Delay(100e-6);
		//set DUT input voltage using DOAL DAC (output goes to pos rail)
		hw.opamp->force(pin.B_INN,-ours->Vin/2);
		UF.Timer.Delay(ours->MeasDelay);
		//read 
		hw.time->read(pin.B_OP_TIMING, slew_posB, 0.002, tmu_statusB);

		//set up TMU levels for falltime
		hw.time->setup_start_trigger(pin.B_OP_TIMING, ours->HiTh, TIME_SLOPE_NEGATIVE, 5);
		hw.time->setup_stop_trigger(pin.B_OP_TIMING, ours->LoTh, TIME_SLOPE_NEGATIVE, 5);		
		//prepare tmu to make measurement
		hw.time->arm_immediate(pin.B_OP_TIMING);
		UF.Timer.Delay(100e-6);
		//set DUT input voltage using DOAL DAC (output goes to neg rail)
		hw.opamp->force(pin.B_INN,ours->Vin/2);
		UF.Timer.Delay(ours->MeasDelay);
		//read 
		hw.time->read(pin.B_OP_TIMING, slew_negB, 0.002, tmu_statusB);
		hw.time->disconnect(pin.B_OP_TIMING);

		if(slew_posB == 0.0)
			slew_posB = 1e-12;	
		if(slew_negB == 0.0)
			slew_negB = 1e-12;	

	END_SERIALIZATION

	slew_posA *= 1e6;
	slew_posA = (ours->HiTh - ours->LoTh) / slew_posA;
	slew_posB *= 1e6;
	slew_posB = (ours->HiTh - ours->LoTh) / slew_posB;

	slew_negA *= 1e6;
	slew_negA = (ours->HiTh - ours->LoTh) / slew_negA;
	slew_negB *= 1e6;
	slew_negB = (ours->HiTh - ours->LoTh) / slew_negB;

	//remove DUT input voltage using DOAL DAC
	hw.opamp->force(pin_group.INN_PINS,0.0);

	//switch off DUT
	hw.vi->set_dc(pin.VPSP_F,0.0,10e-3);
	hw.vi->set_dc(pin.VPSN_F,0.0,15e-3);
	//disconnect load
	hw.opamp->disconnect_load(pin_group.OUT_PINS);
	hw.opamp->reset();


	smartDatalog(slew_posA, POWER_UNIT, 1, pin.A_OP_TIMING, DATALOG_AVG);
	smartDatalog(slew_negA, POWER_UNIT, 2, pin.A_OP_TIMING, DATALOG_AVG);
	smartDatalog(slew_posB, POWER_UNIT, 3, pin.B_OP_TIMING, DATALOG_AVG);
	smartDatalog(slew_negB, POWER_UNIT, 4, pin.B_OP_TIMING, DATALOG_AVG);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 5, pin.DummyPin);	

}
