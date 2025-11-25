

HUT
-----
1. TestOviCbitHUT.ut

   Purpose	:	Test CBIT APIs for OVI
   Owner	:	Andy Day
   Created	:	06/02/2010

   History:
   Date         Name    Description of change
   ================================================
   06/02/2010   klevis  updated VI calls to use measure syntax
   06/02/2010   aday    Created
   02/28/2011   aday    Updated Load Board
   03/03/2011   aday    Restore naming conventions
   08/17/2016   tlamson Updated .una file to use Standard cal

	Supported Tester Models		: Any X series with OVI pins
	Required HW					: OVI[ 1..8 ]
    Required Load Board			: UILB (974-0296) or UILB2 (974-1164)
	Associated Adapter Board(s)	: defined in TestOviCbitHUT.una
	Simulation Supported		: Yes

   API's Tested:

		CBIT.Open
		CBIT.Close
		CBIT.Set
		CBIT.GetUnsignedStatus
		CBIT.GetBooleanStatus


   Instructions: 
   		
   		Run TestOviCbitHUT.ut on tester or simulator

			*	syntax check done for both tester and simulator
			*	live measurements made and checked on tester only
			*	simulated measurements made and checked on simulator only

     There should be no error messages in Dataviewer. All tests must pass.
	 Errors are to be expected in ErrorTool.


AUT's
-----
None

