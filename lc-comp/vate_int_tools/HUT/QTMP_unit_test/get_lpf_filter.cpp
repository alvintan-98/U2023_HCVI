//==============================================================================
// get_lpf_filter.cpp (User function)
//
//	void get_lpf_filter_user_init(test_function& func)
//	void get_lpf_filter(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "get_lpf_filter.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void get_lpf_filter_user_init(test_function& func)
{
	get_lpf_filter_params *ours;
	ours = (get_lpf_filter_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void get_lpf_filter(test_function& func)
{
	// The two lines below must be the first two in the function.
	get_lpf_filter_params *ours;
	ours = (get_lpf_filter_params *)func.params;


	int path = 0;
	const char	*patt_path	= "Data_Files\\Patterns\\qtmp_test_patterns.do";
	char label_name[128];
	double period,frequency;
	msDouble VminChannel(pin_group.QTMP_CH);
	msDouble VmaxChannel(pin_group.QTMP_CH);
	VminChannel = -2.5;
	VmaxChannel = 2.5;

	double voh = 2.5*0.75;
	double vol = 2.5*0.15;
	double voh_hyst = 0.02;
	double vol_hyst = 0.02;
	UINT32 num_avg  =  10;
	double arm_pre_level = 0.01;
	double llimit;  
	double hlimit;
	msDouble meas_result_avg_A(pin.QTMP_CH_A, 1);
	msDouble meas_result_avg_B(pin.QTMP_CH_B, 1);
	msDouble meas(pin_group.QTMP_CH);

	msInt status_A(pin.QTMP_CH_A,1);
	msInt status_B(pin.QTMP_CH_B,1);
	double timeout = 100e-3;
	int subtest_number = 1;

	hw.time->reset();
	hw.QTMP->initialize(alias.QTMP_12);
	hw.CBITS->initialize(alias.CBITS_23);
	hw.ddp->reset();
	hw.ddp->set_defaults();
	hw.ddp->release_patterns_and_waveforms();
	load_DDP_pattern_and_timings();
	hw.ddp->set_data_format(pin_group.DDP_CH1_Group, NRZ);

	//set up paths
//	hw.time->set_path_high_z(pin_group.QTMP_CH, VminChannel, VmaxChannel); //Direct path
	
	hw.time->connect(pin_group.QTMP_CH);
	hw.time->set_absolute_threshold_mode(pin_group.QTMP_CH);
	hw.time->abort(pin_group.QTMP_AB);
	UF.Timer.Delay(10e-3);

	for(path = 0; path < 4; path++)
	{

		switch(path)
		{
		case 0:	 //Direct Path, No Filter
			period = 1.0/32e6;
			frequency = 32.0;//MHz
			sprintf(label_name,"sqa_32MHz_pulsewidth_start");
			setup_DDP(CLOCK_32MHZ);
			hw.time->set_path_low_z(pin_group.QTMP_CH, VminChannel, VmaxChannel); //Direct path
			hw.time->set_filter_none(pin_group.QTMP_CH);
			llimit = 40e6-1;
			hlimit = 40e8+1;
			break;
		case 1:  //Direct Path, 10MHz Filter
			period = 1.0/10e6;
			frequency = 10.0;//MHz
			sprintf(label_name,"sqa_10MHz_pulsewidth_start");
			setup_DDP(CLOCK_10MHZ);
			hw.time->set_path_high_z(pin_group.QTMP_CH, VminChannel, VmaxChannel); //Direct path
			hw.time->set_filter_lpf(pin_group.QTMP_CH, 10e6);
			llimit = 10e6 - 1;
			hlimit = 10e6 + 1;
			break;
		case 2:  //Direct Path, 1MHz Filter
			period = 1.0/1.0e6;
			frequency = 1.0;//MHz
			sprintf(label_name,"sqa_1MHz_pulsewidth_start");
			setup_DDP(CLOCK_1MHZ);
			hw.time->set_path_high_z(pin_group.QTMP_CH, VminChannel, VmaxChannel); //Direct path
			hw.time->set_filter_lpf(pin_group.QTMP_CH, 1e6);
			llimit = 1e6 - 1;
			hlimit = 1e6 + 1;
			break;
		case 3:	 //Direct Path, 100kHz Filter
			period = 1.0/100.0e3;
			frequency = 0.1;//MHz
			sprintf(label_name,"sqa_100kHz_pulsewidth_start");
			setup_DDP(CLOCK_100KHZ);
			hw.time->set_path_high_z(pin_group.QTMP_CH, VminChannel, VmaxChannel); //Direct path
			hw.time->set_filter_lpf(pin_group.QTMP_CH, 100.0e3);
			llimit = 100e3 - 1;
			hlimit = 100e3 + 1;
			break;

		}

		msDouble FCO(pin_group.QTMP_CH);
		hw.time->get_lpf_filter(pin_group.QTMP_CH, FCO);

		//********************************************
		//datalog results 
		START_SERIALIZATION
			UF.DataLog.SetSubtestNote(subtest_number, SiteI, "QTMPA");
		UF.DataLog.SetSubtestLimitMinMaxDouble(subtest_number, SiteI, 1, llimit, hlimit);
		END_SERIALIZATION
			UF.DataLog.smartDatalog(FCO, POWER_MEGA, subtest_number++, pin.QTMP_CH_A); 
		//////////////////////////////////////////////////////////////////////
	}

	hw.time->disconnect(pin_group.QTMP_CH);
	hw.ddp->unload_pattern(patt_path);
	hw.ddp->disconnect(	pin_group.DDP_CH1_Group);
	hw.CBITS->initialize(alias.CBITS_23);
	hw.QTMP->initialize(alias.QTMP_12);
	hw.DPC->initialize(alias.DPC_16);
	hw.DSQ->initialize(alias.DSQ);
}
