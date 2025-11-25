

 HUT
-----

1. TestFX1CbitHUT.ut for FX1

   Purpose	:	Test CBIT APIs
   Owner	:	Andy Day
   Created	:	06/02/2010

   History:
   Date         Name    Description of change
   ================================================
   06/02/2010   aday    Created
   03/09/2011   aday    Made hardware test work with loadboard/

	Supported Tester Models		: Any X series with FX1 pins
	Required HW					: fx1_cbit[ 1..16 ]
	Required Load Board			: Universal interconnect checker loadboard (UILB) - 956-0294, 974-0296
									with chicklet 956-1122-00
	Associated Adapter Board(s)	: defined in TestFX1CbitHUT.una
	Simulation Supported		: Yes

   API's Tested:

		CBIT.Open
		CBIT.Close
		CBIT.Set
		CBIT.GetUnsignedStatus
		CBIT.GetBooleanStatus


   Instructions: 
   		
   		Run TestFX1CbitHUT.ut on tester or simulator

			*	syntax check done for both tester and simulator
			*	live measurements made and checked on tester only
			*	simulated measurements made and checked on simulator only

     There should be no error messages in Dataviewer. All tests must pass.
	 Errors are to be expected in ErrorTool.


AUT's
-----
None

