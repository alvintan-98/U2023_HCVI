
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. cbitDPS1xHUT.ut

   Purpose: Test DPS1x supported CBIT APIs on Diamondx DPS1x in support of GDT and H/W integration testing
   Owner:   David Lam & Glenn Schuman
   Created: 07/27/2016

   History:
   Date:      Name     Description of change
   ================================================
   07/27/2016 gschuman Created

   Supported Tester: Phoenix
   Required HW: 1 DPS1x on any slot

   Supported Tester Models: DMDx
   Required Load Board: none

   Notes: To optimize the SQA HUT testing time, this HUT is not
     required to be executed by SQA since it does not make any
     actual H/W measurements that would identify a problem.

   API's Tested:
       CBIT.Set
			 CBIT.Open
			 CBIT.Close
       CBIT.GetBooleanStatus
       CBIT.GetUnsignedStatus

   Limitations:
     No round-trip hardware testing.

   Instructions: run cbitDPS1xHUT.ut on tester
     There should be no error messages. All tests must pass.

   Debug support:
   'setenv DPS1_DEBUG' enables output of basic debug messages
   
   Available Breakpoints:
     SetList
     SetRefPins
     SetMask
     Open
     Close

AUT's
-----
None
