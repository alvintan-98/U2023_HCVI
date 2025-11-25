//==============================================================================
// vsx.cpp (User function)
//
//	void vsx_user_init(test_function& func)
//	void vsx(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "vsx.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

#define NUMBER_OF_TESTS 200

// *************************************************************************

void vsx_user_init(test_function& func)
{
	vsx_params *ours;
	ours = (vsx_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void vsx(test_function& func)
{
	// The two lines below must be the first two in the function.
	vsx_params *ours;
	ours = (vsx_params *)func.params;

	TimeMarker_t tm = 0;

	update_factor_out("VSX");

	int sites_count = 0;											// number of sites
	int active_sites_count = 0;
	bool site1_status, site2_status, site3_status, site4_status;
	site1_status = false,
	site2_status = false,
	site3_status = false,
	site4_status = false;

	char s[1024];
	int num_of_runs = ours->num_of_runs;
	bool pin_or_pin_group = ours->pin_group_used;
	int pin_ID, pin_ID_meas_high, pin_ID_meas_low;
	char func_name[8192];
	double time_vsx[NUMBER_OF_TESTS];								// performance time of function
	hw.vi->disable_alarm_checking();
	UF.Site.GetSiteCount(sites_count);

	for(int i_site = 1; i_site <= sites_count; i_site++)
	{
		if(UF.Site.IsSiteActive(i_site))
			active_sites_count++;
	}

	int first_active_site;
	for (int i = sites_count; i > 0; i--)
		if (UF.Site.IsSiteActive(i))
			first_active_site = i;

	site1_status = UF.Site.IsSiteActive(1);
	site2_status = UF.Site.IsSiteActive(2);
	site3_status = UF.Site.IsSiteActive(3);
	site4_status = UF.Site.IsSiteActive(4);


	if (pin_or_pin_group)
	{
//		g_pin_group = true;
		pin_ID = pin_group.group_force;
		pin_ID_meas_high = pin_group.group_meas_high;
		pin_ID_meas_low = pin_group.group_meas_low;
	}
	else
	{
//		g_pin_group = false;
		pin_ID  = pin.pin1_vsx_force;
		pin_ID_meas_high = pin.pin1_vsx_meas_high;
		pin_ID_meas_low = pin.pin1_vsx_meas_low;
	}



	double		V_double;
	msDouble	V_msDouble(pin_ID);
	double		VR;

	double		I_double;
	msDouble	I_msDouble(pin_ID);
	double		IR;

	double		Iclamp_lo_double;
	double		Iclamp_hi_double;
	msDouble	Iclamp_lo_msDouble(pin_ID);
	msDouble	Iclamp_hi_msDouble(pin_ID);

	msDouble msDouble_vres_1smp(pin_ID, 1);
	msDouble msDouble_vres_1024smp(pin_ID, 1024);
	double v_meas_range;
	msDouble msDouble_ires_1smp(pin_ID, 1);
	msDouble msDouble_ires_1024smp(pin_ID, 1024);
	double i_meas_range;

	msDouble msDouble_vres_diff_1smp(pin_ID_meas_high, 1);
	msDouble msDouble_vres_diff_1024smp(pin_ID_meas_high, 1024);

//////////////////// added cases when all pins of the channel, force, measure_hi, measure_hi are groupped
	msDouble msDouble_vres_1smp_grouped_ch(pin_group.group_force_mhi_mlo, 1);
	msDouble msDouble_vres_1024smp_grouped_ch(pin_group.group_force_mhi_mlo, 1024);
	msDouble msDouble_ires_1smp_grouped_ch(pin_group.group_force_mhi_mlo, 1);
	msDouble msDouble_ires_1024smp_grouped_ch(pin_group.group_force_mhi_mlo, 1024);
//////////////////// added cases when all pins of the channel, force, measure_hi, measure_hi are groupped

	double pulse_w;
//	double load;
	double timeout;
	msBool instr_status(pin_ID);
	msBool alarm_fault_status(pin_ID);

	//// calculate the overhead of calling the methods to start and read the timer
	//TimeMarker_t tm_inaccur;
	//int RunNum = 100;
	//double factor_out = 0;

	//for(int i = 0; i < RunNum; i++)
	//{
	//	tm_inaccur = UF.Timer.GetTimeMarker(0.0);
	//	factor_out = factor_out + UF.Timer.ElapsedTime(tm_inaccur) * 1000000;
	//}
	//factor_out = factor_out/RunNum;

	int read_count = 0, write_count = 0;
	char test_desc[256] = {0};
	char msg[256] = {0};

#ifndef BENCHMARK_ONLY

	int count_delay_1_us = 0, count_delay_10_us = 0, count_delay_ms = 0, count_delay_Xbus = 0, total_delay_us = 0;
	int sum_delay_1_us, sum_delay_10_us, sum_delay_ms, sum_delay_Xbus;

	IBridge_Wrapper IDriver;
#ifdef ENABLE_IO_AND_DELAYS_TRACE
	IDriver.EnableIoTrace();
	IDriver.EnableDelaysTrace();
#else
	IDriver.DisableIoTrace();
	IDriver.DisableDelaysTrace();
#endif

	EXEC_TIME_INFO exec_time_result[NUMBER_OF_TESTS];
	memset(exec_time_result, 0, sizeof(EXEC_TIME_INFO)*NUMBER_OF_TESTS);

#endif

for(int i = 0; i < num_of_runs; i++)
{
	int TestNum = 0;
	memset(time_vsx, 0, sizeof(double)*NUMBER_OF_TESTS);


// 4.20.1.1 reset()-------------------------------------
	sprintf(func_name, "%s\t", "<reset()>");

//	IDriver.ResetDelaysCallCountAndTotal();
//	IDriver.GetDelaysCallCount();
//	IDriver.GetDelaysTotal();
	START_FUNCTION_TRACE("<reset()>");
	hw.vi->reset();
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.11.1.1 connect()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<connect(), was in disconnected state>");
	hw.vi->disconnect(pin_ID);

	START_FUNCTION_TRACE("<connect(), was in disconnected state>");
	hw.vi->connect(pin_ID);	// 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.11.1.2 connect()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<connect(), was in connected state>");
	hw.vi->connect(pin_ID);

	START_FUNCTION_TRACE("<connect(), was in connected state>");
	hw.vi->connect(pin_ID);	// 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.12.1.1 disconnect()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<disconnect(), was in connected state>");
	hw.vi->connect(pin_ID);

	START_FUNCTION_TRACE("<disconnect(), was in connected state>");
	hw.vi->disconnect(pin_ID);	// 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.12.1.2 disconnect()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<disconnect(), was in disconnected state>");
	hw.vi->disconnect(pin_ID);

	START_FUNCTION_TRACE("<disconnect(), was in disconnected state>");
	hw.vi->disconnect(pin_ID);	// 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.1.1 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), checking iclamp values from multisite vars>");

	V_msDouble.set_value(250);
	VR = 625;
	Iclamp_lo_msDouble.set_value(-20e-6);
	Iclamp_hi_msDouble.set_value(20e-6);
	hw.vi->clear_alarm_status();
	hw.vi->is_instrument_ready(pin_ID, 5, instr_status);

	hw.vi->force_v(pin_ID, V_msDouble, VR, Iclamp_lo_msDouble, Iclamp_hi_msDouble);

	Iclamp_lo_msDouble.set_value(-10e-6);
	Iclamp_hi_msDouble.set_value(10e-6);

	START_FUNCTION_TRACE("<force_v(), checking iclamp values from multisite vars>");
	hw.vi->force_v(pin_ID, V_msDouble, VR, Iclamp_lo_msDouble, Iclamp_hi_msDouble);	// 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.2.1 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), checking iclamp values from non-multisite vars>");

	V_double = 250;
	VR = 625;
	Iclamp_lo_double = -20e-6;
	Iclamp_hi_double = 20e-6;

	START_FUNCTION_TRACE("<force_v(), checking iclamp values from non-multisite vars>");
	hw.vi->force_v(pin_ID, V_double, VR, Iclamp_lo_double, Iclamp_hi_double);	// 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.3.1 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), NO V_msDouble NO VR change>");

	V_msDouble.set_value(250);
	VR = 625;

	hw.vi->force_v(pin_ID, V_msDouble, VR);

	START_FUNCTION_TRACE("<force_v(), NO V_msDouble NO VR change>");
	hw.vi->force_v(pin_ID, V_msDouble, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.3.2 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), VR_min->VR_max, V_msDouble=const>");

	V_msDouble.set_value(0);
	VR = 0;
	
	hw.vi->force_v(pin_ID, V_msDouble, VR);

	VR = 1250;

	START_FUNCTION_TRACE("<force_v(), VR_min->VR_max, V_msDouble=const>");
	hw.vi->force_v(pin_ID, V_msDouble, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.3.3 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), VR_max->VR_min, V_msDouble=const>");

	V_msDouble.set_value(0);
	VR = 1250;
	
	hw.vi->force_v(pin_ID, V_msDouble, VR);

	VR = 0;

	START_FUNCTION_TRACE("<force_v(), VR_max->VR_min, V_msDouble=const>");
	hw.vi->force_v(pin_ID, V_msDouble, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.3.4 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), VR_mid1->VR_mid2, V_msDouble=const>");

	V_msDouble.set_value(250);
	VR = 250;
	
	hw.vi->force_v(pin_ID, V_msDouble, VR);

	VR = 625;

	START_FUNCTION_TRACE("<force_v(), VR_mid1->VR_mid2, V_msDouble=const>");
	hw.vi->force_v(pin_ID, V_msDouble, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.3.5 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_msDouble_min->V_msDouble_max, VR=const>");

	V_msDouble.set_value(0);
	VR = 1250;
	
	hw.vi->force_v(pin_ID, V_msDouble, VR);

	V_msDouble.set_value(1250);

	START_FUNCTION_TRACE("<force_v(), V_msDouble_min->V_msDouble_max, VR=const>");
	hw.vi->force_v(pin_ID, V_msDouble, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.3.6 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_msDouble_max->V_msDouble_min, VR=const>");

	V_msDouble.set_value(1250);
	VR = 1250;

	hw.vi->force_v(pin_ID, V_msDouble, VR);

	V_msDouble.set_value(0);

	START_FUNCTION_TRACE("<force_v(), V_msDouble_max->V_msDouble_min, VR=const>");
	hw.vi->force_v(pin_ID, V_msDouble, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.3.7 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_msDouble_mid1->V_msDouble_mid2, VR=const>");

	V_msDouble.set_value(250);
	VR = 625;

	hw.vi->force_v(pin_ID, V_msDouble, VR);

	V_msDouble.set_value(625);

	START_FUNCTION_TRACE("<force_v(), V_msDouble_mid1->V_msDouble_mid2, VR=const>");
	hw.vi->force_v(pin_ID, V_msDouble, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.3.8 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_msDouble_min->V_msDouble_max and VR_min->VR_max>");

	V_msDouble.set_value(0);
	VR = 0;

	hw.vi->force_v(pin_ID, V_msDouble, VR);

	V_msDouble.set_value(1250);
	VR = 1250;

	START_FUNCTION_TRACE("<force_v(), V_msDouble_min->V_msDouble_max and VR_min->VR_max>");
	hw.vi->force_v(pin_ID, V_msDouble, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.3.9 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_msDouble_max->V_msDouble_min and VR_max->VR_min>");

	V_msDouble.set_value(1250);
	VR = 1250;

	hw.vi->force_v(pin_ID, V_msDouble, VR);

	V_msDouble.set_value(0);
	VR = 0;

	START_FUNCTION_TRACE("<force_v(), V_msDouble_max->V_msDouble_min and VR_max->VR_min>");
	hw.vi->force_v(pin_ID, V_msDouble, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.3.10 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_msDouble_mid1->V_msDouble_mid2 and VR_mid1->VR_mid2>");

	V_msDouble.set_value(250);
	VR = 250;

	hw.vi->force_v(pin_ID, V_msDouble, VR);

	V_msDouble.set_value(625);
	VR = 625;

	START_FUNCTION_TRACE("<force_v(), V_msDouble_mid1->V_msDouble_mid2 and VR_mid1->VR_mid2>");
	hw.vi->force_v(pin_ID, V_msDouble, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.4.1 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), NO V_double NO VR change>");

	V_double = 250;
	VR = 625;

	hw.vi->force_v(pin_ID, V_double, VR);

	START_FUNCTION_TRACE("<force_v(), NO V_double NO VR change>");
	hw.vi->force_v(pin_ID, V_double, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.4.2 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), VR_min->VR_max, V_double=const>");

	V_double = 0;
	VR = 0;
	
	hw.vi->force_v(pin_ID, V_double, VR);

	VR = 1250;

	START_FUNCTION_TRACE("<force_v(), VR_min->VR_max, V_double=const>");
	hw.vi->force_v(pin_ID, V_double, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.4.3 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), VR_max->VR_min, V_double=const>");

	V_double =0;
	VR = 1250;
	
	hw.vi->force_v(pin_ID, V_double, VR);

	VR = 0;

	START_FUNCTION_TRACE("<force_v(), VR_max->VR_min, V_double=const>");
	hw.vi->force_v(pin_ID, V_double, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.4.4 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), VR_mid1->VR_mid2, V_double=const>");

	V_double = 250;
	VR = 250;

	hw.vi->force_v(pin_ID, V_double, VR);

	VR = 625;

	START_FUNCTION_TRACE("<force_v(), VR_mid1->VR_mid2, V_double=const>");
	hw.vi->force_v(pin_ID, V_double, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.4.5 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_double_min->V_double_max, VR=const>");

	V_double = 0;
	VR = 1250;
	
	hw.vi->force_v(pin_ID, V_double, VR);

	V_double =1250;

	START_FUNCTION_TRACE("<force_v(), V_double_min->V_double_max, VR=const>");
	hw.vi->force_v(pin_ID, V_double, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.4.6 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_double_max->V_double_min, VR=const>");

	V_double =1250;
	VR = 1250;

	hw.vi->force_v(pin_ID, V_double, VR);

	V_double = 0;

	START_FUNCTION_TRACE("<force_v(), V_double_max->V_double_min, VR=const>");
	hw.vi->force_v(pin_ID, V_double, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.4.7 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_double_mid1->V_double_mid2, VR=const>");

	V_double =250;
	VR = 625;

	hw.vi->force_v(pin_ID, V_double, VR);

	V_double = 625;

	START_FUNCTION_TRACE("<force_v(), V_double_mid1->V_double_mid2, VR=const>");
	hw.vi->force_v(pin_ID, V_double, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.4.8 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_double_min->V_double_max and VR_min->VR_max>");

	V_double =0;
	VR = 0;

	hw.vi->force_v(pin_ID, V_double, VR);

	V_double = 1250;
	VR = 1250;

	START_FUNCTION_TRACE("<force_v(), V_double_min->V_double_max and VR_min->VR_max>");
	hw.vi->force_v(pin_ID, V_double, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.4.9 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_double_max->V_double_min and VR_max->VR_min>");

	V_double = 1250;
	VR = 1250;

	hw.vi->force_v(pin_ID, V_double, VR);

	V_double = 0;
	VR = 0;

	START_FUNCTION_TRACE("<force_v(), V_double_max->V_double_min and VR_max->VR_min>");
	hw.vi->force_v(pin_ID, V_double, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.4.10 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_double_mid1->V_double_mid2 and VR_mid1->VR_mid2>");

	V_double = 250;
	VR = 250;

	hw.vi->force_v(pin_ID, V_double, VR);

	V_double = 625;
	VR = 625;

	START_FUNCTION_TRACE("<force_v(), V_double_mid1->V_double_mid2 and VR_mid1->VR_mid2>");
	hw.vi->force_v(pin_ID, V_double, VR); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.5.1 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_msDouble_min->V_msDouble_max, VR=250>");

	V_msDouble.set_value(0);
	VR = 250;

	hw.vi->force_v(pin_ID, V_msDouble, VR);

	V_msDouble.set_value(1250);

	START_FUNCTION_TRACE("<force_v(), V_msDouble_min->V_msDouble_max, VR=250>");
	hw.vi->force_v(pin_ID, V_msDouble); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.5.2 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_msDouble_max->V_msDouble_min, VR=1250>");

	V_msDouble.set_value(1250);
	VR = 1250;

	hw.vi->force_v(pin_ID, V_msDouble, VR);

	V_msDouble.set_value(0);

	START_FUNCTION_TRACE("<force_v(), V_msDouble_max->V_msDouble_min, VR=1250>");
	hw.vi->force_v(pin_ID, V_msDouble); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.5.3 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_msDouble_mid1->V_msDouble_mid2, VR=250>");

	V_msDouble.set_value(250);
	VR = 250;

	hw.vi->force_v(pin_ID, V_msDouble, VR);

	V_msDouble.set_value(625);

	START_FUNCTION_TRACE("<force_v(), V_msDouble_mid1->V_msDouble_mid2, VR=250>");
	hw.vi->force_v(pin_ID, V_msDouble); 
	END_FUNCTION_TRACE;
//-------------------------------------


// 4.1.6.1 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_double_min->V_double_max, VR=250>");

	V_double = 0;
	VR = 250;

	hw.vi->force_v(pin_ID, V_double, VR);

	V_double = 1250;

	START_FUNCTION_TRACE("<force_v(), V_double_min->V_double_max, VR=250>");
	hw.vi->force_v(pin_ID, V_double); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.6.2 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_double_max->V_double_min, VR=1250>");

	V_double =1250;
	VR = 1250;

	hw.vi->force_v(pin_ID, V_msDouble, VR);

	V_double =0;

	START_FUNCTION_TRACE("<force_v(), V_double_max->V_double_min, VR=1250>");
	hw.vi->force_v(pin_ID, V_double); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.1.6.3 force_v()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<force_v(), V_double_mid1->V_double_mid2, VR=250>");

	V_double = 250;
	VR = 250;

	hw.vi->force_v(pin_ID, V_double, VR);

	V_double = 625;

	START_FUNCTION_TRACE("<force_v(), V_double_mid1->V_double_mid2, VR=250>");
	hw.vi->force_v(pin_ID, V_double); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.1.1 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), NO V_msDouble NO VR change>");

	V_msDouble.set_value(250);
	VR = 625;
	V_msDouble.set_value(20e-6);
	IR = 200e-6;

	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);

	START_FUNCTION_TRACE("<set_dc(), NO V_msDouble NO VR change>");
	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.1.2 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), VR_min->VR_max, V_msDouble=const>");

	V_msDouble.set_value(0);
//	VR = 1250;
	VR = 0;  // GMS

	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);

	VR = 1250;

	START_FUNCTION_TRACE("<set_dc(), VR_min->VR_max, V_msDouble=const>");
	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);
	END_FUNCTION_TRACE;

//-------------------------------------

// 4.2.1.3 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), VR_max->VR_min, V_msDouble=const>");

	V_msDouble.set_value(0);
	VR = 1250;

	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);

	VR = 0;

	START_FUNCTION_TRACE("<set_dc(), VR_max->VR_min, V_msDouble=const>");
	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);
	END_FUNCTION_TRACE;

//-------------------------------------

// 4.2.1.4 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), VR_mid1->VR_mid2, V_msDouble=const>");

	V_msDouble.set_value(250);
	VR = 250;

	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);

	VR = 625;

	START_FUNCTION_TRACE("<set_dc(), VR_mid1->VR_mid2, V_msDouble=const>");
	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.1.5 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_msDouble_min->V_msDouble_max, VR=const>");

	V_msDouble.set_value(0);
	VR = 1250;

	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);

	V_msDouble.set_value(1250);

	START_FUNCTION_TRACE("<set_dc(), V_msDouble_min->V_msDouble_max, VR=const>");
	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.1.6 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_msDouble_max->V_msDouble_min, VR=const>");

	V_msDouble.set_value(1250);
	VR = 1250;

	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);

	V_msDouble.set_value(0);

	START_FUNCTION_TRACE("<set_dc(), V_msDouble_max->V_msDouble_min, VR=const>");
	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.1.7 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_msDouble_mid1->V_msDouble_mid2, VR=const>");

	V_msDouble.set_value(250);
	VR = 625;

	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);

	V_msDouble.set_value(625);

	START_FUNCTION_TRACE("<set_dc(), V_msDouble_mid1->V_msDouble_mid2, VR=const>");
	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.1.8 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_msDouble_min->V_msDouble_max and VR_min->VR_max>");

	V_msDouble.set_value(0);
	VR = 0;

	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);

	V_msDouble.set_value(1250);
	VR = 1250;

	START_FUNCTION_TRACE("<set_dc(), V_msDouble_min->V_msDouble_max and VR_min->VR_max>");
	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.1.9 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_msDouble_max->V_msDouble_min and VR_max->VR_min>");

	V_msDouble.set_value(1250);
	VR = 1250;

	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);

	V_msDouble.set_value(0);
	VR = 0;

	START_FUNCTION_TRACE("<set_dc(), V_msDouble_max->V_msDouble_min and VR_max->VR_min>");
	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.1.10 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_msDouble_mid1->V_msDouble_mid2 and VR_mid1->VR_mid2>");

	V_msDouble.set_value(250);
	VR = 250;

	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);

	V_msDouble.set_value(625);
	VR = 625;

	START_FUNCTION_TRACE("<set_dc(), V_msDouble_mid1->V_msDouble_mid2 and VR_mid1->VR_mid2>");
	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.2.1 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), NO V_double NO VR change>");

	V_double = 250;
	VR = 625;
	I_double = 20e-6;
	IR = 200e-6;

	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);

	START_FUNCTION_TRACE("<set_dc(), NO V_double NO VR change>");
	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.2.2 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), VR_min->VR_max, V_double=const>");

	V_double = 0;
	VR = 0;

	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);

	VR = 1250;

	START_FUNCTION_TRACE("<set_dc(), VR_min->VR_max, V_double=const>");
	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.2.3 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), VR_max->VR_min, V_double=const>");

	V_double =0;
	VR = 1250;

	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);

	VR = 0;

	START_FUNCTION_TRACE("<set_dc(), VR_max->VR_min, V_double=const>");
	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.2.4 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), VR_mid1->VR_mid2, V_double=const>");

	V_double = 250;
	VR = 250;

	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);

	VR = 625;

	START_FUNCTION_TRACE("<set_dc(), VR_mid1->VR_mid2, V_double=const>");
	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.2.5 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_double_min->V_double_max, VR=const>");

	V_double = 0;
	VR = 1250;

	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);

	V_double =1250;

	START_FUNCTION_TRACE("<set_dc(), V_double_min->V_double_max, VR=const>");
	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.2.6 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_double_max->V_double_min, VR=const>");

	V_double =1250;
	VR = 1250;

	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);

	V_double = 0;

	START_FUNCTION_TRACE("<set_dc(), V_double_max->V_double_min, VR=const>");
	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.2.7 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_double_mid1->V_double_mid2, VR=const>");

	V_double =250;
	VR = 625;

	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);

	V_double = 625;

	START_FUNCTION_TRACE("<set_dc(), V_double_mid1->V_double_mid2, VR=const>");
	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.2.8 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_double_min->V_double_max and VR_min->VR_max>");

	V_double =0;
	VR = 0;

	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);

	V_double = 1250;
	VR = 1250;

	START_FUNCTION_TRACE("<set_dc(), V_double_min->V_double_max and VR_min->VR_max>");
	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.2.9 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_double_max->V_double_min and VR_max->VR_min>");

	V_double = 1250;
	VR = 1250;

	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);

	V_double = 0;
	VR = 0;

	START_FUNCTION_TRACE("<set_dc(), V_double_max->V_double_min and VR_max->VR_min>");
	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.2.10 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_double_mid1->V_double_mid2 and VR_mid1->VR_mid2>");

	V_double = 250;
	VR = 250;

	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);

	V_double = 625;
	VR = 625;

	START_FUNCTION_TRACE("<set_dc(), V_double_mid1->V_double_mid2 and VR_mid1->VR_mid2>");
	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.3.1 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_msDouble_min->V_msDouble_max, VR=250>");

	V_msDouble.set_value(0);
	VR = 250;

	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);

	V_msDouble.set_value(1250);

	START_FUNCTION_TRACE("<set_dc(), V_msDouble_min->V_msDouble_max, VR=250>");
	hw.vi->set_dc(pin_ID, V_msDouble, I_msDouble);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.3.2 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_msDouble_max->V_msDouble_min, VR=1250>");

	V_msDouble.set_value(1250);
	VR = 1250;

	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);

	V_msDouble.set_value(0);

	START_FUNCTION_TRACE("<set_dc(), V_msDouble_max->V_msDouble_min, VR=1250>");
	hw.vi->set_dc(pin_ID, V_msDouble, I_msDouble); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.3.3 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_msDouble_mid1->V_msDouble_mid2, VR=250>");

	V_msDouble.set_value(250);
	VR = 250;

	hw.vi->set_dc(pin_ID, V_msDouble, VR, I_msDouble, IR);

	V_msDouble.set_value(625);

	START_FUNCTION_TRACE("<set_dc(), V_msDouble_mid1->V_msDouble_mid2, VR=250>");
	hw.vi->set_dc(pin_ID, V_msDouble, I_msDouble);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.4.1 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_double_min->V_double_max, VR=250>");

	V_double = 0;
	VR = 250;

	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);

	V_double = 1250;

	START_FUNCTION_TRACE("<set_dc(), V_double_min->V_double_max, VR=250>");
	hw.vi->set_dc(pin_ID, V_double, I_double); 
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.4.2 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_double_max->V_double_min, VR=1250>");

	V_double =1250;
	VR = 1250;

	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);

	V_double =0;

	START_FUNCTION_TRACE("<set_dc(), V_double_max->V_double_min, VR=1250>");
	hw.vi->set_dc(pin_ID, V_double, I_double);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.2.4.3 set_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), V_double_mid1->V_double_mid2, VR=250>");

	V_double = 250;
	VR = 250;

	hw.vi->set_dc(pin_ID, V_double, VR, I_double, IR);

	V_double = 625;

	START_FUNCTION_TRACE("<set_dc(), V_double_mid1->V_double_mid2, VR=250>");
	hw.vi->set_dc(pin_ID, V_double, I_double); 
	END_FUNCTION_TRACE;
