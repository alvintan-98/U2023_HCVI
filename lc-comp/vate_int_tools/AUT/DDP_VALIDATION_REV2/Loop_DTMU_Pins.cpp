//==============================================================================
// Loop_DTMU_Pins.cpp (User function)
//
//	void Loop_DTMU_Pins_user_init(test_function& func)
//	void Loop_DTMU_Pins(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Loop_DTMU_Pins.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Loop_DTMU_Pins_user_init(test_function& func)
{
	Loop_DTMU_Pins_params *ours;
	ours = (Loop_DTMU_Pins_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Loop_DTMU_Pins(test_function& func)
{
	// The two lines below must be the first two in the function.
	Loop_DTMU_Pins_params *ours;
	ours = (Loop_DTMU_Pins_params *)func.params;
	char proj_path[180]	= "";
	char dir_name[20]	= {"Data_Files\\"};
	char dir_pattern[20]= {"Patterns\\"};
	char patt_path[180] = "";
	char patt_name[20]  = "";
	char tset_name[30]	= "Timing_acqm";
	char patt_list[180] = "";

	char			time_file[20]	= "DDP_TT.txt";
	char			time_path[180]	= "";
	char			test_name[25]	= "DTMU             ";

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

	//----------------------------------------------------
	//---------- DTMU Specific Parameters ----------------
	//----------------------------------------------------
	HISTORY_MODE_e			hist_mode;
	DTMU_ARM_HANDLE			hDTMU_Arm;
	DTMU_TRIGGER_HANDLE		hDTMU_Start;
	DTMU_TRIGGER_HANDLE		hDTMU_Stop;
	COMPARATOR_ID_e			cID = VOH;
	SLOPE_e					dtmu_slope_p = SLOPE_POSITIVE;
	SLOPE_e					dtmu_slope_n = SLOPE_NEGATIVE;

	msDouble				dpc_t(pin.DD_CH9);
	msInt					single_status(pin.DD_CH9);
	int						pin_index, nCount, drv_pin, cmp_pin;

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	tm_start = UF.Timer.GetTimeMarker(0);
	load_patt = true;
	set_timing_tool(ours->timing_file, "DTMU_mode", ours->pattern_name, ours->tset_name, load_patt);

	hw.ddp->connect(pin.DD_CH9);

	//setup HRAM
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, "arm_loop", 0, hist_mode, use_vector); // 0=offset vector

	hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
	hw.ddp->dtmu_start(pin.DD_CH9, cID, dtmu_slope_p , hDTMU_Start); 
	hw.ddp->dtmu_stop (pin.DD_CH9, cID, dtmu_slope_n , hDTMU_Stop);  
	hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm,hDTMU_Start,hDTMU_Stop, 1000e-6 ,0);

	//quick check out
	hw.ddp->start_pattern(patt_path,"arm_loop"); //ours->label_name); 
	UF.Timer.Delay(1e-3);
	hw.ddp->dtmu_read(1e-3,dpc_t,single_status);

	hw.ddp->disconnect(pin_group.Drive_Pins);
	hw.ddp->disconnect(pin_group.Compare_Pins);

	START_SERIALIZATION;
			UF.Site.EnableAllSites();//re-establish for each site loop
			hw.ddp->enable();		 //re-establish for each site loop
			UF.Site.DisableSite(SiteI);
			hw.ddp->disable(); //will apply to active ddp sites 
			UF.Site.EnableSite(SiteI);
			if (SiteI == 1){
				UF.Site.DisableSite(2);
				UF.Site.DisableSite(3);
			}else if (SiteI == 2){
				UF.Site.DisableSite(1);
				UF.Site.DisableSite(3);
			}else if (SiteI == 3){
				UF.Site.DisableSite(1);
				UF.Site.DisableSite(2);
			}
			hw.ddp->enable(); //will apply to active ddp sites 

			UF.Common.GetGroupPinCount(pin_group.Compare_Pins, nCount);
			for(pin_index = 0; pin_index < nCount; pin_index++)
			{
				UF.Common.GetGroupPinMemberIndex(pin_group.Drive_Pins,   pin_index, drv_pin);
				UF.Common.GetGroupPinMemberIndex(pin_group.Compare_Pins, pin_index, cmp_pin);
				msDouble	pw_by_pin(cmp_pin);		//leave here
				msInt		dtmu_status(cmp_pin);	//leave here

				hw.ddp->connect(drv_pin);
				hw.ddp->connect(cmp_pin);
				hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
				hw.ddp->dtmu_start(cmp_pin, cID, dtmu_slope_p , hDTMU_Start); 
				hw.ddp->dtmu_stop (cmp_pin, cID, dtmu_slope_n , hDTMU_Stop);  
				hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm,hDTMU_Start,hDTMU_Stop, 1000e-6 ,0);
		
				hw.ddp->start_pattern(patt_path,"arm_loop"); 
				hw.ddp->dtmu_read(1e-3,pw_by_pin,dtmu_status);

				hw.ddp->disconnect(drv_pin);
				hw.ddp->disconnect(cmp_pin);
				smartDatalog(pw_by_pin, POWER_NANO, pin_index +1, cmp_pin, DATALOG_AVG);//37us
			}
			UF.Site.EnableAllSites();
			hw.ddp->enable(); //applies to active sites
	END_SERIALIZATION;
	hw.ddp->disconnect(pin_group.Compare_Pins);
	status = hw.ddp->unload_pattern(patt_path);

}
