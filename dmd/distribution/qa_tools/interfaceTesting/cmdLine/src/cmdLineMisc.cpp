//************************
//
// cmdLineMisc.cpp
//
// Test Strategy:
// Create a static loop counter
// Count 1 is the run test print one result
// Do a loop 2, print a second result
// For counts above > 3+2 ( the 3 for the previous runs counts, then two 
// more to make sure that we are not doing just one run), print
// a third result
//
//*********************************************
#include "CscDmd.h"

using namespace std;

int
user_main( void )
{
 	static int loop_counter;

 	loop_counter++;
 	if( loop_counter == 1 )
 	{
 		cout << "CMDLINE_ONE_RUN" << endl;
 	}
	else if( loop_counter > 1 && loop_counter < 5 )
	{
		cout << "CMDLINE_LOOP_RUNNING" << endl;
	}
	else if( loop_counter == 5 )
	{
		cout << "CMDLINE_LOOP_DONE" << endl;
	}
	else if( loop_counter > 5 && loop_counter < 10 )
	{
		cout << "CMDLINE_CONTINUES_RUNNING" << endl;
	}
	else if( loop_counter == 10 )
	{
		cout << "CMDLINE_CONTINUES_DONE" << endl;
		cout << "dmd_fake>" << endl;
	}

 	return( 0 );
}
