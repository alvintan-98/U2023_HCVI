//==============================================================================
// PMU_vi_chk_2.cpp (User function)
//
//	void PMU_vi_chk_2_user_init(test_function& func)
//	void PMU_vi_chk_2(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "PMU_vi_chk_2.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void PMU_vi_chk_2_user_init(test_function& func)
{
	PMU_vi_chk_2_params *ours;
	ours = (PMU_vi_chk_2_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void PMU_vi_chk_2(test_function& func)
{
	// The two lines below must be the first two in the function.
	PMU_vi_chk_2_params *ours;
	ours = (PMU_vi_chk_2_params *)func.params;
	char			proj_path[180]	= "";
	char			dir_name[20]	= {"Data_Files\\"};
	char			dir_pattern[20]= {"Patterns\\"};
	char			patt_path[180] = "";
	char			patt_name[20]  = "";
	char			tset_name[30]	= "Timing_acqm";
	char			patt_list[180] = "";

	char			time_file[20]	= "DDP_TT.txt";
	char			time_path[180]	= "";			    //
	char			test_name[25]	= "PMU_vi_chk       ";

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
	tm1 = UF.Timer.GetTimeMarker(0);

	//----------------------------------------------------
	//----------- PMU Specific Parameters ----------------
	//----------------------------------------------------
	double			irange = ours->pmu_src_i,
					isrc   = ours->pmu_src_i;
	msDouble		ms_fvmi_result(pin_group.Compare_Pins), //Drive_Pins
					ms_fimv_result(pin_group.Compare_Pins);   //Drive_Pins
	int				nCount,	drv_pin, cmp_pin;

	ms_fvmi_result = 1;

	UF.Common.GetGroupPinCount(pin_group.Drive_Pins, nCount);
	//-----------------------------------
	//check out force voltage meas current
	//-----------------------------------
	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);
	for(int pin_index = 0; pin_index < nCount; pin_index++)
	{	//			   <--drv_pin--> <--DDP LB--> <--cmp_pin>--> <---pmu--->
		// drv_pin (5v)-----/\/\----0------------0---cmp_pin----<--(5.5V)pmu
		//				  50 Ohms
		// ms_fimv_result = 5.5v-5v/50 = 10ma (expected measurement)

		//This function receives the pin ID by pin index in the group
		UF.Common.GetGroupPinMemberIndex(pin_group.Drive_Pins, pin_index, drv_pin);
		UF.Common.GetGroupPinMemberIndex(pin_group.Compare_Pins, pin_index, cmp_pin);
		hw.ddp->connect(drv_pin);
		hw.ddp->set_pmu_fvmi(cmp_pin, ours->pmu_src_v, irange);

		hw.ddp->measure_pmu(cmp_pin, ms_fvmi_result, ours->holdoff); //conn pmu to cmp_pin
		hw.ddp->set_pmu_fvmi(cmp_pin, 0, 0); //set pin to fv 0v fi 0ma
		hw.ddp->disconnect(drv_pin);
		//Each test is corresponding to one pin in the group, so
		//pin_index + 1 is one based index of test which correspond to cmp_pin
		smartDatalog(ms_fvmi_result,POWER_MILLI, pin_index + 1, cmp_pin, DATALOG_AVG);
	}
	//------------------------------------
	//check out force current meas voltage
	//------------------------------------
	irange = ours->pmu_src_i;
	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);//uses Resource Map
	isrc = 10e-3;
	for(int pin_index = 0; pin_index < nCount; pin_index++) 
	{	//			   <--drv_pin--> <--DDP LB--> <--cmp_pin>--> <---pmu--->
		// drv_pin (5v)-----/\/\----0------------0---cmp_pin----<--(-10ma)pmu
		//				  50 Ohms
		// ms_fimv_result = 5.5v-5v/50 = 4.5v (expected measurement)

		//This function receives the pin ID by pin index in the group
		UF.Common.GetGroupPinMemberIndex(pin_group.Drive_Pins,   pin_index, drv_pin);
		UF.Common.GetGroupPinMemberIndex(pin_group.Compare_Pins, pin_index, cmp_pin);
		hw.ddp->connect(drv_pin);
		hw.ddp->set_pmu_fimv(cmp_pin, 0, irange);
		hw.ddp->set_pmu_fimv(cmp_pin, -isrc, irange);

		hw.ddp->measure_pmu(cmp_pin, ms_fimv_result, ours->holdoff);//meas VRef
		hw.ddp->set_pmu_fimv(cmp_pin, 0e-3, irange); //set pin to fv 0v fi 0ma
		hw.ddp->disconnect(drv_pin);

		//Each test is corresponding to one pin in the group, so
		//pin_index + 1 is one based index of test which correspond to cmp_pin
		smartDatalog(ms_fimv_result,POWER_UNIT, pin_index + 8 + 1, cmp_pin, DATALOG_AVG);
	}
	
	// wrap it up
	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
	hw.ddp->disconnect_all(pin_group.All_Digital_Pins); //verified with visualISE
	hw.ddp->reset_pmu();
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
		write_this_file(time_path, test_name, d1);
	}else{
		printf(test_name,d1/2);//print to testdbg2
	}

	//log time ... Want only 1 site active to log test time
	START_SERIALIZATION;
		UF.Timer.Delay(0);
		UF.Site.DisableAllSites();
		UF.Site.EnableSite(SiteI);
		break; //only want 1 site active for dlog of test time
	END_SERIALIZATION;

	test_num=16;
	T_Time.set_value(d1); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, ++test_num, pin.DummyPin);
	UF.Site.EnableAllSites();
	//=========================================================}
}
