//==============================================================================
// qfvi_LL.cpp (User function)
//
//	void qfvi_LL_user_init(test_function& func)
//	void qfvi_LL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "qfvi_LL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

#define NUMBER_OF_TESTS 100

// *************************************************************************

void qfvi_LL_user_init(test_function& func)
{
	qfvi_LL_params *ours;
	ours = (qfvi_LL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void qfvi_LL(test_function& func)
{
	// The two lines below must be the first two in the function.
	qfvi_LL_params *ours;
	ours = (qfvi_LL_params *)func.params;



	TimeMarker_t tm;
	int sites_count = 0;											// number of sites

	char s[1024];
	int num_of_runs = ours->num_of_runs;
	char func_name[4096];
	double time_qfvi[NUMBER_OF_TESTS];								// performance time of function

	UF.Site.GetSiteCount(sites_count);


for(int i = 0; i < num_of_runs; i++)
{
	int TestNum = 0;
	memset(time_qfvi, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);



// initialize()-------------------------------------
	sprintf(func_name, "%s\t", "<(initialize)>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.QFVI->initialize(alias.QFVI_13); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// enable_measure_filter()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<enable_measure_filter()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.QFVI->enable_measure_filter(alias.QFVI_13, 0x0F); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// disable_measure_filter()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<disable_measure_filter()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.QFVI->disable_measure_filter(alias.QFVI_13, 0x0F);  
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// measure_temperature()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_temperature()>");

	double res_t;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.QFVI->measure_temperature(alias.QFVI_13, res_t); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// set_sample_period()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_sample_period()>");

	double period = 50e-6;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.QFVI->set_sample_period(alias.QFVI_13, 0x0F, period); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// set_sample_frequency()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_sample_frequency()>");

	double freq = 20e3;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.QFVI->set_sample_frequency(alias.QFVI_13, 0x0F, freq); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// get_gate_credit()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<get_gate_credit()>");

	double credit;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.QFVI->get_gate_credit(alias.QFVI_13, QFVI_CH_1, credit); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// get_fault_status()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<get_fault_status()>");

	UINT16 fault_status;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.QFVI->get_fault_status(alias.QFVI_13, fault_status); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// enable_ammeter_compensation()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<enable_ammeter_compensation()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.QFVI->enable_ammeter_compensation(alias.QFVI_13, 0x0F); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------

// disable_ammeter_compensation()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<disable_ammeter_compensation()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.QFVI->disable_ammeter_compensation(alias.QFVI_13, 0x0F); 
	time_qfvi[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000;
//-------------------------------------


	hw.QFVI->initialize(alias.QFVI_13);

	memset(s, 0, sizeof(s));
	sprintf(s, "qfvi_LL");	
	dump_data_to_file(s, func_name, time_qfvi, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
			simpleDatalog(time_qfvi[api_count], POWER_MILLI, api_count + 1, 1);

}


}
