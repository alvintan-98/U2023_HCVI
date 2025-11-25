//==============================================================================
// Relay_Control.cpp (User function)
//
//	void Relay_Control_user_init(test_function& func)
//	void Relay_Control(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Relay_Control.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Relay_Control_user_init(test_function& func)
{
	Relay_Control_params *ours;
	ours = (Relay_Control_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Relay_Control(test_function& func)
{
	// The two lines below must be the first two in the function.
	Relay_Control_params *ours;
	ours = (Relay_Control_params *)func.params;

	UINT64			relayMask, relay_state1, relay_state2, relay_state3;
	msUInt64		all_states(pin.DummyPin);
	msDouble		relay_status(pin.DummyPin);
	bool			overRange = false;
	unsigned int	test_num = 0;
	msDouble		T_Time(pin.DummyPin);// test time

	//--------------------------------------------------------------
	//ddp relay connections ... use visualISE to see PMU relay state
	//				 PMU  
	//				 ABUS1
	//				 ABUS2  BUS   DUT  Driver
	//				 /--\   /--\  /--\  /--\
	//close_relay(0x 0007   0000  0000  FFFF)
	//--------------------------------------------------------------

	//start timer
	tm_start = UF.Timer.GetTimeMarker(0.0);	// Start marker (corresponds to 0)
	set_levels_tool(ours->levels_file); //relayMask=00 0000 FFFF FFFF

	relayMask = 0x7FFFFFFFFFFFF;
	status = hw.DPC->open_relay(alias.DDP_Site1,relayMask);	  
	status = hw.DPC->open_relay(alias.DDP_Site2,relayMask);	  
	status = hw.DPC->open_relay(alias.DDP_Site3,relayMask);	  

	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask=00 0000 0000 0000
	status = hw.DPC->get_relay_state(alias.DDP_Site2,relay_state2);	//relayMask=00 0000 0000 0000
	status = hw.DPC->get_relay_state(alias.DDP_Site3,relay_state3);	//relayMask=00 0000 0000 0000

	relay_status = 0;

	START_SERIALIZATION;
		if (s==1){
			if (relay_state1 != 0)					//pass
				relay_status.set_site_value(SiteI, 1);  //fail
			}else if (s==2){
			if (relay_state2 != 0)					//pass
				relay_status.set_site_value(SiteI, 1);  //fail
			}else{
			if (relay_state3 != 0)					//pass
				relay_status.set_site_value(SiteI, 1);  //fail
			}				
	END_SERIALIZATION;

	test_num = test_num + 1; //1. Init Relay State - Open All
	smartDatalog(relay_status, POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	status = hw.DPC->close_relay(alias.DDP_Site1,0xFFFF);			//close  DRIVER_1 thru DRIVER_16 relays
	status = hw.DPC->close_relay(alias.DDP_Site2,0xFFFF);			//close  DRIVER_1 thru DRIVER_16 relays
	status = hw.DPC->close_relay(alias.DDP_Site3,0xFFFF);			//close  DRIVER_1 thru DRIVER_16 relays

	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask=0 0000 0000 FFFF
	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state2);	//relayMask=0 0000 0000 FFFF
	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state3);	//relayMask=0 0000 0000 FFFF

	status = hw.DPC->close_relay(alias.DDP_Site1,0xFFFF0000);		//close  DUT_1 thru DUT_16 relays
	status = hw.DPC->close_relay(alias.DDP_Site2,0xFFFF0000);		//close  DUT_1 thru DUT_16 relays
	status = hw.DPC->close_relay(alias.DDP_Site3,0xFFFF0000);		//close  DUT_1 thru DUT_16 relays

	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask=0 0000 FFFF FFFF
	status = hw.DPC->get_relay_state(alias.DDP_Site2,relay_state2);	//relayMask=0 0000 FFFF FFFF
	status = hw.DPC->get_relay_state(alias.DDP_Site3,relay_state3);	//relayMask=0 0000 FFFF FFFF

	status = hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);
	status = hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);

	status = hw.DPC->close_relay(alias.DDP_Site1,0xFFFF00000000);	//close  BUS_1 thru BUS_16 relays
	status = hw.DPC->close_relay(alias.DDP_Site2,0xFFFF00000000);	//close  BUS_1 thru BUS_16 relays
	status = hw.DPC->close_relay(alias.DDP_Site3,0xFFFF00000000);	//close  BUS_1 thru BUS_16 relays

	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask=0 FFFF FFFF FFFF
	status = hw.DPC->get_relay_state(alias.DDP_Site2,relay_state2);	//relayMask=0 FFFF FFFF FFFF
	status = hw.DPC->get_relay_state(alias.DDP_Site3,relay_state3);	//relayMask=0 FFFF FFFF FFFF

	status = hw.DPC->close_relay(alias.DDP_Site1,0x7000000000000);	//close  PMU, ABUS_1, ABUS_2 relays
	status = hw.DPC->close_relay(alias.DDP_Site2,0x7000000000000);	//close  PMU, ABUS_1, ABUS_2 relays
	status = hw.DPC->close_relay(alias.DDP_Site3,0x7000000000000);	//close  PMU, ABUS_1, ABUS_2 relays

	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask=7 FFFF FFFF FFFF
	status = hw.DPC->get_relay_state(alias.DDP_Site2,relay_state2);	//relayMask=7 FFFF FFFF FFFF
	status = hw.DPC->get_relay_state(alias.DDP_Site2,relay_state3);	//relayMask=

	relay_status = 0;
	START_SERIALIZATION;
		if (s==1){
			if (relay_state1 != 0x7FFFFFFFFFFFF)	//pass
				relay_status.set_site_value(SiteI, 1);  //fail
			}else if (s==2){
			if (relay_state2 != 0x7FFFFFFFFFFFF)	//pass
				relay_status.set_site_value(SiteI, 1);  //fail
			}else{
			if (relay_state3 != 0x7FFFFFFFFFFFF)	//pass
				relay_status.set_site_value(SiteI, 1);  //fail
			}				
	END_SERIALIZATION;
	test_num = test_num + 1;//2. Next Relay State - Close All
	smartDatalog(relay_status, POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//-----------------------------------
	// disconnect_all relay check
	//-----------------------------------
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->disconnect_all();
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask=0 0000 0000 0000
	status = hw.DPC->get_relay_state(alias.DDP_Site2,relay_state2);	//relayMask=0 0000 0000 0000
	status = hw.DPC->get_relay_state(alias.DDP_Site3,relay_state3);	//relayMask=0 0000 0000 0000

	relay_status = 0;
	START_SERIALIZATION;
		if (SiteI==1){
			if (relay_state1 != 0x0)					//pass
				relay_status.set_site_value(SiteI, 1);  //fail
		}else if (SiteI==2){
			if (relay_state2 != 0x0)					//pass
				relay_status.set_site_value(SiteI, 1);  //fail
		}else{
			if (relay_state3 != 0x0)					//pass
				relay_status.set_site_value(SiteI, 1);  //fail
			}				
	END_SERIALIZATION;
	test_num = test_num + 1;//3. disconnect_all API
	smartDatalog(relay_status, POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//-----------------------------------
	// reset_pmu relay check
	//-----------------------------------
	relayMask = 0x0001; //close  DRIVER_1 
	status = hw.DPC->close_relay(alias.DDP_Site1,relayMask);  
	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask=0 0000 0000 0001
	status = hw.DPC->get_relay_state(alias.DDP_Site2,relay_state2);	//relayMask=0 0000 0000 0000
	status = hw.DPC->get_relay_state(alias.DDP_Site3,relay_state3);	//relayMask=0 0000 0000 0000

	status = hw.ddp->connect_pmu(pin_group.Drive_Pins); 
	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask=0x0001 00FF 00FF 0000

	status = hw.ddp->disconnect(pin_group.Drive_Pins); //leaves pmu connected
	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask=0x0001 0000 0000 0000

	status = hw.ddp->disconnect_all(pin_group.Drive_Pins);//opens pmu too
	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask=0x0000 0000 0000 0000

	status = hw.ddp->reset_pmu(); 
	status = hw.ddp->connect_pmu(pin_group.Drive_Pins); 

	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask= 1 00FF 00FF 0000

	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->reset_pmu(pin_group.Drive_Pins);
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask= 0 00FF 00FF 0000
	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state2);	//relayMask= 0 00FF 00FF 0000
	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state3);	//relayMask= 0 00FF 00FF 0000
	status = hw.ddp->disconnect_pmu(pin_group.Drive_Pins); 

	relay_status = 0;
	START_SERIALIZATION;
		if (SiteI==1){
			if (relay_state1 != 0x000FF00FF0000)	//pass
				relay_status.set_site_value(SiteI, 1);  //fail
		}else if (SiteI==2){
			if (relay_state2 != 0x000FF00FF0000)	//pass
				relay_status.set_site_value(SiteI, 1);  //fail
		}else{
			if (relay_state3 != 0x000FF00FF0000)	//pass
				relay_status.set_site_value(SiteI, 1);  //fail
		}				
	END_SERIALIZATION;
	//test_num = test_num + 1;//4. reset_pmu
	//smartDatalog(relay_status, POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//-----------------------------------------------------
	//			check DPC Initialize
	//-----------------------------------------------------
	status = hw.ddp->set_pmu_fvmi(pin_group.Drive_Pins,0,1.1e-6);
	status = hw.ddp->connect_pmu(pin_group.Drive_Pins); 
	relayMask = 0x7FFFFFFFFFFFF; //close  DRIVER_1 
	status = hw.DPC->close_relay(alias.DDP_Site1,relayMask);//close DRIVER,DUT,BUS,PMU,ABUS1&3
	status = hw.DPC->close_relay(alias.DDP_Site2,relayMask);
	status = hw.DPC->close_relay(alias.DDP_Site3,relayMask);
	
	//verify relays close
	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask= 1 00FF 00FF 0000
	status = hw.DPC->get_relay_state(alias.DDP_Site2,relay_state2);	//relayMask= 1 00FF 00FF 0000
	status = hw.DPC->get_relay_state(alias.DDP_Site3,relay_state3);	//relayMask= 1 00FF 00FF 0000

	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	//best practice: be sure to initialize only sites that are active 
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	START_SERIALIZATION;
		if (SiteI==1){
			status = hw.DPC->initialize(alias.DDP_Site1); 
		}else if (SiteI==2){
			status = hw.DPC->initialize(alias.DDP_Site2);
		}else{
			status = hw.DPC->initialize(alias.DDP_Site3);
		}
	END_SERIALIZATION;
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

	//verify relays open. use VisualISE too
	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask= 0 0000 0000 0000
	status = hw.DPC->get_relay_state(alias.DDP_Site2,relay_state2);	//relayMask= 0 0000 0000 0000
	status = hw.DPC->get_relay_state(alias.DDP_Site3,relay_state3);	//relayMask= 0 0000 0000 0000

	relay_status = 0;
	START_SERIALIZATION;
				if (SiteI==1){
					if (relay_state1 != 0)					//pass
						relay_status.set_site_value(SiteI, 1);  //fail
				}else if (SiteI==2){
					if (relay_state2 != 0)					//pass
						relay_status.set_site_value(SiteI, 1);  //fail
				}else{
					if (relay_state3 != 0)					//pass
						relay_status.set_site_value(SiteI, 1);	//fail
				}				
	END_SERIALIZATION;

	test_num = test_num + 1;//4. Initialize DPC API
	smartDatalog(relay_status, POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//-----------------------------------
	// set_default check
	//-----------------------------------
	status = hw.DPC->close_relay(alias.DDP_Site1,0x7FFFFFFFFFFFF);	//close  PMU, ABUS_1, ABUS_2 relays

	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask=7 FFFF FFFF FFFF
	status = hw.DPC->get_relay_state(alias.DDP_Site2,relay_state2);	//relayMask=0 0000 0000 0000
	status = hw.DPC->get_relay_state(alias.DDP_Site3,relay_state3);	//relayMask=0 0000 0000 0000

	status = hw.ddp->set_pmu_fimv(pin.DD_CH1,0e-3,1e-6); //force 0ma on 1uA range
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->set_defaults();
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

	//Open VisualIse and check PMU to be reset to FVMI, 0V, 1ma range

	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state1);	//relayMask=0 0000 0000 0000
	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state2);	//relayMask=0 0000 0000 0000
	status = hw.DPC->get_relay_state(alias.DDP_Site1,relay_state3);	//relayMask=0 0000 0000 0000

	relay_status = 0;
	START_SERIALIZATION;
		if (SiteI==1){
			if (relay_state1 != 0x0)				//pass
				relay_status.set_site_value(SiteI, 1);  //fail
		}else if (SiteI==2){
			if (relay_state2 != 0x0)				//pass
				relay_status.set_site_value(SiteI, 1);	//fail
		}else{
			if (relay_state3 != 0x0)				//pass
				relay_status.set_site_value(SiteI, 1);  //fail
		}				

	END_SERIALIZATION;

	test_num = test_num + 1;//5. set_default
	smartDatalog(relay_status, POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//wrap it up
	hw.ddp->disconnect_all();

	//=========================================================
	//stop timer and calc time difference, d1
	//=========================================================
	tm2 = UF.Timer.GetTimeMarker(0);
	d1  = UF.Timer.TimeMarkerDelta(tm1, tm2);

	//log time ... Want only 1 site active to log test time
	START_SERIALIZATION;
		UF.Timer.Delay(0);
		UF.Site.DisableAllSites();
		UF.Site.EnableSite(SiteI);
		break; //only want 1 site active for dlog of test time
	END_SERIALIZATION;

	T_Time.set_value(d1); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_UNIT, ++test_num, pin.DummyPin);
	UF.Site.EnableAllSites();
}
