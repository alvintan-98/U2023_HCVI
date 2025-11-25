//==============================================================================
// Loads_chk.cpp (User function)
//
//	void Loads_chk_user_init(test_function& func)
//	void Loads_chk(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Loads_chk.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Loads_chk_user_init(test_function& func)
{
	Loads_chk_params *ours;
	ours = (Loads_chk_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Loads_chk(test_function& func)
{
	// The two lines below must be the first two in the function.
	Loads_chk_params *ours;
	ours = (Loads_chk_params *)func.params;

	char			proj_path[180]	= "";
	char			dir_name[20]	= {"Data_Files\\"};
	char			dir_pattern[20]= {"Patterns\\"};
	char			patt_path[180] = "";
	char			patt_name[20]  = "";
	char			tset_name[30]	= "Timing_acqm";
	char			patt_list[180] = "";

	char			time_file[20]	= "DDP_TT.txt";
	char			time_path[180]	= "";			    //
	char			test_name[25]	= "Loads_chk        ";

	double			p_time;
	bool			p_flag = true, use_vector = true;
	unsigned int	test_num = 0;
	msBool			f_flag(pin.DummyPin);
	msUInt			pin_f_count(pin_group.Compare_Pins);
	msDouble		T_Time(pin.DummyPin);// test time

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	//===========
	//start timer
	//===========
	tm1 = UF.Timer.GetTimeMarker(0);//start time
	p_time = 7*1e-6*10; //pattern run time 

	hw.ddp->set_pin_control(pin_group.Drive_Pins  ,PIN_STATE_CONTROL_PROGRAM,DRIVE_STATE_HI_Z);
	hw.ddp->set_pin_control(pin_group.Compare_Pins,PIN_STATE_CONTROL_PROGRAM,DRIVE_STATE_HI_Z,LOAD_STATE_ON);

	//----------------------------------------------------
	//----------- PMU Specific Parameters ----------------
	//----------------------------------------------------
	//reset ddp connections
	double			irange = 1e-3,
					isrc   = ours->ddp_src_snk_i;
	msDouble		ms_fvmi_result(pin_group.Drive_Pins),
					ms_fimv_result(pin_group.Drive_Pins);
	int				nCount,	drv_pin, cmp_pin,
					test_incr;
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins);
	status = hw.ddp->reset_pmu(); //Opening only DUT relay. 
	hw.ddp->disconnect(pin_group.Compare_Pins); //conn  K2, 3 (Driver, DUT)

	int i=0, pin_index = 0;
	//-------------------------------------------------------------------------------------------------
	// NOTE: for Loads_chk.cpp ONLY
	// if pmu_src_v (3v) > ddp_vref (2.5v) the ddp load will source i to   pmu (+current as meas by pmu)
	// if pmu_src_v (3v) < ddp_vref (3.5v) the ddp load will sink   i from pmu (-current as meas by pmu)
	//-------------------------------------------------------------------------------------------------
	//loop takes 350ms total ... x series takes 40ms 
	for(i = 1; i < 3; i++) //loop test twice for 2 Vref values to test loads, etc.
	{
		test_incr = 1 + (i-1) * 16; //either 1 or 17 for dlog
		if (i == 1){
			hw.ddp->set_load_levels(pin_group.Compare_Pins,isrc, isrc, ours->ddp_vref);  //vref=2.5v
		}else{
			hw.ddp->set_load_levels(pin_group.Compare_Pins,isrc, isrc, ours->ddp_vref+1);//vref=3.5v
		}
		UF.Common.GetGroupPinCount(pin_group.Drive_Pins, nCount);
		//------------------------------------
		//check out force voltage meas current
		//------------------------------------
		//loop takes ~12ms each = 8 * 12 = ~96ms ... x series takes <2ms
		//measure_pmu = 10ms = 10*8 = 80ms 
		//0.1+0.15+0.00065+10+.0008+0.136+0.136+0.036mS = 
		//hw.ddp->connect(cmp_pin)		= 0.100ms
		//hw.ddp->connect_pmu(drv_pin)	= 0.150ms
		//hw.ddp->set_pmu_fvmi			= 0.006ms
		//hw.ddp->measure_pmu			= 10ms .. x series <1ms
		//hw.ddp->set_pmu_fvmi			= 0.008ms
		//hw.ddp->disconnect_pmu		= 0.136ms
		//smartDatalog					= 0.037ms

//		tm_start = UF.Timer.GetTimeMarker(0);//start timer
		for(pin_index = 0; pin_index < nCount; pin_index++)
		{	// ---pmu---->-----drv_pin------>----DDP LB-->---------cmp_pin-------->
			// pmu (3V)-->drv_pin-----/\/\-->0----------->0---(500ua load level)---
			//						50 Ohms
			// ms_fimv_result = 500ma or -500ma from cmp_pin load (expected measurement)
			
			//This function receives the pin ID by pin index in the group
			UF.Common.GetGroupPinMemberIndex(pin_group.Drive_Pins,   pin_index, drv_pin);
			UF.Common.GetGroupPinMemberIndex(pin_group.Compare_Pins, pin_index, cmp_pin);

			hw.ddp->connect(cmp_pin); //conn  K2, 3 (Driver, DUT)
			status = hw.ddp->set_pmu_fvmi(drv_pin, ours->pmu_src_v, irange);
				status = hw.ddp->connect_pmu(drv_pin);
			UF.Timer.Delay(10e-3);
			status = hw.ddp->measure_pmu(drv_pin, ms_fvmi_result, ours->holdoff); //takes 10ms .. x series <1ms

			//status = hw.ddp->set_pmu_fvmi(drv_pin, 0, 0); //8us
			if (pin_index == 6)
				UF.Timer.Delay(0.0); //debug chan 10

			hw.ddp->disconnect(cmp_pin); //conn  K2, 3 (Driver, DUT)
			hw.ddp->disconnect(drv_pin); //conn  K2, 3 (Driver, DUT)

			//Each test is corresponding to one pin in the group, so
			//pin_index + 1 is one based index of test which correspond to drv_pin
			smartDatalog(ms_fvmi_result,POWER_MICRO, pin_index + test_incr, drv_pin, DATALOG_AVG);//37us
		}
		//tm_stop = UF.Timer.GetTimeMarker(0);//stop timer
		//timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time
		//------------------------------------
		//check out force current meas voltage
		//------------------------------------
		irange = 1e-3;
		tm_start = UF.Timer.GetTimeMarker(0);//start timer
		for(pin_index = 0; pin_index < nCount; pin_index++) 
		{	// <--pmu---> <-----drv_pin------> <--DDP LB--> <-------cmp_pin----->
			// pmu (0ma)-->drv_pin-----/\/\---0------------0---(-500ua load level)
			//						50 Ohms
			// ms_fimv_result = 2.5v or 3.5v cmp_pin vref (expected measurement)

			//This function receives the pin ID by pin index in the group
			UF.Common.GetGroupPinMemberIndex(pin_group.Drive_Pins, pin_index, drv_pin);
			UF.Common.GetGroupPinMemberIndex(pin_group.Compare_Pins, pin_index, cmp_pin);

			hw.ddp->connect(cmp_pin); //conn  K2, 3 (Driver, DUT)
			status = hw.ddp->set_pmu_fimv(drv_pin, 0e-3, irange);//.006ms
			status = hw.ddp->measure_pmu(drv_pin, ms_fimv_result, 1e-3);//meas VRef .. 10ms

	 		status = hw.ddp->set_pmu_fimv(drv_pin, 0e-3, irange); //set pin to fv 0v fi 0ma
			hw.ddp->disconnect(cmp_pin); //conn  K2, 3 (Driver, DUT)
			//status = hw.ddp->disconnect(cmp_pin); 

			//Each test is corresponding to one pin in the group, so
			//pin_index + 1 is one based index of test which correspond to drv_pin
			smartDatalog(ms_fimv_result,POWER_UNIT, pin_index + 8 + test_incr, drv_pin, DATALOG_AVG);
		}
		tm_stop = UF.Timer.GetTimeMarker(0);//stop timer
		timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time
		UF.Timer.Delay(0e-3); 
	}

	// wrap it up
	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins); //verified with visualISE

	//=========================================================
	//stop timer and calc time difference, d1
	//=========================================================
	tm2 = UF.Timer.GetTimeMarker(0);
	d1  = UF.Timer.TimeMarkerDelta(tm1, tm2);

	strcat(time_path, proj_path); //strcat: concatenate strings
	strcat(time_path, time_file);
	strcat(test_name,"\t%f \n"); //t=tab n=nothing %f=decimal

	if (write_time_file){
		close_tt_file = false; //WARNING set true if last test being run
		write_this_file(time_path, test_name, d1/2); //make look like CX print out
		write_this_file(time_path, test_name, d1/2);
	}else{
		printf(test_name,d1/2);
		printf(test_name,d1/2);
	}
	//log time ... Want only 1 site active to log test time
	START_SERIALIZATION;
		UF.Timer.Delay(0);
		UF.Site.DisableAllSites();
		UF.Site.EnableSite(SiteI);
		break; //only want 1 site active for dlog of test time
	END_SERIALIZATION;

	test_num=32;
	T_Time.set_value(d1); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, ++test_num, pin.DummyPin);
	UF.Site.EnableAllSites();
	//=========================================================}
}
