//==============================================================================
// mux_LL.cpp (User function)
//
//	void mux_LL_user_init(test_function& func)
//	void mux_LL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "mux_LL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

#define NUMBER_OF_TESTS 100


void mux_LL_user_init(test_function& func)
{
	mux_LL_params *ours;
	ours = (mux_LL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void mux_LL(test_function& func)
{
	// The two lines below must be the first two in the function.
	mux_LL_params *ours;
	ours = (mux_LL_params *)func.params;


	TimeMarker_t tm;
	char s[1024];
	int num_of_runs = ours->num_of_runs;
	char func_name[4096];
	double time_mux[NUMBER_OF_TESTS];


for(int i = 0; i < num_of_runs; i++)
{
	int TestNum = 0;
	memset(time_mux, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);


// initialize()-------------------------------------
	sprintf(func_name, "%s\t", "<initialize()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.MUX->initialize(alias.MUX_20);
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// close_relay()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<close_relay()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.MUX->close_relay(alias.MUX_20, MUX_1_BUS9);
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------

// open_relay()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<open_relay()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.MUX->open_relay(alias.MUX_20, MUX_1_BUS9);
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


// set_relay_state()-------------------------------------
	sprintf(func_name, "%s%s\t", func_name, "<set_relay_state()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.MUX->set_relay_state(alias.MUX_20, 0x0000000000004000, 0x0000000000200000);
	time_mux[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------


	memset(s, 0, sizeof(s));
	sprintf(s, "mux_LL");
	dump_data_to_file(s, func_name, time_mux, TestNum);

	for (int api_count = 0; api_count < TestNum; api_count++)
			simpleDatalog(time_mux[api_count], POWER_UNIT, api_count + 1, 1);
}

	hw.MUX->initialize(alias.MUX_20);

}
