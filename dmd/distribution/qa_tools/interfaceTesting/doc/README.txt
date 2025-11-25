Interface Testing
=================
Revision History:
7/8/03		dh	initial

This subdirectory of qa tools is intended to contain all executables
and scripts required by the unit test framework to run an interface 
test.  In all cases a test program is required and some kind of script
to run the program from the command line. The initial requirement is 
to test the test executive command line interface, the api interface,
and the datalog interface.  In all cases we are interested solely in 
the insertion and retrieval of simple data and in the execution of 
simple commands, NOT in the execution of complicated strings of 
commands, ie test programs, as those will be tested separately.  This
is so that that simple problems of communicating through the 
interface may be separated easily from more difficult problems of 
execution.

The interface suites are designed to be called from the unit test
tool so that it's reporting mechanisms, tester independence, and
configuration file mechanisms may be used.

CmdLine contains the scripts and code for testing the test executive
command line interface.

Api contains the scripts and code for testing the test program api.

Datalog contains the scripts and code for testing the datalog 
formatter.
