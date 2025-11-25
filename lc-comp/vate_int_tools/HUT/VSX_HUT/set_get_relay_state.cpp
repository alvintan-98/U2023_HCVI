//==============================================================================
// set_get_relay_state.cpp (User function)
//
//	void set_get_relay_state_user_init(test_function& func)
//	void set_get_relay_state(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_get_relay_state.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_get_relay_state_user_init(test_function& func)
{
	set_get_relay_state_params *ours;
	ours = (set_get_relay_state_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************
void log_rele_mask(UINT16 mask_1,UINT16 mask_2,UINT16 pin_count,msBool& status);
void set_get_relay_state(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_get_relay_state_params *ours;
	ours = (set_get_relay_state_params *)func.params;
	printf("\n set_get_relay_state\n");
	int test_no = 1;
	msDouble meas_v_hv(pin_group.ForceHi, 10);
	msDouble meas_v_mh(pin_group.MeasHi, 10);
	msDouble meas_v_ml(pin_group.MeasLo, 10);
	msDouble force_v(pin_group.ForceHi, 10);
	UINT16 mask_1,mask_2;
	double v_range;
	msBool   status(pin_group.ForceHi);
	char     msg[256] = {0};
	double settlingTime = 2e-3;
	double holdoff = 10e-3;

	stop_message = true;
	hw.vi->disable_alarm_checking();

	hw.vi->clear_alarm_status();
	hw.vi->set_bandwidth(pin_group.ForceHi, 200);
	UF.Timer.Delay(1);

	hw.vi->connect(pin_group.ForceAndMeas);
	UF.Timer.Delay(settlingTime);
	UINT16	pin_count = meas_v_hv.get_pin_count();
	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
		if(disableSites == false)
		{
			//1-2 check that short relays are open
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->get_relay_state(alias.VSX_1,mask_2);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->get_relay_state(alias.VSX_2,mask_1);
			log_rele_mask(mask_1,mask_2,pin_count,status);
			smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
			smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
			//3-4. measure FH MH ML
			force_v = 100.0; 
			v_range = 125.0;
			hw.vi->force_v(pin_group.ForceHi,force_v, v_range);
			UF.Timer.Delay(settlingTime);
			hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, holdoff,v_range);
			smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
			smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
			//5-6
			hw.vi->measure_voltage(pin_group.MeasHi, meas_v_mh, holdoff,v_range);
			smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_1);
			smartDatalog(meas_v_mh, POWER_UNIT, test_no++, pin.MH_2);
			//7-8
			hw.vi->measure_voltage(pin_group.MeasLo, meas_v_ml, holdoff,v_range);
			smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_1);
			smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_2);
			//
			hw.vi->disconnect(pin_group.MeasLo);

			//9-10 check that ML is disconnected
			hw.vi->measure_voltage(pin_group.MeasLo, meas_v_ml, holdoff,v_range);
			smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_1);
			smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_2);

			//connect short meas relays
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->set_relay_state(alias.VSX_1,0xf,0);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->set_relay_state(alias.VSX_2,0xf,0);
			UF.Timer.Delay(settlingTime);
			//11-12 measure ML again
			hw.vi->measure_voltage(pin_group.MeasLo, meas_v_ml, holdoff,v_range);
			smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_1);
			smartDatalog(meas_v_ml, POWER_UNIT, test_no++, pin.ML_2);
			// check that short meas relays are closed
			//13-14
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->get_relay_state(alias.VSX_1,mask_2);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->get_relay_state(alias.VSX_2,mask_1);
			log_rele_mask(mask_1,mask_2,pin_count,status);
			smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
			smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->set_relay_state(alias.VSX_1,0x0,0xf);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->set_relay_state(alias.VSX_2,0x0,0xf);
			UF.Timer.Delay(settlingTime);
			// check that short meas relays are open
			//15-16
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->get_relay_state(alias.VSX_1,mask_2);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->get_relay_state(alias.VSX_2,mask_1);
			log_rele_mask(mask_1,mask_2,pin_count,status);
			smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
			smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
			//
			hw.vi->force_v(pin_group.ForceHi,0);
			hw.vi->disconnect(pin_group.All_pins);
		}
	}
	else
	{
		{
			sprintf(msg, "set_get_relay_state. Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.vi->disconnect(pin_group.All_pins);
	}
	hw.vi->enable_alarm_checking();
	stop_message = false;

}
void log_rele_mask(UINT16 mask_1,UINT16 mask_2,UINT16 pin_count,msBool& status)
{
	for(int i=0; i<pin_count;i++)
	{
		START_SERIALIZATION
			status.set_site_pin_sample_value_by_index(SiteI,i,0,FALSE);
		if(i == 0 )
		{
			switch (SiteI)
			{
			case 1:
				if((mask_1 & 0x1)!= 0)
						status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
				break;
			case 2:
				if ((mask_1 & 0x4)!= 0)
						status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
				break;
			case 3:
				if ((mask_2 & 0x1)!= 0)
					status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
				break;
			case 4:
				if ((mask_2 & 0x4)!= 0)
					status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
				break;

			}
		}
		else
		{
			switch (SiteI)
			{
			case 1:
				if ((mask_1 & 0x2)!= 0)
					status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
				break;
			case 2:
				if ((mask_1 & 0x8)!= 0)
					status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
				break;
			case 3:
				if ((mask_2 & 0x2)!= 0)
					status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
				break;
			case 4:
				if ((mask_2 & 0x8)!= 0)
					status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
				break;

			}
		}

		END_SERIALIZATION

	}
}