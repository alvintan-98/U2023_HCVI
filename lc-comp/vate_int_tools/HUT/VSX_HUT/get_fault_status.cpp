//==============================================================================
// get_fault_status.cpp (User function)
//
//	void get_fault_status_user_init(test_function& func)
//	void get_fault_status(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "get_fault_status.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void get_fault_status_user_init(test_function& func)
{
	get_fault_status_params *ours;
	ours = (get_fault_status_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************
void log_fault(UINT16 chan_mask_1,UINT16 fault_1,UINT16 chan_mask_2,UINT16 fault_2,UINT16 pin_count,msBool& status);
void get_fault_status(test_function& func)
{
	// The two lines below must be the first two in the function.
	get_fault_status_params *ours;
	ours = (get_fault_status_params *)func.params;
	printf("\n get_fault_status\n");
	int i =0;
	//stop generate error messages
	char     msg[256] = {0};
	msBool status(pin_group.ForceHi);
	msDouble meas_v_hv_1024(pin_group.ForceHi,1);
	UINT16 fault_1,fault_2, chan_mask_1,chan_mask_2;

	int test_no = 1;
	hw.vi->disable_alarm_checking();
	double holdoff = 2500e-3;
	stop_message = true;
	UF.Timer.Delay(2);
	hw.vi->clear_alarm_status();
	UINT16	pin_count = meas_v_hv_1024.get_pin_count();

	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
	
		if(disableSites == false)
		{
			//1.make certain that we don't have fault 
			hw.vi->clear_alarm_status();
			//hw.vi->did_alarm_occur(pin_group.ForceHi,status);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->get_fault_status(alias.VSX_2,fault_1,chan_mask_1);
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->get_fault_status(alias.VSX_1,fault_2,chan_mask_2);
			log_fault(chan_mask_1,fault_1,chan_mask_2,fault_2,pin_count,status);
			smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
			smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);

			//set_fault out of energy
			hw.vi->measure_current(pin_group.ForceHi, meas_v_hv_1024, holdoff);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->get_fault_status(alias.VSX_2,fault_1,chan_mask_1);
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->get_fault_status(alias.VSX_1,fault_2,chan_mask_2);
			log_fault(chan_mask_1,fault_1,chan_mask_2,fault_2,pin_count,status);

			smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
			smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
			// reset alarms 
			UF.Timer.Delay(3);
			hw.vi->clear_alarm_status(pin_group.ForceHi);
			UF.Timer.Delay(0.5);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->get_fault_status(alias.VSX_2,fault_1,chan_mask_1);
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->get_fault_status(alias.VSX_1,fault_2,chan_mask_2);
			log_fault(chan_mask_1,fault_1,chan_mask_2,fault_2,pin_count,status);
			smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
			smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);

			//check interlocks faults

			//open interlocks' relays on the Board
			if(pEnable_Disable_HV_Cable_Relay)
			{
				pEnable_Disable_HV_Cable_Relay(4, BOARD_CONNECTOR_B, false);
				pEnable_Disable_HV_Cable_Relay(4, BOARD_CONNECTOR_A, false);
				pEnable_Disable_HV_Cable_Relay(17, BOARD_CONNECTOR_A, false);
				pEnable_Disable_HV_Cable_Relay(17, BOARD_CONNECTOR_B, false);
				pEnable_Disable_HV_Cable_Relay(10, BOARD_CONNECTOR_A, false);
				pEnable_Disable_HV_Cable_Relay(10, BOARD_CONNECTOR_B, false);
			}
			UF.Timer.Delay(1);
			//check faults
			hw.vi->clear_alarm_status(pin_group.ForceHi);
			UF.Timer.Delay(1);
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
				hw.VSX->get_fault_status(alias.VSX_2,fault_1,chan_mask_1);
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
				hw.VSX->get_fault_status(alias.VSX_1,fault_2,chan_mask_2);
			log_fault(chan_mask_1,fault_1,chan_mask_2,fault_2,pin_count,status);
			smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
			smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
			//restore interlocks
			if(pEnable_Disable_HV_Cable_Relay)
			{
				pEnable_Disable_HV_Cable_Relay(4, BOARD_CONNECTOR_B, true);
				pEnable_Disable_HV_Cable_Relay(4, BOARD_CONNECTOR_A, true);
				pEnable_Disable_HV_Cable_Relay(17, BOARD_CONNECTOR_A, true);
				pEnable_Disable_HV_Cable_Relay(17, BOARD_CONNECTOR_B, true);
				pEnable_Disable_HV_Cable_Relay(10, BOARD_CONNECTOR_A, true);
				pEnable_Disable_HV_Cable_Relay(10, BOARD_CONNECTOR_B, true);
			}
			//run is_instrument ready to restore 
			UF.Timer.Delay(1);
			hw.vi->is_instrument_ready(pin_group.ForceHi,6,status);
			if ( EQUAL != Compare(status, TRUE) ) 
			{
				sprintf(msg, "get_fault_status.Interlocks. Instrument is not ready");
				ErrorMessage(msg);
			}

			hw.vi->disconnect(pin_group.All_pins);
			UF.Timer.Delay(3);
			hw.vi->clear_alarm_status();
			hw.vi->enable_alarm_checking();
			stop_message = false;
		}
	}
	else
	{
		{
			sprintf(msg, "get_fault_status. Instrument is not ready");
			ErrorMessage(msg);
		}
		
		hw.vi->disconnect(pin_group.All_pins);
	}
	hw.vi->enable_alarm_checking();
	stop_message = false;
}
void log_fault(UINT16 chan_mask_1,UINT16 fault_1,UINT16 chan_mask_2,UINT16 fault_2,UINT16 pin_count,msBool& status)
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
						if ((chan_mask_1 & 0x1)!= 0)
						{
							if(fault_1 != 0)
								status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
						}
					break;
					case 2:
						if ((chan_mask_1 & 0x4)!= 0)
						{
							if(fault_1 != 0)
								status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
						}
						break;
					case 3:
						if ((chan_mask_2 & 0x1)!= 0)
						{
							if(fault_2 != 0)
								status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
						}
						break;
					case 4:
						if ((chan_mask_2 & 0x4)!= 0)
						{
							if(fault_2 != 0)
								status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
						}
						break;

					}
				}
				else
				{
					switch (SiteI)
					{
					case 1:
						if ((chan_mask_1 & 0x2)!= 0)
						{
							if(fault_1 != 0)
								status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
						}
					break;
					case 2:
						if ((chan_mask_1 & 0x8)!= 0)
						{
							if(fault_1 != 0)
								status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
						}
						break;
					case 3:
						if ((chan_mask_2 & 0x2)!= 0)
						{
							if(fault_2 != 0)
								status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
						}
						break;
					case 4:
						if ((chan_mask_2 & 0x8)!= 0)
						{
							if(fault_2 != 0)
								status.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
						}
						break;

					}
				}

			END_SERIALIZATION

		}

}