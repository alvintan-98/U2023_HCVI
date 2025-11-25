//==============================================================================
// get_gate_credit.cpp (User function)
//
//	void get_gate_credit_user_init(test_function& func)
//	void get_gate_credit(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "get_gate_credit.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void get_gate_credit_user_init(test_function& func)
{
	get_gate_credit_params *ours;
	ours = (get_gate_credit_params *)func.params;

	// !!!! User initialization code below this comment (do not remove comment)

	// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void get_gate_credit(test_function& func)
{
	// The two lines below must be the first two in the function.
	get_gate_credit_params *ours;
	ours = (get_gate_credit_params *)func.params;
	//////////////////////////////////////////////////////////////////////
	//	Provide low of energy status (3.13)
	//	Change force voltage to 0V and delay to give the channel time to recover energy credit.
	//	Use clear_alarm_status() to clear alarm.
	//	Use did_alarm_occur() again to be sure that alarm is cleared.
	////////////////////////////////////////////////////////////////////////////////
	printf("\n get_gate_credit\n");
	msBool status(pin_group.ForceHi);
	msDouble meas_v_hv_1024(pin_group.ForceHi,10);
	int test_no = 1;
	double holdoff = 1250e-3;
	msDouble state(pin.DummyPin);
	double start_credit1_1=0,start_credit1_2=0,start_credit1_3=0,start_credit1_4=0;
	double start_credit2_1=0,start_credit2_2=0,start_credit2_3=0,start_credit2_4=0;
	double credit1_1=0,credit1_2=0,credit1_3=0,credit1_4=0;
	double credit2_1=0,credit2_2=0,credit2_3=0,credit2_4=0;
	char     msg[256] = {0};
	hw.vi->disable_alarm_checking();
	stop_message = true;
	hw.vi->force_v(pin_group.ForceHi,0,125);
	//UF.Timer.Delay(5);
	hw.vi->clear_alarm_status();
	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
		if(disableSites == false)
		{
			hw.vi->measure_current(pin_group.ForceHi, meas_v_hv_1024, holdoff);
			UF.Timer.Delay(10);
			hw.vi->clear_alarm_status();
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
			{
				hw.VSX->get_gate_credit(alias.VSX_1,VSX_CS_CHAN_0,start_credit1_1);
				hw.VSX->get_gate_credit(alias.VSX_1,VSX_CS_CHAN_1,start_credit1_2);
				hw.VSX->get_gate_credit(alias.VSX_1,VSX_CS_CHAN_2,start_credit1_3);
				hw.VSX->get_gate_credit(alias.VSX_1,VSX_CS_CHAN_3,start_credit1_4);
			}
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
			{
				hw.VSX->get_gate_credit(alias.VSX_2,VSX_CS_CHAN_0,start_credit2_1);
				hw.VSX->get_gate_credit(alias.VSX_2,VSX_CS_CHAN_1,start_credit2_2);
				hw.VSX->get_gate_credit(alias.VSX_2,VSX_CS_CHAN_2,start_credit2_3);
				hw.VSX->get_gate_credit(alias.VSX_2,VSX_CS_CHAN_3,start_credit2_4);
			}
			hw.vi->measure_current(pin_group.ForceHi, meas_v_hv_1024, holdoff);
			hw.vi->clear_alarm_status();
			UF.Timer.Delay(2);
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
			{
				hw.VSX->get_gate_credit(alias.VSX_1,VSX_CS_CHAN_0,credit1_1);
				hw.VSX->get_gate_credit(alias.VSX_1,VSX_CS_CHAN_1,credit1_2);
				hw.VSX->get_gate_credit(alias.VSX_1,VSX_CS_CHAN_2,credit1_3);
				hw.VSX->get_gate_credit(alias.VSX_1,VSX_CS_CHAN_3,credit1_4);
			}
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
			{
				hw.VSX->get_gate_credit(alias.VSX_2,VSX_CS_CHAN_0,credit2_1);
				hw.VSX->get_gate_credit(alias.VSX_2,VSX_CS_CHAN_1,credit2_2);
				hw.VSX->get_gate_credit(alias.VSX_2,VSX_CS_CHAN_2,credit2_3);
				hw.VSX->get_gate_credit(alias.VSX_2,VSX_CS_CHAN_3,credit2_4);
			}
			hw.vi->did_alarm_occur(pin_group.ForceHi,status);
			hw.vi->force_v(pin_group.ForceHi,0);
			hw.vi->disconnect(pin_group.All_pins);
			UF.Timer.Delay(1);
			hw.vi->clear_alarm_status();
			msDouble gate_cred(pin_group.ForceHi);
			BOOL credit_diff[2][4];
			for (int j=0;j<2;j++)
				for(int k = 0; k<4;k++)
					credit_diff[j][k] = FALSE;

			if((start_credit1_1  - credit1_1) > 0) credit_diff[0][0]= TRUE;
			if(( start_credit1_2  -credit1_2) >0) credit_diff[0][1] =TRUE;
			if(( start_credit1_3  -credit1_3) >0) credit_diff[0][2] =TRUE;
			if(( start_credit1_4 - credit1_4) >0) credit_diff[0][3] =TRUE;
			if((start_credit2_1  - credit2_1) > 0) credit_diff[1][0]= TRUE;
			if(( start_credit2_2  -credit2_2) >0) credit_diff[1][1] =TRUE;
			if(( start_credit2_3  -credit2_3) >0) credit_diff[1][2] =TRUE;
			if(( start_credit2_4 - credit2_4) >0) credit_diff[1][3] =TRUE;


			UINT16	pin_count = gate_cred.get_pin_count();
			for(int i=0; i<pin_count;i++)
			{
				START_SERIALIZATION
					//	gate_cred.set_site_pin_sample_value_by_index(SiteI,i,0,credit_diff[i][SiteI-1]);
					//gate_cred.set_site_pin_sample_value_by_index(SiteI,i,0,FALSE);
					if(i == 0 )//FH1
					{
						switch (SiteI)
						{
						case 1:
							gate_cred.set_site_pin_sample_value_by_index(SiteI,i,0,credit_diff[1][0]);
							break;
						case 2:
							gate_cred.set_site_pin_sample_value_by_index(SiteI,i,0,credit_diff[1][2]);
							break;
						case 3:
							gate_cred.set_site_pin_sample_value_by_index(SiteI,i,0,credit_diff[0][0]);
							break;
						case 4:
							gate_cred.set_site_pin_sample_value_by_index(SiteI,i,0,credit_diff[0][2]);
							break;

						}
					}
					else
					{
						switch (SiteI)
						{
						case 1:
							gate_cred.set_site_pin_sample_value_by_index(SiteI,i,0,credit_diff[1][1]);
							break;
						case 2:
							gate_cred.set_site_pin_sample_value_by_index(SiteI,i,0,credit_diff[1][3]);
							break;
						case 3:
							gate_cred.set_site_pin_sample_value_by_index(SiteI,i,0,credit_diff[0][1]);
							break;
						case 4:
							gate_cred.set_site_pin_sample_value_by_index(SiteI,i,0,credit_diff[0][3]);
							break;
						}
					}
					END_SERIALIZATION

			}

			smartDatalog(gate_cred, POWER_UNIT, test_no++, pin.FH_1);
			smartDatalog(gate_cred, POWER_UNIT, test_no++, pin.FH_2);
			//
			hw.vi->force_v(pin_group.ForceHi,0);
			hw.vi->disconnect(pin_group.All_pins);
	}	
	}
	else
	{
		{
			sprintf(msg, "get_gate_credit. Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.vi->disconnect(pin_group.All_pins);
	}
	hw.vi->enable_alarm_checking();
	stop_message = false;
}
