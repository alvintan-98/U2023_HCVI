//*******************
//
// main
// used for win 32 compiling and stub running only
//
//******************************
#include <iostream>
#include <fstream>
#include <sstream>
#include <string.h>
#include <time.h>

#include "csc_stubs.h"

using namespace std;

extern int user_main();

class fakeTester *cscTester;

int
main( int argc, char*argv[])
{
	int 	status	= 0;
	cscTester = new( fakeTester );

	status = user_main();

	delete( cscTester );
	return( status );
}