//-------------------------------------

//// set_dc()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), validate I value from multisite vars>");
//
//	V_msDouble.set_value(250);
//	VR = 625;
//	I_msDouble.set_value(20e-6);
//	IR = 200e-6;
//
//	tm = UF.Timer.GetTimeMarker(0.0);
//	hw.vi->force_v(pin_ID, V_msDouble, VR, I_msDouble, IR);	// 
//	time_vsx[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000 - factor_out;
////-------------------------------------
//
//// set_dc()-------------------------------------
//	sprintf(func_name, "%s%s\t", func_name, "<set_dc(), validate I value from non-multisite vars>");
//
//	V_double = 250;
//	VR = 625;
//	I_double = 20e-6;
//	IR = 200e-6;
//
//	tm = UF.Timer.GetTimeMarker(0.0);
//	hw.vi->force_v(pin_ID, V_double, VR, I_double, IR);	// 
//	time_vsx[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000 - factor_out;
////-------------------------------------

	hw.VSX->set_sample_period(alias.VSX_17, 0xf, 49.98e-6);
	hw.VSX->set_sample_period(alias.VSX_4, 0xf, 49.98e-6);
	hw.vi->set_dc(pin_ID, 0,125.0, 0, 10e-3);//PY

	UF.Timer.Delay(200.0e-6);
