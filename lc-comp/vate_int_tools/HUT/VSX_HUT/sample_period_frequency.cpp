//==============================================================================
// sample_period_frequency.cpp (User function)
//
//	void sample_period_frequency_user_init(test_function& func)
//	void sample_period_frequency(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "sample_period_frequency.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void sample_period_frequency_user_init(test_function& func)
{
	sample_period_frequency_params *ours;
	ours = (sample_period_frequency_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void sample_period_frequency(test_function& func)
{
	// The two lines below must be the first two in the function.
	sample_period_frequency_params *ours;
	ours = (sample_period_frequency_params *)func.params;
	///////////////////////////////////////////////////////////////
	//	Set minimal period and maximal sample count
	//	Make any measurement
	//	Calculate test time.
	//	Set maximal sample period
	//	Make measurement
	//	Calculate test time and compare with previous measured test time.
	///////////////////////////////////////////////////////////////
	printf("\n sample_period_frequency\n");
	TimeMarker_t tmz;// Time Marker tmz reference
	msDouble TT1(pin.DummyPin);
	msDouble TT2(pin.DummyPin);
	int test_no = 1;

	msDouble meas_v_hv_1024(pin_group.ForceHi,1024);
	msDouble force_v(pin_group.ForceHi);
	double v_range;
	double i_range = 10e-3;
	msBool   status(pin_group.ForceHi);
	char     msg[256] = {0};
	double settlingTime = 3e-3;
	double holdoff = 1e-3;

	stop_message = true;
	hw.vi->disable_alarm_checking();
	//UF.Timer.Delay(settlingTime);
	hw.vi->clear_alarm_status();
	//hw.vi->connect(pin_group.ForceAndMeas);

	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
		if(disableSites == false)
		{
			//check voltage setting
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->set_sample_period(alias.VSX_1,0xf,5e-6,VSX_MEASURE_V);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->set_sample_period(alias.VSX_2,0xf,5e-6,VSX_MEASURE_V);

			UF.Timer.Delay(settlingTime);
			force_v = 0.0; 
			v_range = 125.0;
			hw.vi->force_v(pin_group.ForceHi,force_v, v_range);
			UF.Timer.Delay(settlingTime);
			//start timer
			tmz  = UF.Timer.GetTimeMarker(0);
			hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv_1024, holdoff,v_range);
			TT1  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
			hw.VSX->set_sample_period(alias.VSX_1,0xf,1.96605e-3,VSX_MEASURE_V);
			hw.VSX->set_sample_period(alias.VSX_2,0xf,1.96605e-3,VSX_MEASURE_V);
			UF.Timer.Delay(settlingTime);
			tmz  = UF.Timer.GetTimeMarker(0);
			hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv_1024, holdoff,v_range);
			TT2  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
			msDouble TT_diff(pin.DummyPin);
			TT_diff = TT2 - TT1;
			smartDatalog(TT_diff, POWER_MILLI, test_no++, pin.DummyPin);

			//check current setting
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->set_sample_period(alias.VSX_1,0xf,50e-6,VSX_MEASURE_I);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->set_sample_period(alias.VSX_2,0xf,50e-6,VSX_MEASURE_I);
			UF.Timer.Delay(settlingTime);

			//start timer
			tmz  = UF.Timer.GetTimeMarker(0);
			hw.vi->measure_current(pin_group.ForceHi, meas_v_hv_1024, holdoff,i_range);

			TT1  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->set_sample_period(alias.VSX_1,0xf,1.96605e-3,VSX_MEASURE_I);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->set_sample_period(alias.VSX_2,0xf,1.96605e-3,VSX_MEASURE_I);
			UF.Timer.Delay(settlingTime);
			tmz  = UF.Timer.GetTimeMarker(0);
			hw.vi->measure_current(pin_group.ForceHi, meas_v_hv_1024, holdoff,i_range);
			TT2  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
			TT_diff = TT2 - TT1;
			smartDatalog(TT_diff, POWER_MILLI, test_no++, pin.DummyPin);

			//check frequency setting
			//check voltage setting
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->set_sample_frequency(alias.VSX_1,0xf,1/5e-6,VSX_MEASURE_V);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->set_sample_frequency(alias.VSX_2,0xf,1/5e-6,VSX_MEASURE_V);

			UF.Timer.Delay(settlingTime);
			//start timer
			tmz  = UF.Timer.GetTimeMarker(0);
			hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv_1024, holdoff,v_range);
			TT1  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->set_sample_frequency(alias.VSX_1,0xf,1/1.96605e-3,VSX_MEASURE_V);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->set_sample_frequency(alias.VSX_2,0xf,1/1.96605e-3,VSX_MEASURE_V);
			UF.Timer.Delay(settlingTime);
			tmz  = UF.Timer.GetTimeMarker(0);
			hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv_1024, holdoff,v_range);
			TT2  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
			TT_diff = TT2 - TT1;
			smartDatalog(TT_diff, POWER_MILLI, test_no++, pin.DummyPin);

			//check current setting
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->set_sample_frequency(alias.VSX_1,0xf,1/50e-6,VSX_MEASURE_I);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->set_sample_frequency(alias.VSX_2,0xf,1/50e-6,VSX_MEASURE_I);
			UF.Timer.Delay(settlingTime);

			//start timer
			tmz  = UF.Timer.GetTimeMarker(0);
			hw.vi->measure_current(pin_group.ForceHi, meas_v_hv_1024, holdoff,i_range);

			TT1  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->set_sample_frequency(alias.VSX_1,0xf,1/1.96605e-3,VSX_MEASURE_I);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->set_sample_frequency(alias.VSX_2,0xf,1/1.96605e-3,VSX_MEASURE_I);
			UF.Timer.Delay(settlingTime);
			tmz  = UF.Timer.GetTimeMarker(0);
			hw.vi->measure_current(pin_group.ForceHi, meas_v_hv_1024, holdoff,i_range);
			TT2  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
			TT_diff = TT2 - TT1;
			smartDatalog(TT_diff, POWER_MILLI, test_no++, pin.DummyPin);
			//provide clear return from the test
			hw.vi->force_v(pin_group.ForceHi,0, v_range);
			hw.vi->disconnect(pin_group.All_pins);
			UF.Timer.Delay(1);
			hw.vi->clear_alarm_status();
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
			{
				hw.VSX->set_sample_period(alias.VSX_1,0xf,5e-6,VSX_MEASURE_V);
				hw.VSX->set_sample_period(alias.VSX_1,0xf,50e-6,VSX_MEASURE_I);
			}
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
			{
				hw.VSX->set_sample_period(alias.VSX_2,0xf,5e-6,VSX_MEASURE_V);
				hw.VSX->set_sample_period(alias.VSX_2,0xf,50e-6,VSX_MEASURE_I);
			}

		}
	}
	else
	{
		{
			sprintf(msg, "Sample_period_frequency. Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.vi->disconnect(pin_group.All_pins);
	}

	hw.vi->enable_alarm_checking();
	stop_message = false;

}
