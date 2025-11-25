List each HUT and AUT in this directory separately in this file:

HUT's
-----
MPMicroTestHUT.ut

   Purpose: Test various micro instructions supported in the MP1 digital driver

   Owner: all 
   Created: Dec 10, 2013

   History:
   Date:        Name    Description of change                   
   ================================================
   Dec 10, 2013 LRS    Initial release.
   Jun 17, 2014 TDL    Updated APIs Tested, Required HW, Adapter Board, and Instructions.
   Dec  2, 2014 GLT    Updated to add JmpToExternal pattern test.
   Jan 26  2015 GLT    Modified to use UnitTestSetupObjects instead of SetupEntryObjects.
   Feb 23, 2015 TDL    Updated Required Load Board
   Jul 30, 2015 TDL    Removed test for unsupported Jmp External.
   Aug  5, 2015 HFZ    Enhanced the test for the RPT_CPU micro instruction for ERT159065 and ERT159066

   Supported Tester Model: DMDx.
   Required HW: 1 MP1 in any slot.
   Required Load Board Name: Tornado Loopback Adapter.
   Associated Adapter Board: AdapterBoard_MP1_generic
   Simulation Supported: yes.

   APIs Tested:
        DIGITAL.SetTimeout
        DIGITAL.Connect
        DIGITAL.ExecutePattern
        DIGITAL.TestPattern
        DIGITAL.SetFlag
        DIGITAL.ReadFlag
        DIGITAL.StartPattern
        DIGITAL.WaitForFlag
        DIGITAL.WaitForPatternResult
        DIGITAL.SetCompareMode

   Instructions: Execute MPMicroTestHUT.ut from command line and verify no error messages.