// 4.3.1.1 measure_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_dc(), VR_IR no change 1samp>");
	double holdoff = 3.0e-3;
	v_meas_range = 125;
	i_meas_range = 200e-6;
	//hw.vi->clear_alarm_status();
	//hw.vi->disable_alarm_checking();
	//hw.vi->clear_alarm_status();
	//hw.vi->is_instrument_ready(pin_ID, 5, instr_status);
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);//500e-6

	holdoff = 0;			//1500e-6;
	hw.vi->clear_alarm_status();
	hw.vi->is_instrument_ready(pin_ID, 5, instr_status);

	START_FUNCTION_TRACE("<measure_dc(), VR_IR no change 1samp>");
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.3.1.2 measure_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_dc(), VR_IR no change 1024samps>");

	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1024smp, msDouble_ires_1024smp);

	START_FUNCTION_TRACE("<measure_dc(), VR_IR no change 1024samps>");;
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1024smp, msDouble_ires_1024smp);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.3.1.3 measure_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_dc(), VRmin->VRmax IR=const 1samp>");

	v_meas_range = 125;
	i_meas_range = 200e-6;
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);

	v_meas_range = 1250;
	i_meas_range = 200e-6;

	START_FUNCTION_TRACE("<measure_dc(), VRmin->VRmax IR=const 1samp>");
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.3.1.4 measure_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_dc(), VRmax->VRmin IR=const 1samp>");

	v_meas_range = 1250;
	i_meas_range = 200e-6;
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);
	v_meas_range = 125;
	i_meas_range = 200e-6;

	START_FUNCTION_TRACE("<measure_dc(), VRmax->VRmin IR=const 1samp>");
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.3.1.5 measure_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_dc(), VRmid1x->VRmid2 IR=const 1samp>");

	v_meas_range = 250;
	i_meas_range = 200e-6;
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);
	v_meas_range = 625;
	i_meas_range = 200e-6;

	START_FUNCTION_TRACE("<measure_dc(), VRmid1x->VRmid2 IR=const 1samp>");
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.3.1.6 measure_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_dc(), IRmin->IRmax VR=const 1samp>");  // GMS

	v_meas_range = 125;
	i_meas_range = 20e-6;
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);
	v_meas_range = 125;
	i_meas_range = 10e-3;

	START_FUNCTION_TRACE("<measure_dc(), IRmin->IRmax VR=const 1samp>");  // GMS
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.3.1.7 measure_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_dc(), IRmax->IRmin VR=const 1samp>");  // GMS

	v_meas_range = 125;
	i_meas_range = 10e-3;
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);
	v_meas_range = 125;
	i_meas_range = 20e-6;

	START_FUNCTION_TRACE("<measure_dc(), IRmax->IRmin VR=const 1samp>");  // GMS
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.3.1.8 measure_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_dc(), IRmid1->IRmid2 VR=const 1samp>");  // GMS

	v_meas_range = 125;
	i_meas_range = 200e-6;
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);
	v_meas_range = 125;
	i_meas_range = 2e-3;

	START_FUNCTION_TRACE("<measure_dc(), IRmid1->IRmid2 VR=const 1samp>");  // GMS
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.3.2.1 measure_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_dc(), AutoRange 1samp>");

	v_meas_range = 125;
	i_meas_range = 200e-6;
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);

	START_FUNCTION_TRACE("<measure_dc(), AutoRange 1samp>");
	hw.vi->measure_dc(pin_ID, holdoff, msDouble_vres_1smp, msDouble_ires_1smp);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.3.2.2 measure_dc()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_dc(), AutoRange 1024samp>");

	v_meas_range = 125;
	i_meas_range = 200e-6;
	hw.vi->measure_dc(pin_ID, v_meas_range, i_meas_range, holdoff, msDouble_vres_1024smp, msDouble_ires_1024smp);

	START_FUNCTION_TRACE("<measure_dc(), AutoRange 1024samp>");
	hw.vi->measure_dc(pin_ID, holdoff, msDouble_vres_1024smp, msDouble_ires_1024smp);
	END_FUNCTION_TRACE;
