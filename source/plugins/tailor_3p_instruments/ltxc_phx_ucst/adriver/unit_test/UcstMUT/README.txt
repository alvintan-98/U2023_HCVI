
List each MUT and AUT in this directory separately in this file:

MUT's
-----
1. UcstMUT.ut

   Purpose: Test all UCST APIs on Diamondx UCST, including defaults
   Owner:   David Lam
   Created: 06/09/2015

   History:
   Date:    Name     Description of change
   ================================================
   06/24/2018 DN     Fix RelayTest, Add MeasureHVTest and FunctionalTest 
   08/17/2017 dlam   Update required HW and list of tests, turn into MUT
   06/09/2015 dlam   Created'
   01/05/2022 jslee  SPR186439  U1909:UcstMUT shows pass no matter whether the site2 is selected or loaded well
                     - Added thrown error if a system doesn't have required HW.

   Supported Tester: Phoenix

   /**********  Important !!! Required HW **************************/
   /*                                                              */
   /* UCST on slot 18,                                             */
   /* 3 GX1 on slot 6, 10 and 34 (for dual testhead trigger test). */
   /*                                                              */
   /****************************************************************/

   Supported Tester Models: DMDx
   Required Load Board: evenodd GX fingercard on slot 6 for proto3 tester
                        SQA_Fixture_5

   Test plan: pdeng.ltx.com/projects/Tailor/Phase_3-Design/SW/Test_Plans/UCST Test Plan.docx

   ==========================================================================================
   Performed Tests:
     Init Test:
       This test will check to make sure that corrected loadboard is installed
     Default Test:
       - Verify that caches and hardware registers are matching with user APIs spec after program load
     PinMapUpdate Test:
       - verify that the path resistance values are as expected
     UCSTPerHeadTriggerSetup Test:
       - Perform trigger connection and disconnection for ucst instrument using different resource per testhead
       - validate the HV states
     UCSTMultipleTriggerSetup Test:
       - perform trigger connection for ucst instrument using same resource for both test head
       - perform trigger connection for ucst instrument using different resources per test head
       - Then verify that the trigger connection and HV states to see if they are performed correctly
     TestHvRelay Test:
       - Testing the control of relays (HV/ST relays) on a single channel or a group of channels
     MeasureHVLevelTest:
       - Perform ForceIMeasureV for evenpins prior and after enable HV level setting
     FunctionalTestHVLevel:
       - Perform the functional test for P001 prior and after enable HV level setting
   ==========================================================================================

   Instructions:
     - Please make sure a system installed Ucst at slot18, GX1 at slot 6/10/34.
       If you don't have instruments required, the program will throw an error.
     - Put SQA_Fixture_5 even/odd loadboard.
     - upc -c UcstMUT.una
     - run UcstMUT.ut on tester
     - There should be no error messages. All tests must pass.

   ==========================================================================================
