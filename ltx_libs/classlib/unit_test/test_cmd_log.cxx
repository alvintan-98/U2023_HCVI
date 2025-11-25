#include <util/ltx_trans_path.h>
#include <stdlib.h>

#include "include/ltx_std.hxx"
#include "include/cmd_log.hxx"

TEXT *szAppName = "Test";
TEXT *szTestLog [] = { "line 1", "line 2", "line 3", NULL };
TEXT *szTestString = "Now is the time for all good men... %i %i";
	
int main ()
{
	CommandLog	*cl;
	//TEXT	   **szLog;
	TEXT		 szLogLine [1024];
	//INT			 nA = 5, nB = 10;
	//INT			 nInA, nInB;
	
	// Test 1
	printf ("Test 1: Open a log\n");
	cl = new CommandLog ("Test", YES);
	if (!cl->getFileLog())
		{
			printf ("Test 1 Failed\n");
			exit (1);
		}
	printf ("Test 1: OK\n");
	
	
	// Test 2
	printf ("Test 2: close the log\n");
	delete cl;
	printf ("Test 2: OK\n");
	
	// Test 3
	printf ("Test 3: Open log for reading\n");
	cl = new CommandLog ("Test", NO);
	if (!cl->getFileLog())
		{
			printf ("Test 3 Failed: %s\n");
			exit (1);
		}
	printf ("Test 3: OK\n");
	
	// Test 4
	printf ("Test 4: end of log?\n");
	cl->getLine (szLogLine, sizeof (szLogLine));
	if (!cl->eof ())
		{
			printf ("Test 4 Failed: didn't detect eof()\n");
			exit (1);
		}
	printf ("Test 4: OK\n");
	
	// Test 5
	printf ("Test 5: close the log\n");
	delete cl;
	printf ("Test 5: OK\n");
	
	printf ("\n\n+++++ ALL TESTS PASS +++++\n\n");
}