//-------------------------------------


	hw.VSX->set_sample_period(alias.VSX_17, 0xf, 4.98e-6, VSX_MEASURE_V);
	hw.VSX->set_sample_period(alias.VSX_4, 0xf, 4.98e-6, VSX_MEASURE_V);
// 4.4.1.1 measure_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), VR no change 1smp>");

	v_meas_range = 625;
	hw.vi->measure_voltage(pin_ID, msDouble_vres_1smp, holdoff, v_meas_range);

	START_FUNCTION_TRACE("<measure_voltage(), VR no change 1smp>");
	hw.vi->measure_voltage(pin_ID, msDouble_vres_1smp, holdoff, v_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.4.1.2 measure_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), VR no change 1024 smps>");


	START_FUNCTION_TRACE("<measure_voltage(), VR no change 1024 smps>");
	hw.vi->measure_voltage(pin_ID, msDouble_vres_1024smp, holdoff, v_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.4.1.3 measure_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), VRmin->VRmax 1smp>");

	v_meas_range = 125;
	hw.vi->measure_voltage(pin_ID, msDouble_vres_1smp, holdoff, v_meas_range);

	v_meas_range = 1250;

	START_FUNCTION_TRACE("<measure_voltage(), VRmin->VRmax 1smp>");
	hw.vi->measure_voltage(pin_ID, msDouble_vres_1smp, holdoff, v_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.4.1.4 measure_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), VRmax->VRmin 1smp>");

	v_meas_range = 1250;
	hw.vi->measure_voltage(pin_ID, msDouble_vres_1smp, holdoff, v_meas_range);

	v_meas_range = 125;

	START_FUNCTION_TRACE("<measure_voltage(), VRmax->VRmin 1smp>");
	hw.vi->measure_voltage(pin_ID, msDouble_vres_1smp, holdoff, v_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.4.1.5 measure_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), VRmid1->VRmid2 1smp>");

	v_meas_range = 250;
	hw.vi->measure_voltage(pin_ID, msDouble_vres_1smp, holdoff, v_meas_range);

	v_meas_range = 625;

	START_FUNCTION_TRACE("<measure_voltage(), VRmid1->VRmid2 1smp>");
	hw.vi->measure_voltage(pin_ID, msDouble_vres_1smp, holdoff, v_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.4.1.6 measure_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), AutoRange 1smp>");

	v_meas_range = 125;
	hw.vi->measure_voltage(pin_ID, msDouble_vres_1smp, holdoff, v_meas_range);

	START_FUNCTION_TRACE("<measure_voltage(), AutoRange 1smp>");
	hw.vi->measure_voltage(pin_ID, msDouble_vres_1smp, holdoff);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.4.2.1 measure_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(), AutoRange 1024smps>");

	v_meas_range = 125;
	hw.vi->measure_voltage(pin_ID, msDouble_vres_1024smp, holdoff, v_meas_range);

	START_FUNCTION_TRACE("<measure_voltage(), AutoRange 1024smps>");
	hw.vi->measure_voltage(pin_ID, msDouble_vres_1024smp, holdoff);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.4.2.2 measure_voltage()----------------------- with measure mode change
	sprintf(func_name, "%s%s\t", func_name, "<measure_current()->measure_voltage>");

	hw.vi->measure_current(pin_ID, msDouble_ires_1smp, holdoff, i_meas_range);

	START_FUNCTION_TRACE("<measure_current()->measure_voltage>");
	hw.vi->measure_voltage(pin_ID, msDouble_vres_1smp, holdoff, v_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------



	hw.VSX->set_sample_period(alias.VSX_17, 0xf, 49.98e-6, VSX_MEASURE_I);
	hw.VSX->set_sample_period(alias.VSX_4, 0xf, 49.98e-6, VSX_MEASURE_I);
// 4.5.1.1 measure_current()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), IR no change 1smp>");

	i_meas_range = 200e-6;
	hw.vi->measure_current(pin_ID, msDouble_ires_1smp, holdoff, i_meas_range);

	START_FUNCTION_TRACE("<measure_current(), IR no change 1smp>");
	hw.vi->measure_current(pin_ID, msDouble_ires_1smp, holdoff, i_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.5.1.2 measure_current()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), IR no change 1024smps>");

	START_FUNCTION_TRACE("<measure_current(), IR no change 1024smps>");
	hw.vi->measure_current(pin_ID, msDouble_ires_1024smp, holdoff, i_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.5.1.3 measure_current()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), IRmin->IRmax 1smp>");

	i_meas_range = 20e-6;
	hw.vi->measure_current(pin_ID, msDouble_ires_1smp, holdoff, i_meas_range);

	i_meas_range = 10e-3;

	START_FUNCTION_TRACE("<measure_current(), IRmin->IRmax 1smp>");
	hw.vi->measure_current(pin_ID, msDouble_ires_1smp, holdoff, i_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.5.1.4 measure_current()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), IRmax->IRmin 1smp>");

	i_meas_range = 10e-3;
	hw.vi->measure_current(pin_ID, msDouble_ires_1smp, holdoff, i_meas_range);

	i_meas_range = 20e-6;

	START_FUNCTION_TRACE("<measure_current(), IRmax->IRmin 1smp>");
	hw.vi->measure_current(pin_ID, msDouble_ires_1smp, holdoff, i_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.5.1.5 measure_current()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), IRmid1->IRmid2 1smp>");

	i_meas_range = 200e-6;
	hw.vi->measure_current(pin_ID, msDouble_ires_1smp, holdoff, i_meas_range);

	i_meas_range = 2e-3;

	START_FUNCTION_TRACE("<measure_current(), IRmid1->IRmid2 1smp>");
	hw.vi->measure_current(pin_ID, msDouble_ires_1smp, holdoff, i_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.5.1.6 measure_current()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), AutoRange 1smp>");

	i_meas_range = 200e-6;
	hw.vi->measure_current(pin_ID, msDouble_ires_1smp, holdoff, i_meas_range);

	START_FUNCTION_TRACE("<measure_current(), AutoRange 1smp>");
	hw.vi->measure_current(pin_ID, msDouble_ires_1smp, holdoff);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.5.2.1 measure_current()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_current(), AutoRange 1024smps>");

	i_meas_range = 200e-6;
	hw.vi->measure_current(pin_ID, msDouble_ires_1024smp, holdoff, i_meas_range);

	START_FUNCTION_TRACE("<measure_current(), AutoRange 1024smps>");
	hw.vi->measure_current(pin_ID, msDouble_ires_1024smp, holdoff);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.5.2.2 measure_current()--------------------------with measure mode change
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage()->measure_current()>");

	hw.vi->measure_voltage(pin_ID, msDouble_vres_1smp, holdoff, v_meas_range);

	START_FUNCTION_TRACE("<measure_voltage()->measure_current()>");
	hw.vi->measure_current(pin_ID, msDouble_ires_1smp, holdoff, i_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------


	hw.VSX->set_sample_period(alias.VSX_17, 0xf, 4.98e-6, VSX_MEASURE_V_DIFFERENTIAL);
	hw.VSX->set_sample_period(alias.VSX_4, 0xf, 4.98e-6, VSX_MEASURE_V_DIFFERENTIAL);
// 4.6.1.1 measure_diff_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_diff_voltage(), VR no change 1smp>");

	v_meas_range = 125;
	hw.vi->measure_diff_voltage(pin_ID_meas_high, pin_ID_meas_low, msDouble_vres_diff_1smp, v_meas_range, holdoff);

	START_FUNCTION_TRACE("<measure_diff_voltage(), VR no change 1smp>");
	hw.vi->measure_diff_voltage(pin_ID_meas_high, pin_ID_meas_low, msDouble_vres_diff_1smp, v_meas_range, holdoff);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.6.1.2 measure_diff_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_diff_voltage(), VR no change 1024smps>");

	v_meas_range = 125;
	hw.vi->measure_diff_voltage(pin_ID_meas_high, pin_ID_meas_low, msDouble_vres_diff_1024smp, v_meas_range, holdoff);

	START_FUNCTION_TRACE("<measure_diff_voltage(), VR no change 1024smps>");
	hw.vi->measure_diff_voltage(pin_ID_meas_high, pin_ID_meas_low, msDouble_vres_diff_1024smp, v_meas_range, holdoff);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.6.1.3 measure_diff_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_diff_voltage(), VRmax->VRmin 1smp>");

	v_meas_range = 1250;
	hw.vi->measure_diff_voltage(pin_ID_meas_high, pin_ID_meas_low, msDouble_vres_diff_1smp, v_meas_range, holdoff);

	v_meas_range = 125;

	START_FUNCTION_TRACE("<measure_diff_voltage(), VRmax->VRmin 1smp>");
	hw.vi->measure_diff_voltage(pin_ID_meas_high, pin_ID_meas_low, msDouble_vres_diff_1smp, v_meas_range, holdoff);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.6.1.4 measure_diff_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_diff_voltage(), VRmin->VRmax 1smp>");

	v_meas_range = 125;
	hw.vi->measure_diff_voltage(pin_ID_meas_high, pin_ID_meas_low, msDouble_vres_diff_1smp, v_meas_range, holdoff);

	v_meas_range = 1250;

	START_FUNCTION_TRACE("<measure_diff_voltage(), VRmin->VRmax 1smp>");
	hw.vi->measure_diff_voltage(pin_ID_meas_high, pin_ID_meas_low, msDouble_vres_diff_1smp, v_meas_range, holdoff);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.6.1.5 measure_diff_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_diff_voltage(), VRmd1->VRmid2 1smp>");

	v_meas_range = 250;
	hw.vi->measure_diff_voltage(pin_ID_meas_high, pin_ID_meas_low, msDouble_vres_diff_1smp, v_meas_range, holdoff);

	v_meas_range = 625;

	START_FUNCTION_TRACE("<measure_diff_voltage(), VRmd1->VRmid2 1smp>");
	hw.vi->measure_diff_voltage(pin_ID_meas_high, pin_ID_meas_low, msDouble_vres_diff_1smp, v_meas_range, holdoff);
	END_FUNCTION_TRACE;
//-------------------------------------


// 4.7.1.1 is_instrument_ready()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<is_instrument_ready(), NO FAULT and Pulse mode>");

	V_double = 120;
	VR = 125.0;
	I_double = 2.0e-3;
	IR = 10e-3;
	pulse_w = 100e-6;
	timeout = 5;
	hw.vi->setup_gate(pin_ID, V_double, VR, I_double, IR, pulse_w);
	UF.Timer.Delay(5e-3);

	START_FUNCTION_TRACE("<is_instrument_ready(), NO FAULT and Pulse mode>");
	hw.vi->is_instrument_ready(pin_ID, timeout, instr_status);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.7.1.2 is_instrument_ready()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<is_instrument_ready(), NO FAULT and Gate Off>");

	hw.vi->gate_on(pin_ID);
	hw.vi->gate_off(pin_ID);

	START_FUNCTION_TRACE("<is_instrument_ready(), NO FAULT and Gate Off>");
	hw.vi->is_instrument_ready(pin_ID, timeout, instr_status);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.7.1.3 is_instrument_ready()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<is_instrument_ready(), NO FAULT and Cont mode>");

	hw.vi->force_v(pin_ID, 120);

	START_FUNCTION_TRACE("<is_instrument_ready(), NO FAULT and Cont mode>");
	hw.vi->is_instrument_ready(pin_ID, timeout, instr_status);
	END_FUNCTION_TRACE;
//-------------------------------------


// 4.7.1.4 is_instrument_ready()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<is_instrument_ready(), INTERLOCK condition>");

//	 INTERLOCK condition should be provided
//	 open interlock relays on the LB
	//if(pEnable_Disable_HV_Cable_Relay)
	//{
	//	pEnable_Disable_HV_Cable_Relay(4, BOARD_CONNECTOR_B, false);
	//	pEnable_Disable_HV_Cable_Relay(4, BOARD_CONNECTOR_A, false);
	//	pEnable_Disable_HV_Cable_Relay(1, BOARD_CONNECTOR_A, false);
	//	pEnable_Disable_HV_Cable_Relay(1, BOARD_CONNECTOR_B, false);
	//	pEnable_Disable_HV_Cable_Relay(10, BOARD_CONNECTOR_A, false);
	//	pEnable_Disable_HV_Cable_Relay(10, BOARD_CONNECTOR_B, false);
	//}
	//UF.Timer.Delay(3);

	//hw.vi->clear_alarm_status(pin_ID);
	//UF.Timer.Delay(3);


	//START_FUNCTION_TRACE("<is_instrument_ready(), INTERLOCK condition>");
	//hw.vi->is_instrument_ready(pin_ID, timeout, instr_status);
	//END_FUNCTION_TRACE;


	//// restore interlocks
	//if(pEnable_Disable_HV_Cable_Relay)
	//{
	//	pEnable_Disable_HV_Cable_Relay(4, BOARD_CONNECTOR_A, true);
	//	pEnable_Disable_HV_Cable_Relay(4, BOARD_CONNECTOR_B, true);
	//	pEnable_Disable_HV_Cable_Relay(1, BOARD_CONNECTOR_A, true);
	//	pEnable_Disable_HV_Cable_Relay(1, BOARD_CONNECTOR_B, true);
	//	pEnable_Disable_HV_Cable_Relay(10, BOARD_CONNECTOR_A, true);
	//	pEnable_Disable_HV_Cable_Relay(10, BOARD_CONNECTOR_B, true);
	//}
	//UF.Timer.Delay(3);
	TestNum++;	
//-------------------------------------

// 4.7.1.5 is_instrument_ready()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<is_instrument_ready(), NO FAULT and POWER_OFF>");

	// POWER_OFF condition should be provided
	//hw.VSX->initialize(alias.VSX_1);
	hw.VSX->initialize(alias.VSX_4);

	hw.vi->clear_alarm_status();

	START_FUNCTION_TRACE("<is_instrument_ready(), NO FAULT and POWER_OFF>");
	hw.vi->is_instrument_ready(pin_ID, timeout, instr_status);
	END_FUNCTION_TRACE;

	hw.vi->clear_alarm_status();
//-------------------------------------


// 4.8.1.1 setup_gate()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<setup_gate()>");

	V_double = 0;
	VR = 125.0;
	I_double = 0;
	IR = 10e-3;
	pulse_w = 10e-6;

	hw.vi->clear_alarm_status();
	hw.vi->is_instrument_ready(pin_ID, 3, instr_status);

	START_FUNCTION_TRACE("<setup_gate()>");
	hw.vi->setup_gate(pin_ID, V_double, VR, I_double, IR, pulse_w);
	END_FUNCTION_TRACE;
//-------------------------------------


// 4.9.1.1 gate_on()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<gate_on(), VR change in setup_gate()>");


	VR = 1250.0;
	hw.vi->setup_gate(pin_ID, V_double, VR, I_double, IR, pulse_w);

	START_FUNCTION_TRACE("<gate_on(), VR change in setup_gate()>");
	hw.vi->gate_on(pin_ID);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.9.1.2 gate_on()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<gate_on(), NO VR change in setup_gate()>");

	hw.vi->gate_off(pin_ID);
	hw.vi->is_instrument_ready(pin_ID, 3, instr_status);

	START_FUNCTION_TRACE("<gate_on(), NO VR change in setup_gate()>");
	hw.vi->gate_on(pin_ID);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.10.1.1 gate_off()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<gate_off(), was in gate on>");

	UF.Timer.Delay(pulse_w);

	START_FUNCTION_TRACE("<gate_off(), was in gate on>");
	hw.vi->gate_off(pin_ID);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.10.1.2 gate_off()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<gate_off(), was in gate off>");

	START_FUNCTION_TRACE("<gate_off(), was in gate off>");
	//hw.vi->gate_off(pin_ID);		// It will be uncommented once spr147539 is fixed.
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.13.1.1 enable_alarm_checking()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<enable_alarm_checking()>");

	hw.vi->disable_alarm_checking();

	START_FUNCTION_TRACE("<enable_alarm_checking()>");
	hw.vi->enable_alarm_checking();
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.14.1.1 disable_alarm_checking()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<disable_alarm_checking()>");

	START_FUNCTION_TRACE("<disable_alarm_checking()>");
	hw.vi->disable_alarm_checking();
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.15.1.1 did_alarm_occur()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<did_alarm_occur()>");

	START_FUNCTION_TRACE("<did_alarm_occur()>");
	hw.vi->did_alarm_occur(pin_ID, alarm_fault_status);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.16.1.1 did_fault_occur()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<did_fault_occur()>");

	START_FUNCTION_TRACE("<did_fault_occur()>");
	hw.vi->did_fault_occur(pin_ID, alarm_fault_status);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.17.1.1 clear_alarm_status()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<clear_alarm_status() with parameter>");

	START_FUNCTION_TRACE("<clear_alarm_status() with parameter>");
	hw.vi->clear_alarm_status(pin_ID);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.17.1.2 clear_alarm_status()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<clear_alarm_status() without parameter>");

	START_FUNCTION_TRACE("<clear_alarm_status() without parameter>");
	hw.vi->clear_alarm_status();
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.18.1.1 configure()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<configure(), with parameter change>");

	V_double = 125;
	I_double = 20e-6;
	hw.vi->configure(pin_ID, V_double, I_double);

	V_double = 625;
	I_double = 2e-3;

	START_FUNCTION_TRACE("<configure(), with parameter change>");
	hw.vi->configure(pin_ID, V_double, I_double);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.18.1.2 configure()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<configure(), with NO parameter change>");

	START_FUNCTION_TRACE("<configure(), with NO parameter change>");
	hw.vi->configure(pin_ID, V_double, I_double);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.19.1.1 set_bandwidth()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_bandwidth() with parameter change>");

	hw.vi->set_bandwidth(pin_ID, 200);

	START_FUNCTION_TRACE("<set_bandwidth() with parameter change>");
	hw.vi->set_bandwidth(pin_ID, 800);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.19.1.2 set_bandwidth()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_bandwidth() with parameter no change>");

	START_FUNCTION_TRACE("<set_bandwidth() with parameter no change>");
	hw.vi->set_bandwidth(pin_ID, 800);
	END_FUNCTION_TRACE;
//-------------------------------------


//////////////////// added cases when all pins of the channel, force, measure_hi, measure_hi are groupped
hw.vi->set_dc(pin_group.group_force_mhi_mlo, 0, 125.0, 0, 10e-3);

	hw.VSX->set_sample_period(alias.VSX_17, 0xf, 4.98e-6, VSX_MEASURE_V);
	hw.VSX->set_sample_period(alias.VSX_4, 0xf, 4.98e-6, VSX_MEASURE_V);
	holdoff = 0;
// 4.21.1.1 measure_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(gr_ch), VR nochange 1smp>");

	v_meas_range = 625;
	hw.vi->measure_voltage(pin_group.group_force_mhi_mlo, msDouble_vres_1smp_grouped_ch, holdoff, v_meas_range);

	START_FUNCTION_TRACE("<measure_voltage(gr_ch), VR no change 1smp>");
	hw.vi->measure_voltage(pin_group.group_force_mhi_mlo, msDouble_vres_1smp_grouped_ch, holdoff, v_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.21.1.2 measure_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(gr_ch), VR nochange 1024 smps>");

	START_FUNCTION_TRACE("<measure_voltage(gr_ch), VR no change 1024 smps>");
	hw.vi->measure_voltage(pin_group.group_force_mhi_mlo, msDouble_vres_1024smp_grouped_ch, holdoff, v_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.21.1.3 measure_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(gr_ch), VRmin->VRmax 1smp>");

	v_meas_range = 125;
	hw.vi->measure_voltage(pin_group.group_force_mhi_mlo, msDouble_vres_1smp_grouped_ch, holdoff, v_meas_range);

	v_meas_range = 1250;

	START_FUNCTION_TRACE("<measure_voltage(gr_ch), VRmin->VRmax 1smp>");
	hw.vi->measure_voltage(pin_group.group_force_mhi_mlo, msDouble_vres_1smp_grouped_ch, holdoff, v_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.21.1.4 measure_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(gr_ch), VRmax->VRmin 1smp>");

	v_meas_range = 1250;
	hw.vi->measure_voltage(pin_group.group_force_mhi_mlo, msDouble_vres_1smp_grouped_ch, holdoff, v_meas_range);

	v_meas_range = 125;

	START_FUNCTION_TRACE("<measure_voltage(gr_ch), VRmax->VRmin 1smp>");
	hw.vi->measure_voltage(pin_group.group_force_mhi_mlo, msDouble_vres_1smp_grouped_ch, holdoff, v_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.21.1.5 measure_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(gr_ch), VRmid1->VRmid2 1smp>");

	v_meas_range = 250;
	hw.vi->measure_voltage(pin_group.group_force_mhi_mlo, msDouble_vres_1smp_grouped_ch, holdoff, v_meas_range);

	v_meas_range = 625;

	START_FUNCTION_TRACE("<measure_voltage(gr_ch), VRmid1->VRmid2 1smp>");
	hw.vi->measure_voltage(pin_group.group_force_mhi_mlo, msDouble_vres_1smp_grouped_ch, holdoff, v_meas_range);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.21.1.6 measure_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(gr_ch), AutoRange 1smp>");

	v_meas_range = 125;
	hw.vi->measure_voltage(pin_group.group_force_mhi_mlo, msDouble_vres_1smp_grouped_ch, holdoff, v_meas_range);

	START_FUNCTION_TRACE("<measure_voltage(gr_ch), AutoRange 1smp>");
	hw.vi->measure_voltage(pin_group.group_force_mhi_mlo, msDouble_vres_1smp_grouped_ch, holdoff);
	END_FUNCTION_TRACE;
//-------------------------------------

// 4.21.1.7 measure_voltage()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_voltage(gr_ch), AutoRange 1024smps>");

	v_meas_range = 125;
	hw.vi->measure_voltage(pin_group.group_force_mhi_mlo, msDouble_vres_1024smp_grouped_ch, holdoff, v_meas_range);

	START_FUNCTION_TRACE("<measure_voltage(gr_ch), AutoRange 1024smps>");
	hw.vi->measure_voltage(pin_group.group_force_mhi_mlo, msDouble_vres_1024smp_grouped_ch, holdoff);
	END_FUNCTION_TRACE;
//-------------------------------------
//////////////////// added cases when all pins of the channel, force, measure_hi, measure_hi are groupped



/////////////////////////////////////////////////////////////////////////////

	memset(s, 0, sizeof(s));
	char pin_or_pin_group[16] = {0};
	sprintf(s, "VSX_%dsite_case", active_sites_count);

	dump_data_to_file(s, func_name, time_vsx, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
	{
		simpleDatalog(time_vsx[api_count], POWER_UNIT, api_count + 1, first_active_site);
	}

#ifndef BENCHMARK_ONLY
	dump_data_to_file_ex(s, func_name, exec_time_result, TestNum);
#endif

}
}
