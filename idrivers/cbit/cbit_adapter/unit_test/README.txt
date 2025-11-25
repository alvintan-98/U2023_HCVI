

HUT
-----
1. TestCbitHUT.ut for EX_HF_ADAPTER CBITs

   Purpose	:	Test CBIT APIs
   Owner	:	Andy Day
   Created	:	06/02/2010

   History:
   Date         Name    Description of change
   ================================================
   06/02/2010   aday    Created

	Supported Tester Models		: An EX series with an EX_HF_ADAPTER
	Required HW					: ex_hf_adapter_cbit[ 1..64 ]
	Required Load Board			: None
	Associated Adapter Board(s)	: EX_HF_ADAPTER
	Simulation Supported		: Yes

   API's Tested:

		CBIT.Open
		CBIT.Close
		CBIT.Set
		CBIT.GetUnsignedStatus
		CBIT.GetBooleanStatus


   Instructions: 
   		
   		Run TestCbitHUT.ut on tester or simulator

			*	syntax check done for both tester and simulator
			*	live measurements made and checked on tester only
			*	simulated measurements made and checked on simulator only

     There should be no error messages in Dataviewer. All tests must pass.
	 Errors are to be expected in ErrorTool.


AUT's
-----
None

