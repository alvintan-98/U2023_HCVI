//==============================================================================
// cbits_LL.cpp (User function)
//
//	void cbits_LL_user_init(test_function& func)
//	void cbits_LL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "cbits_LL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

#define NUMBER_OF_TESTS 100


void cbits_LL_user_init(test_function& func)
{
	cbits_LL_params *ours;
	ours = (cbits_LL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void cbits_LL(test_function& func)
{
	// The two lines below must be the first two in the function.
	cbits_LL_params *ours;
	ours = (cbits_LL_params *)func.params;



	TimeMarker_t tm;
	char s[1024];

	int num_of_runs = ours->num_of_runs;

	char func_name[4096];

	double time_cbits[NUMBER_OF_TESTS];						// performance time of the function



for(int i = 0; i < num_of_runs; i++)
{
	int TestNum = 0;
	memset(time_cbits, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);


// initialize()-------------------------------------
	sprintf(func_name, "%s\t", "<initialize()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.CBITS->initialize(alias.CBITS_23);
	time_cbits[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// disable_short_circuit_protection()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<disable_short_circuit_protection()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.CBITS->disable_short_circuit_protection(alias.CBITS_23);
	time_cbits[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// disable_short_circuit_protection()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<disable_short_circuit_protection()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.CBITS->disable_short_circuit_protection(alias.CBITS_23);
	time_cbits[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// enable_open_load_detection()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<enable_open_load_detection()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.CBITS->enable_open_load_detection(alias.CBITS_23, CBITS_1);
	time_cbits[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// disable_open_load_detection()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<disable_open_load_detection()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.CBITS->disable_open_load_detection(alias.CBITS_23, CBITS_1);
	time_cbits[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// get_fault_type()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<get_fault_type()>");

	CBits_Fault_ID_e fault_type;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.CBITS->get_fault_type(alias.CBITS_23, CBITS_1, fault_type);
	time_cbits[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

	memset(s, 0, sizeof(s));
	sprintf(s, "cbits_LL");
	dump_data_to_file(s, func_name, time_cbits, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
			simpleDatalog(time_cbits[api_count], POWER_UNIT, api_count + 1, 1);
}

}
