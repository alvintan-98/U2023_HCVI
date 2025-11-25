//==============================================================================
// qtmp_LL.cpp (User function)
//
//	void qtmp_LL_user_init(test_function& func)
//	void qtmp_LL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "qtmp_LL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void qtmp_LL_user_init(test_function& func)
{
	qtmp_LL_params *ours;
	ours = (qtmp_LL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

#define NUMBER_OF_TESTS 100


void qtmp_LL(test_function& func)
{
	// The two lines below must be the first two in the function.
	qtmp_LL_params *ours;
	ours = (qtmp_LL_params *)func.params;



	TimeMarker_t tm;

	char s[1024];
	int num_of_runs = ours->num_of_runs;
	char func_name[4096];
	double time_time[NUMBER_OF_TESTS];								// performance time of function


for(int i = 0; i < num_of_runs; i++)
{
	int TestNum = 0;
	memset(time_time, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);



// initialize()-------------------------------------
	sprintf(func_name, "%s\t", "<initialize()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.QTMP->initialize(alias.QTMP_12);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// measure_temperature()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<measure_temperature()>");

	double res_t;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.QTMP->measure_temperature(alias.QTMP_12, QTMP_BASE_BOARD, res_t);
	time_time[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------



	hw.QTMP->initialize(alias.QTMP_12);


	memset(s, 0, sizeof(s));
	sprintf(s, "qtmp_LL");

	dump_data_to_file(s, func_name, time_time, TestNum);


	for (int api_count = 0; api_count < TestNum; api_count++)
		simpleDatalog(time_time[api_count], POWER_UNIT, api_count + 1, 1);

}

}
