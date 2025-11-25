//==============================================================================
// en_disable_measure_filter.cpp (User function)
//
//	void en_disable_measure_filter_user_init(test_function& func)
//	void en_disable_measure_filter(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "en_disable_measure_filter.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void en_disable_measure_filter_user_init(test_function& func)
{
	en_disable_measure_filter_params *ours;
	ours = (en_disable_measure_filter_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void en_disable_measure_filter(test_function& func)
{
	// The two lines below must be the first two in the function.
	en_disable_measure_filter_params *ours;
	ours = (en_disable_measure_filter_params *)func.params;
	printf("\n en_disable_measure_filter\n");
		int test_no = 1;
	stop_message = true;
	msDouble meas_v_hv_D(pin_group.ForceHi, 10);
	msDouble meas_v_hv_E(pin_group.ForceHi, 10);
	msDouble average_diff(pin_group.ForceHi);
	msDouble force_v(pin_group.ForceHi);
	double v_range = 125;;
	msBool   status(pin_group.ForceHi);
	char     msg[256] = {0};
	double settlingTime = 100e-6;
	double voltmeterDelay = 500e-6;

	hw.vi->disable_alarm_checking();
	hw.vi->set_bandwidth(pin_group.ForceHi, 200);
	hw.vi->connect(pin_group.ForceAndMeas);
	hw.vi->clear_alarm_status();
	hw.vi->force_v(pin_group.ForceHi,0, v_range);
	UF.Timer.Delay(4);
	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE)) 
	{
		if( disableSites ==false)
		{
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->set_sample_period(alias.VSX_1,0xf,5e-6,VSX_MEASURE_V);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->set_sample_period(alias.VSX_2,0xf,5e-6,VSX_MEASURE_V);
			v_range = 125.0;

			//Measure enabled filter.
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->enable_measure_filter(alias.VSX_1,0xf);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->enable_measure_filter(alias.VSX_2,0xf);
			force_v = 100.0; 
			v_range = 125.0;
			hw.vi->force_v(pin_group.ForceHi,force_v, v_range);
			UF.Timer.Delay(settlingTime);
			hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv_E, voltmeterDelay,v_range);

			hw.vi->force_v(pin_group.ForceHi,0, v_range);
			UF.Timer.Delay(1e-3);
			//disable filter
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->disable_measure_filter(alias.VSX_1,0xf);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->disable_measure_filter(alias.VSX_2,0xf);

			//3-4
			hw.vi->force_v(pin_group.ForceHi,force_v, v_range);
			UF.Timer.Delay(settlingTime);
			hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv_D, voltmeterDelay,v_range);

			UINT16	pin_count = meas_v_hv_D.get_pin_count();
			double aver_D,aver_E;

			for(int i=0; i<pin_count;i++)
			{
				START_SERIALIZATION
					meas_v_hv_D.get_avg(SiteI,i,&aver_D);
				meas_v_hv_E.get_avg(SiteI,i,&aver_E);
				if(aver_D > aver_E)
					average_diff.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
				else
					average_diff.set_site_pin_sample_value_by_index(SiteI,i,0,FALSE);
				END_SERIALIZATION

			}

			smartDatalog(average_diff, POWER_UNIT, test_no++, pin.FH_1);
			smartDatalog(average_diff, POWER_UNIT, test_no++, pin.FH_2);


			//
			hw.vi->force_v(pin_group.ForceHi,0);
			hw.vi->disconnect(pin_group.All_pins);
		}
	}
	else
	{
		{
			sprintf(msg, "en_disable_measure_filter. Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.vi->disconnect(pin_group.All_pins);
	}
	hw.vi->enable_alarm_checking();
	stop_message = true;
}
