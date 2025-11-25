//==============================================================================
// ib_dual.cpp (User function)
//
//	void ib_dual_user_init(test_function& func)
//	void ib_dual(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "ib_dual.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void ib_dual_user_init(test_function& func)
{
	ib_dual_params *ours;
	ours = (ib_dual_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void ib_dual(test_function& func)
{
	// The two lines below must be the first two in the function.
	ib_dual_params *ours;
	ours = (ib_dual_params *)func.params;


	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	msDouble MeasIb_pos(pin_group.INP_PINS,ours->Nsamples);
	msDouble MeasIb_neg(pin_group.INN_PINS,ours->Nsamples);
	msDouble MeasIb_os(pin_group.INP_PINS,ours->Nsamples);

	msDouble pole(pin_group.INP_PINS);
	msDouble zero(pin_group.INP_PINS);

	msDouble vro_v(pin_group.INP_PINS);
	msDouble vro_vNeg(pin_group.INN_PINS);

	msDouble poleNeg(pin_group.INN_PINS);
	msDouble zeroNeg(pin_group.INN_PINS);

	pole = ours->PoleStab;
	zero = ours->ZeroStab;
	poleNeg = ours->PoleStab;
	zeroNeg = ours->ZeroStab;

	vro_v = ours->Vout-ours->Vcm;

	//kb
	opamp_close_relay(OAL_EXT_RLY_DRV);

	hw.vi->connect(pin_group.VPS);
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp-ours->Vcm,10e-3);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn-ours->Vcm,15e-3);

	UF.Timer.Delay(2e-3);
	//perform measurements
	hw.opamp->measure_input_bias(pin_group.INP_PINS, pole, zero, vro_v, POSITIVE_SELECT, ours->MeasDelay, MeasIb_pos);
	hw.opamp->measure_input_bias(pin_group.INN_PINS, poleNeg, zeroNeg, vro_vNeg, NEGATIVE_SELECT, ours->MeasDelay, MeasIb_neg);
	//reset device
	hw.vi->set_dc(pin_group.VPSP,0.0,10e-3);
	hw.vi->set_dc(pin_group.VPSN,0.0,15e-3);
	hw.vi->set_dc(pin_group.VPS,0.0,100e-6);
	opamp_open_mode(OAL_MEAS_I_IN); //kb
	hw.opamp->reset();

	int site_idx = 0, pin_idx = 0;
	int Nsamples = ours->Nsamples;
	int sample =0;
	int pin_count = MeasIb_pos.get_pin_count();  

	//now calculate offsets
	double ofs_a, ofs_b;
	for(site_idx = FIRST_SITE; site_idx <= LAST_SITE; site_idx++)
	{
		for (pin_idx = 0; pin_idx < pin_count; pin_idx++)
		{
			for(sample = 0; sample < Nsamples; sample++)
			{
				MeasIb_pos.get_site_pin_sample_value_by_index(site_idx, pin_idx, sample, &ofs_a);
				MeasIb_neg.get_site_pin_sample_value_by_index(site_idx, pin_idx, sample, &ofs_b);
				MeasIb_os.set_site_pin_sample_value_by_index(site_idx, pin_idx, sample, ofs_a-ofs_b);
			}
		}
	}

	smartDatalog(MeasIb_pos, POWER_NANO, 1, pin.A_INP, DATALOG_AVG);
	smartDatalog(MeasIb_neg, POWER_NANO, 2, pin.A_INN, DATALOG_AVG);
	smartDatalog(MeasIb_os, POWER_NANO, 3, pin.A_INP, DATALOG_AVG);
	smartDatalog(MeasIb_pos, POWER_NANO, 4, pin.B_INP, DATALOG_AVG);
	smartDatalog(MeasIb_neg, POWER_NANO, 5, pin.B_INN, DATALOG_AVG);
	smartDatalog(MeasIb_os, POWER_NANO, 6, pin.B_INP, DATALOG_AVG);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 7, pin.DummyPin);	

}
