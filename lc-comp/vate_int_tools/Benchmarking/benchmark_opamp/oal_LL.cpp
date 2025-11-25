//==============================================================================
// oal_LL.cpp (User function)
//
//	void oal_LL_user_init(test_function& func)
//	void oal_LL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "oal_LL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void oal_LL_user_init(test_function& func)
{
	oal_LL_params *ours;
	ours = (oal_LL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

#define NUMBER_OF_TESTS 100


void oal_LL(test_function& func)
{
	// The two lines below must be the first two in the function.
	oal_LL_params *ours;
	ours = (oal_LL_params *)func.params;



	TimeMarker_t tm;
	char s[1024];
	int num_of_iterations = ours->num_of_runs;
	char func_name[4096];
	double time_oal[NUMBER_OF_TESTS];								// performance time of function


for(int i = 0; i < num_of_iterations; i++)
{
	int TestNum = 0;
	memset(time_oal, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);


// initialize()-------------------------------
	sprintf(func_name, "%s\t", "<initialize()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.OAL->initialize(alias.OAL_8);
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// open_mode()-------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<open_mode()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.OAL->open_mode(alias.OAL_8, OAL_SERVO_LOOP);
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// close_mode()-------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<close_mode()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.OAL->close_mode(alias.OAL_8, OAL_SERVO_LOOP);
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// close_relay()-------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<close_relay()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.OAL->close_relay(alias.OAL_8, OAL_LOAD_100K);
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// open_relay()-------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<open_relay()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.OAL->open_relay(alias.OAL_8, OAL_LOAD_100K);
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// close_switch()-------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<close_switch()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.OAL->close_switch(alias.OAL_8, OAL_DAC_OUT);
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

// open_switch()-------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<open_switch()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.OAL->open_switch(alias.OAL_8, OAL_DAC_OUT);
	time_oal[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);

	memset(s, 0, sizeof(s));
	sprintf(s, "oal_LL");

	dump_data_to_file(s, func_name, time_oal, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
		simpleDatalog(time_oal[api_count], POWER_UNIT, api_count + 1, 1);

}

	hw.OAL->initialize(alias.OAL_8);

}
