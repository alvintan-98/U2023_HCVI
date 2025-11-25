//==============================================================================
// lzb_LL.cpp (User function)
//
//	void lzb_LL_user_init(test_function& func)
//	void lzb_LL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "lzb_LL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void lzb_LL_user_init(test_function& func)
{
	lzb_LL_params *ours;
	ours = (lzb_LL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************


#define NUMBER_OF_TESTS 100

void lzb_LL(test_function& func)
{
	// The two lines below must be the first two in the function.
	lzb_LL_params *ours;
	ours = (lzb_LL_params *)func.params;

	TimeMarker_t tm;

	char s[1024];
	int num_of_runs = ours->num_of_runs;
	char func_name[4096];
	double time_trim[NUMBER_OF_TESTS];								// performance time of the function


for(int i = 0; i < num_of_runs; i++)
{
	int TestNum = 0;
	memset(time_trim, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);

// initialize()-------------------------------------

	sprintf(func_name, "%s\t", "<initialize()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.LZB->initialize(alias.LZB_12);
	time_trim[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// connect_to_gnd()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<connect_to_gnd()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.LZB->connect_to_gnd(alias.LZB_12);
	time_trim[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// disconnect_from_gnd()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<disconnect_from_gnd()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.LZB->disconnect_from_gnd(alias.LZB_12);
	time_trim[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


	memset(s, 0, sizeof(s));

	sprintf(s, "trim_LL");

	dump_data_to_file(s, func_name, time_trim, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
		simpleDatalog(time_trim[api_count], POWER_UNIT, api_count + 1, 1);
}

}
