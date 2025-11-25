//==============================================================================
// vio_dual_B.cpp (User function)
//
//	void vio_dual_B_user_init(test_function& func)
//	void vio_dual_B(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "vio_dual_B.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void vio_dual_B_user_init(test_function& func)
{
	vio_dual_B_params *ours;
	ours = (vio_dual_B_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void vio_dual_B(test_function& func)
{
	// The two lines below must be the first two in the function.
	vio_dual_B_params *ours;
	ours = (vio_dual_B_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	double MeasVioA_avg, MeasVioB_avg, oal_ia_osA_avg, oal_ia_osB_avg;
	double MeasDelay = ours->MeasDelay;
	double max_limA,min_limA, max_limB,min_limB;

	msDouble MeasVioA(pin.A_INP,ours->Nsamples),MeasVioB(pin.B_INP,ours->Nsamples);
	msDouble oal_ia_osA(pin.A_INP,ours->Nsamples),oal_ia_osB(pin.B_INP,ours->Nsamples);
	msDouble Vccp(pin.VPSP_F),Vccn(pin.VPSN_F);
	msDouble Vout(pin_group.OUT_PINS);

	msDouble ia_rangeA(pin.A_INP);
	msDouble ia_rangeB(pin.B_INP);
	msDouble poleA(pin.A_INP),zeroA(pin.A_INP);
	msDouble poleB(pin.B_INP),zeroB(pin.B_INP);

	MeasVioA_avg = MeasVioB_avg = oal_ia_osA_avg = oal_ia_osB_avg = 0; 

	hw.vi->connect(pin_group.VPS_PINS);
	hw.vi->set_dc(pin.VPSP_F,0.0, VPSP_RNG);
	hw.vi->set_dc(pin.VPSN_F,0.0, VPSN_RNG);
	UF.Timer.Delay(2e-3);

	UF.DataLog.GetSubtestLimitMaxDouble (1, FIRST_SITE, 1, max_limA);
	UF.DataLog.GetSubtestLimitMinDouble (1, FIRST_SITE, 1, min_limA);
	UF.DataLog.GetSubtestLimitMaxDouble (2, FIRST_SITE, 1, max_limB);
	UF.DataLog.GetSubtestLimitMinDouble (2, FIRST_SITE, 1, min_limB);
	
	poleA = poleB = 3000./65535.;
	zeroA = zeroB = 1000./65535.;

	////// Measure IA offset ///////////////////
	ia_rangeA = max(fabs(max_limA), fabs(min_limA));
	ia_rangeB = max(fabs(max_limB), fabs(min_limB));

	hw.relay->close(pin.RLY_SHORT_IP); //short op amp input pins together
	UF.Timer.Delay(1e-3);

	hw.opamp->measure_vio(pin.A_INP, poleA,zeroA, OPEN_LOOP, CLOSED_INPUT, ia_rangeA, MeasDelay, oal_ia_osA);//dut input shorted
	hw.opamp->measure_vio(pin.B_INP, poleB,zeroB, OPEN_LOOP, CLOSED_INPUT, ia_rangeB, MeasDelay, oal_ia_osB);	 //dut input shorted
	
	hw.relay->open(pin.RLY_SHORT_IP);
	poleA = poleB = ours->PoleStab;
	zeroA = zeroB = ours->ZeroStab;

	////// Turn Dut On /////////////////////////
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp-ours->Vcm, VPSP_RNG);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn-ours->Vcm, VPSN_RNG);
	hw.opamp->force(pin.A_OUT,ours->Vout-ours->Vcm);
	hw.opamp->force(pin.B_OUT,ours->Vout-ours->Vcm);

	msDouble vro_vA(pin.A_INP);
	msDouble vro_vB(pin.B_INP);
	vro_vA = vro_vB = ours->Vout-ours->Vcm;
	UF.Timer.Delay(2e-3);
	
	//// Open IA short and do measurement /////
	hw.opamp->measure_vio(pin.A_INP, poleA, zeroA, vro_vA, CLOSED_LOOP, OPEN_INPUT, ia_rangeA, MeasDelay, MeasVioA);
	hw.opamp->measure_vio(pin.B_INP, poleB, zeroB, vro_vB, CLOSED_LOOP, OPEN_INPUT, ia_rangeB, MeasDelay, MeasVioB);

	MeasVioA -= oal_ia_osA;
	MeasVioB -= oal_ia_osB;

	/////datalog result
	smartDatalog(MeasVioA, POWER_MILLI, 1, pin.A_INP, DATALOG_AVG);
	smartDatalog(MeasVioB, POWER_MILLI, 2, pin.B_INP, DATALOG_AVG);

	//***************************************
	InstrumentSetup(); 
	//***************************************

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 3, pin.DummyPin);	
}
