//==============================================================================
// VRange_Power_Meas.cpp (User function)
//
//	void VRange_Power_Meas_user_init(test_function& func)
//	void VRange_Power_Meas(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "VRange_Power_Meas.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void VRange_Power_Meas_user_init(test_function& func)
{
	VRange_Power_Meas_params *ours;
	ours = (VRange_Power_Meas_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void VRange_Power_Meas(test_function& func)
{
	// The two lines below must be the first two in the function.
	VRange_Power_Meas_params *ours;
	ours = (VRange_Power_Meas_params *)func.params;

	int i, site;
	double power, meas_result_v, meas_result_i;
	msDouble vresult(pin.VSX1_F_A, 10);
	msDouble iresult(pin.VSX1_F_A, 10);
	msDouble Meas_Power_125V(pin.VSX1_F_A, 10);
	msDouble Meas_Power_250V(pin.VSX1_F_A, 10);
	msDouble Meas_Power_625V(pin.VSX1_F_A, 10);
	msDouble Meas_Power_1250V(pin.VSX1_F_A, 10);

	msBool	 vsx_status_a (pin.VSX1_F_A,1);
//    vsx_status_a =  VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA, pin_group.ALL_MA); //single pin for board init, pins to connect 
//	UF.Timer.Delay(10e-3);

	hw.vi->set_bandwidth(pin.VSX1_F_A, 800);
	hw.vi->connect(pin.VSX1_F_A);

	hw.relay->close(pin.k105_205);
	hw.relay->close(pin.k102_202);
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(pin.VSX1_F_A, 125, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	UF.Timer.Delay(20e-3);
	hw.vi->measure_dc(pin.VSX1_F_A, 125, 10e-3, 200e-6, vresult, iresult); 
	for (site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		for (i = 0; i < 10; i++)
		{
			iresult.get_site_pin_sample_value(site, pin.VSX1_F_A, i, &meas_result_i);
			vresult.get_site_pin_sample_value(site, pin.VSX1_F_A, i, &meas_result_v);
			power = meas_result_i * meas_result_v;  //expecting 0.3125W
			Meas_Power_125V.set_site_pin_sample_value(site, pin.VSX1_F_A, i, power);
		}
	}

	hw.vi->force_v(pin.VSX1_F_A, 250, 250, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_dc(pin.VSX1_F_A, 250, 10e-3, 200e-6, vresult, iresult); 
	for (site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		for (i = 0; i < 10; i++)
		{
			iresult.get_site_pin_sample_value(site, pin.VSX1_F_A, i, &meas_result_i);
			vresult.get_site_pin_sample_value(site, pin.VSX1_F_A, i, &meas_result_v);
			power = meas_result_i * meas_result_v;  //expecting 1.250W
			Meas_Power_250V.set_site_pin_sample_value(site, pin.VSX1_F_A, i, power);
		}
	}

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.relay->open(pin.k102_202);  //disconnect 50k load
	hw.relay->close(pin.k103_203); //connect 300k load
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(pin.VSX1_F_A, 625, 625, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_dc(pin.VSX1_F_A, 625, 10e-3, 200e-6, vresult, iresult); 
	for (site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		for (i = 0; i < 10; i++)
		{
			iresult.get_site_pin_sample_value(site, pin.VSX1_F_A, i, &meas_result_i);
			vresult.get_site_pin_sample_value(site, pin.VSX1_F_A, i, &meas_result_v);
			power = meas_result_i * meas_result_v;  //expecting 1.302W
			Meas_Power_625V.set_site_pin_sample_value(site, pin.VSX1_F_A, i, power);
		}
	}

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.relay->open(pin.k103_203); //disconnect 300k load
	hw.relay->close(pin.k104_204); //connect 1M load
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(pin.VSX1_F_A, 1250, 1250, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay*10);
	hw.vi->measure_dc(pin.VSX1_F_A, 1250, 2e-3, 1200e-6, vresult, iresult); 
	for (site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		for (i = 0; i < 10; i++)
		{
			iresult.get_site_pin_sample_value(site, pin.VSX1_F_A, i, &meas_result_i);
			vresult.get_site_pin_sample_value(site, pin.VSX1_F_A, i, &meas_result_v);
			power = meas_result_i * meas_result_v;  //expecting 1.5625W
			Meas_Power_1250V.set_site_pin_sample_value(site, pin.VSX1_F_A, i, power);
		}
	}

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);
	hw.vi->disconnect(pin.VSX1_F_A);

	hw.relay->open(pin.k105_205);
	hw.relay->open(pin.k104_204);

	smartDatalog(Meas_Power_125V,  POWER_UNIT, 1, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(Meas_Power_250V,  POWER_UNIT, 2, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(Meas_Power_625V,  POWER_UNIT, 3, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(Meas_Power_1250V, POWER_UNIT, 4, pin.VSX1_F_A, DATALOG_AVG, 7); 

	//HVSX_EOT(pin_group.ALL_FB,pin_group.ALL_MB,pin_group.ALL_CBITS);
}
