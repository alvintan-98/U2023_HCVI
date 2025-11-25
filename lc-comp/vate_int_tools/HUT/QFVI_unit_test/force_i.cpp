//==============================================================================
// force_i.cpp (User function)
//
//	void force_i_user_init(test_function& func)
//	void force_i(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "force_i.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void force_i_user_init(test_function& func)
{
	force_i_params *ours;
	ours = (force_i_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void force_i(test_function& func)
{
	// The two lines below must be the first two in the function.
	force_i_params *ours;
	ours = (force_i_params *)func.params;

	hw.vi->disable_alarm_checking();
	hw.CBITS->initialize(alias.CBITS_23);
	hw.DVI->initialize(alias.DVI_9);
	hw.MUX->initialize(alias.MUX_20);
	hw.MUX->initialize(alias.MUX_24);
	hw.QFVI->initialize(alias.QFVI_2);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	BOOL status = TRUE;


	msDouble force_i_pos(pin.force_h);		// positive current below clamping region
	msDouble force_i_neg(pin.force_h);		// negative current below clamping region
	msDouble vclamp_hi(pin.force_h);
	msDouble vclamp_lo(pin.force_h);
	msDouble force_i_pos_clamp(pin.force_h);		// positive current causes voltage hi clamping
	msDouble force_i_neg_clamp(pin.force_h);		// negative current causes voltage lo clamping
	double irange = ours->i_range;
	msDouble vval_smv_meas1(pin.sense_h, 5);
	msDouble vval_smv_meas2(pin.sense_h, 5);
	msDouble vval_smv_meas3(pin.sense_h);//, 5);
	msDouble vval_smv_meas4(pin.sense_h, 5);
	msDouble vval_dbv_meas1(pin.sense_h, 5);
	msDouble vval_dbv_meas2(pin.sense_h, 5);
	msDouble vval_dbv_meas3(pin.sense_h);//, 5);
	msDouble vval_dbv_meas4(pin.sense_h, 5);

	if(UF.Site.IsSiteActive(1))force_i_pos.set_site_pin_value(1, pin.force_h, ours->i_pos_noclamp_site1);
	if(UF.Site.IsSiteActive(1))force_i_neg.set_site_pin_value(1, pin.force_h, ours->i_neg_noclamp_site1);
	if(UF.Site.IsSiteActive(2))force_i_pos.set_site_pin_value(2, pin.force_h, ours->i_pos_noclamp_site2);
	if(UF.Site.IsSiteActive(2))force_i_neg.set_site_pin_value(2, pin.force_h, ours->i_neg_noclamp_site2);
	if(UF.Site.IsSiteActive(3))force_i_pos.set_site_pin_value(3, pin.force_h, ours->i_pos_noclamp_site3);
	if(UF.Site.IsSiteActive(3))force_i_neg.set_site_pin_value(3, pin.force_h, ours->i_neg_noclamp_site3);
	if(UF.Site.IsSiteActive(4))force_i_pos.set_site_pin_value(4, pin.force_h, ours->i_pos_noclamp_site4);
	if(UF.Site.IsSiteActive(4))force_i_neg.set_site_pin_value(4, pin.force_h, ours->i_neg_noclamp_site4);

	if(UF.Site.IsSiteActive(1))vclamp_hi.set_site_pin_value(1, pin.force_h, ours->vclamp_hi_site1);
	if(UF.Site.IsSiteActive(1))vclamp_lo.set_site_pin_value(1, pin.force_h, ours->vclamp_lo_site1);
	if(UF.Site.IsSiteActive(2))vclamp_hi.set_site_pin_value(2, pin.force_h, ours->vclamp_hi_site2);
	if(UF.Site.IsSiteActive(2))vclamp_lo.set_site_pin_value(2, pin.force_h, ours->vclamp_lo_site2);
	if(UF.Site.IsSiteActive(3))vclamp_hi.set_site_pin_value(3, pin.force_h, ours->vclamp_hi_site3);
	if(UF.Site.IsSiteActive(3))vclamp_lo.set_site_pin_value(3, pin.force_h, ours->vclamp_lo_site3);
	if(UF.Site.IsSiteActive(4))vclamp_hi.set_site_pin_value(4, pin.force_h, ours->vclamp_hi_site4);
	if(UF.Site.IsSiteActive(4))vclamp_lo.set_site_pin_value(4, pin.force_h, ours->vclamp_lo_site4);

	force_i_pos_clamp = ours->i_pos_clamp;
	force_i_neg_clamp = ours->i_neg_clamp;



	hw.relay->close(pin_group.group_conf1);					// QFVI channels structured as four independent supplies
	UF.Timer.Delay(0.1);
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// connects force and sense relays
	UF.Timer.Delay(0.001);


// force_i() test with smart var-s
//
//
	// test of force_i() with positive v/i outside of clamping region //////////////////////////
	hw.vi->force_i(pin.force_h, force_i_pos, irange, vclamp_lo, vclamp_hi);
	if(!status)
		MessageBox(0, "error in force_i() function", "force_i()", MB_OK);

	hw.vi->gate_on(pin.force_h);
	UF.Timer.Delay(0.005);
	hw.vi->measure_voltage(pin.sense_h, vval_smv_meas1, 1e-3);
	hw.vi->force_i(pin.force_h, 0.0, irange, vclamp_lo, vclamp_hi);		// temporary, should be deleted after gate_off has been implemented
	hw.QFVI->initialize(alias.QFVI_2);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();// temporary, should be deleted after gate_off has been implemented
	hw.vi->gate_off(pin.force_h);



	// test of force_i() with negative v/i outside of clamping region //////////////////////////
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// temporary, should be deleted after gate_off has been implemented
	UF.Timer.Delay(0.001);									// temporary, should be deleted after gate_off has been implemented

	hw.vi->force_i(pin.force_h, force_i_neg, irange, vclamp_lo, vclamp_hi);
	if(!status)
		MessageBox(0, "error in force_i() function", "force_i()", MB_OK);

	hw.vi->gate_on(pin.force_h);
	UF.Timer.Delay(0.005);
	hw.vi->measure_voltage(pin.sense_h, vval_smv_meas2, 1e-3);
	hw.vi->force_i(pin.force_h, 0.0, irange, vclamp_lo, vclamp_hi);		// temporary, should be deleted after gate_off has been implemented
	hw.QFVI->initialize(alias.QFVI_2);	// temporary, should be deleted after gate_off has been implemented
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	hw.vi->gate_off(pin.force_h);



	// test of force_i() with positive v/i in vclamp_hi region //////////////////////////
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// temporary, should be deleted after gate_off has been implemented
	UF.Timer.Delay(0.001);									// temporary, should be deleted after gate_off has been implemented
	hw.vi->force_i(pin.force_h, force_i_pos_clamp, irange, vclamp_lo, vclamp_hi);
	if(!status)
		MessageBox(0, "error in force_i() function", "force_i()", MB_OK);

	hw.vi->gate_on(pin.force_h);
	UF.Timer.Delay(0.005);
	hw.vi->measure_voltage(pin.sense_h, vval_smv_meas3, 1e-3);
	hw.vi->force_i(pin.force_h, 0.0, irange, vclamp_lo, vclamp_hi);		// temporary, should be deleted after gate_off has been implemented
	hw.QFVI->initialize(alias.QFVI_2);									// temporary, should be deleted after gate_off has been implemented
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	hw.vi->gate_off(pin.force_h);



	// test of force_i() with negative v/i in vclamp_lo region //////////////////////////
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// temporary, should be eliminated after gate_off has been implemented
	UF.Timer.Delay(0.001);									// temporary, should be eliminated after gate_off has been implemented

	hw.vi->force_i(pin.force_h, force_i_neg_clamp, irange, vclamp_lo, vclamp_hi);
	if(!status)
		MessageBox(0, "error in force_i() function", "force_i()", MB_OK);

	hw.vi->gate_on(pin.force_h);
	UF.Timer.Delay(0.005);
	hw.vi->measure_voltage(pin.sense_h, vval_smv_meas4, 1e-3);
	hw.vi->force_i(pin.force_h, 0.0, irange, vclamp_lo, vclamp_hi);		// temporary, should be deleted after gate_off has been implemented

	hw.QFVI->initialize(alias.QFVI_2);									// temporary, should be deleted after gate_off has been implemented
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();

	hw.vi->gate_off(pin.force_h);
// end of force_i() test with smart var-s



// force_i() test with double var-s
//
//
	double force_i_pos_dbv;				// positive current below clamping region
	double force_i_neg_dbv;				// negative current below clamping region
	double vclamp_hi_dbv;				// voltage hi clamping level
	double vclamp_lo_dbv;				// voltage lo clamping level
	double force_i_pos_clamp_dbv;		// positive current causes voltage hi clamping
	double force_i_neg_clamp_dbv;		// negative current causes voltage lo clamping

	force_i_pos.get_site_pin_sample_value(1, pin.force_h, 0, &force_i_pos_dbv);
	force_i_neg.get_site_pin_sample_value(1, pin.force_h, 0, &force_i_neg_dbv);
	vclamp_hi.get_site_pin_sample_value(1, pin.force_h, 0, &vclamp_hi_dbv);
	vclamp_lo.get_site_pin_sample_value(1, pin.force_h, 0, &vclamp_lo_dbv);
	force_i_pos_clamp.get_site_pin_sample_value(1, pin.force_h, 0, &force_i_pos_clamp_dbv);
	force_i_neg_clamp.get_site_pin_sample_value(1, pin.force_h, 0, &force_i_neg_clamp_dbv);

	// test of force_i() with positive v/i outside of clamping region //////////////////////////
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// temporary, should be deleted after gate_off has been implemented
	UF.Timer.Delay(0.001);									// temporary, should be deleted after gate_off has been implemented

	hw.vi->force_i(pin.force_h, force_i_pos_dbv, irange, vclamp_lo_dbv, vclamp_hi_dbv);
	if(!status)
		MessageBox(0, "error in force_i() function", "force_i()", MB_OK);

	hw.vi->gate_on(pin.force_h);
	UF.Timer.Delay(0.005);
	hw.vi->measure_voltage(pin.sense_h, vval_dbv_meas1, 1e-3);
	hw.vi->force_i(pin.force_h, 0.0, irange, vclamp_lo_dbv, vclamp_hi_dbv);		// temporary, should be deleted after gate_off has been implemented
	hw.QFVI->initialize(alias.QFVI_2);									// temporary, should be deleted after gate_off has been implemented
	hw.vi->gate_off(pin.force_h);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();


	// test of force_i() with negative v/i outside of clamping region //////////////////////////
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// temporary, should be deleted after gate_off has been implemented
	UF.Timer.Delay(0.001);									// temporary, should be deleted after gate_off has been implemented

	hw.vi->force_i(pin.force_h, force_i_neg_dbv, irange, vclamp_lo_dbv, vclamp_hi_dbv);
	if(!status)
		MessageBox(0, "error in force_i() function", "force_i()", MB_OK);

	hw.vi->gate_on(pin.force_h);
	UF.Timer.Delay(0.005);
	hw.vi->measure_voltage(pin.sense_h, vval_dbv_meas2, 1e-3);
	hw.vi->force_i(pin.force_h, 0.0, irange, vclamp_lo_dbv, vclamp_hi_dbv);	// temporary, should be deleted after gate_off has been implemented

	hw.QFVI->initialize(alias.QFVI_2);										// temporary, should be deleted after gate_off has been implemented
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	hw.vi->gate_off(pin.force_h);



	// test of force_i() with positive v/i in vclamp_hi region //////////////////////////
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// temporary, should be deleted after gate_off has been implemented
	UF.Timer.Delay(0.001);									// temporary, should be deleted after gate_off has been implemented

	hw.vi->force_i(pin.force_h, force_i_pos_clamp_dbv, irange, vclamp_lo_dbv, vclamp_hi_dbv);
	if(!status)
		MessageBox(0, "error in force_i() function", "force_i()", MB_OK);

	hw.vi->gate_on(pin.force_h);
	UF.Timer.Delay(0.005);
	hw.vi->measure_voltage(pin.sense_h, vval_dbv_meas3, 1e-3);
	hw.vi->force_i(pin.force_h, 0.0, irange, vclamp_lo_dbv, vclamp_hi_dbv);	// temporary, should be deleted after gate_off has been implemented
	hw.QFVI->initialize(alias.QFVI_2);										// temporary, should be deleted after gate_off has been implemented
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	hw.vi->gate_off(pin.force_h);



	// test of force_i() with negative v/i in vclamp_lo region //////////////////////////
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);	// temporary, should be eliminated after gate_off has been implemented
	UF.Timer.Delay(0.001);									// temporary, should be eliminated after gate_off has been implemented

	hw.vi->force_i(pin.force_h, force_i_neg_clamp_dbv, irange, vclamp_lo_dbv, vclamp_hi_dbv);
	if(!status)
		MessageBox(0, "error in force_i() function", "force_i()", MB_OK);

	hw.vi->gate_on(pin.force_h);
	UF.Timer.Delay(0.005);
	hw.vi->measure_voltage(pin.sense_h, vval_dbv_meas4, 1e-3);
	hw.vi->force_i(pin.force_h, 0.0, irange, vclamp_lo_dbv, vclamp_hi_dbv);	// temporary, should be deleted after gate_off has been implemented
	hw.QFVI->initialize(alias.QFVI_2);										// temporary, should be deleted after gate_off has been implemented
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();

	hw.vi->gate_off(pin.force_h);
// end force_i() test with double var-s


	hw.QFVI->initialize(alias.QFVI_2);
	hw.CBITS->initialize(alias.CBITS_23);



	smartDatalog(vval_smv_meas1, POWER_UNIT, 1, pin.sense_h);
	smartDatalog(vval_smv_meas2, POWER_UNIT, 2, pin.sense_h);
	smartDatalog(vval_smv_meas3, POWER_UNIT, 3, pin.sense_h);
	smartDatalog(vval_smv_meas4, POWER_UNIT, 4, pin.sense_h);
	smartDatalog(vval_dbv_meas1, POWER_UNIT, 5, pin.sense_h);
	smartDatalog(vval_dbv_meas2, POWER_UNIT, 6, pin.sense_h);
	smartDatalog(vval_dbv_meas3, POWER_UNIT, 7, pin.sense_h);
	smartDatalog(vval_dbv_meas4, POWER_UNIT, 8, pin.sense_h);

}
