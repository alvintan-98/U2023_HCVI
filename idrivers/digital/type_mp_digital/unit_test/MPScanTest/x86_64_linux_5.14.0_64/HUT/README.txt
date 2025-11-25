List each HUT and AUT in this directory separately in this file:

HUT's
-----
MPScanTestHUT.ut

   Purpose: Tests miscellaneous features of digital driver

   Owner: all 
   Created: Sep 22, 2010

   History:
   Date:        Name    Description of change                   
   ================================================
   Feb 05, 2015  TDL   Corrected Supported Tester Model to DMDx.
                       Added Required HW: Two MP1's in any slot
                       Changed Adapter Board to be 2 site.
                       Corrected the APIs Tested list.
   Jan 26, 2015  GLT   Modified to use UnitTestSetupObjects instead of SetupEntryObjects.
   May 23, 2014  GLT   Initial release.

   Supported Tester Model: DMDx.
   Required HW: Two MP1's in any slot
   Required Load Board Name: No loadboard required.
   Associated Adapter Board: AdapterBoard_MP1_slot0_slot1
   Simulation Supported: yes.

   APIs Tested:
        DIGITAL.Connect
        DIGITAL.GetNumPatternInfoRecs
        DIGITAL.GetPatternInfo
        DIGITAL.ReadCounter
        DIGITAL.SetCompareMode
        DIGITAL.SetTimeout
        DIGITAL.TestPattern
