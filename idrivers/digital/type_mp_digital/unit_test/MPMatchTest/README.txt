List each HUT and AUT in this directory separately in this file:

HUT's
-----
MPMatchTest.ut

   Purpose: Test various match micro instructions supported in the MP1 digital driver

   Owner: Tom Lamson 
   Created: Dec 10, 2013

   History:
   Date:        Name    Description of change                   
   ================================================
   Dec 12, 2013 LRS    Initial release.
   May 14, 2014 TL     Updated Model, Required HW, Adapter Board and APIs tested.
   Sep 15, 2014 TL     Updated owner.
                       Patterns with "SPMATCH" were changed to "SPMATCH CMP"
   Nov 09, 2014 TL     Replace SetupEntryObject with UnitTestSetupObjects.                       
   Nov 12, 2014 TL     Changed Required Load Board from none to Tornado Loopback Adapter

   Supported Tester Model:  DMDx
   Required Load Board Name: Tornado Loopback Adapter
   Required hardware: One MP1 instrument in any slot.
   Associated Adapter Board: AdapterBoard_MP1_generic
   Simulation Supported: yes.

   APIs Tested:
        DIGITAL.SetTimeout
        DIGITAL.SetCompareMode
        DIGITAL.Connect
        DIGITAL.ExecutePattern
        DIGITAL.TestPattern
        DIGITAL.GetPatternInfo
        DIGITAL.GetPatternPinInfo
