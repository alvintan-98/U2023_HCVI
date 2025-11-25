List each HUT and AUT in this directory separately in this file:

HUT's
-----
MPSyncTestHUT.ut

   Purpose: Tests the UTL API driver implementations for MP on DMDx
   for the APIs listed below.

   Owner: Tom Lamson
   Created: Apr 30, 2015

   History:
   Date:        Name    Description of change                   
   ================================================
   Apr 30, 2015 TL      Initial release.
   May 27, 2015 TL      Enable tests that were disabled by SPR158103

   Supported Tester Model: DMDx

        Required HW: One MP1 instrument in any slot.

        Required Load Board Name: None
        Associated Adapter Board: AdapterBoardSync
        Simulation Supported: Yes

   APIs Tested:

        DIGITAL.ConnectSyncRefs(BurstName);    
        DIGITAL.DisconnectSyncRefs();
        DIGITAL.GetSyncRefs (BurstName);        

   Instructions: Execute MPSyncTestHUT.ut from command line and verify no error messages.

MPSyncTest1SiteHUT.ut

   Purpose: Tests the UTL API driver implementations for MP on DMDx (using 1 site)
   for the APIs listed below.

   Owner: Tom Lamson
   Created: Oct 21, 2013

   History:
   Date:        Name    Description of change                   
   ================================================
   Oct 24, 2013 TL      Initial release.
   May 08, 2014 TL      Updated Required HW to allow instruments in any slot
   Jun 17, 2014 TL      Updated APIs Tested
   Sep 25, 2014 TL      Revise "no trigger" test due to behavior change from U5.0.X.
                        This unit test calls DIGITAL.ConnectSyncRefs() but uses a pattern that has no pattern-type sync refs.
                        Revise the calls to DSP.ConnectTrigger() to only occur in the EUT since we don't want errors in the HUT.
                        Revise the check for DSP.Wait() from true (timed out) to false (did not time out).
   Nov 09, 2014 TL      Replace SetupEntryObject with UnitTestSetupObjects.

   Supported Tester Model: DMDx

        Required HW: Two MP1 instruments in any slot.
                     One digMW instrument in any slot.

        Required Load Board Name: None
        Associated Adapter Board: AdapterBoardSync
        Simulation Supported: Yes

   APIs Tested:

        DIGITAL.ConnectSyncRefs(BurstName);    
        DIGITAL.ConnectSyncRefs(PatternName);    
        DIGITAL.DisconnectSyncRefs();
        DIGITAL.GetSyncRefs (BurstName);

   Instructions: Execute MPTestSync1SiteHUT.ut from command line and verify no error messages.

MPSyncTest2SiteHUT.ut

   Purpose: Tests the UTL API driver implementations for MP on DMDx (using 2 sites)
   for the APIs listed below.

   Owner: Tom Lamson
   Created: Oct 21, 2013

   History:
   Date:        Name    Description of change                   
   ================================================
   Oct 24, 2013 TDL     Initial release.
   May 08, 2014 TL      Updated Required HW to allow instruments in any slot
   Jun 17, 2014 TL      Updated APIs Tested
   Sep 25, 2014 TL      Revise "no trigger" test due to behavior change from U5.0.X.
                        This unit test calls DIGITAL.ConnectSyncRefs() but uses a pattern that has no pattern-type sync refs.
                        Revise the calls to DSP.ConnectTrigger() to only occur in the EUT since we don't want errors in the HUT.
                        Revise the check for DSP.Wait() from true (timed out) to false (did not time out).
   Nov 09, 2014 TL      Replace SetupEntryObject with UnitTestSetupObjects.
   Mar 05  2015 TL      Revised AdapterBoard to require 2 MP1s for all sites.

   Supported Tester Model: DMDx

        Required HW: Two MP1 instruments in any slot.
                     One digMW instrument in any slot.

        Required Load Board Name: None
        Associated Adapter Board: AdapterBoardSync
        Simulation Supported: Yes

   APIs Tested:

        DIGITAL.ConnectSyncRefs(BurstName);    
        DIGITAL.DisconnectSyncRefs();
        DIGITAL.GetSyncRefs (BurstName);

   Instructions: Execute MPTestSync2iteSHUT.ut from command line and verify no error messages.

MPSyncTestMultTrigHUT.ut

   Purpose: Tests the UTL API driver implementations for MP on DMDx (using 1 site)
   for the APIs listed below.
   
   This test verifies that multiple triggers can come from an MP1 instrument.

   Owner: Tom Lamson
   Created: Feb 20, 2014

   History:
   Date:        Name    Description of change                   
   ================================================
   Feb 20, 2014 TDL     Initial release.
   Jun 17, 2014 TL      Added to README.txt file.
   Nov 09, 2014 TL      Replace SetupEntryObject with UnitTestSetupObjects.
   Mar 05  2015 TL      Changed Required HW from two MP1 instruments to one.

   Supported Tester Model: DMDx

        Required HW: One MP1 instrument in any slot.
                     One digMW instrument in any slot.

        Required Load Board Name: None
        Associated Adapter Board: AdapterBoardSync
        Simulation Supported: Yes

   APIs Tested:

        DIGITAL.ConnectSyncRefs(BurstName);    
        DIGITAL.DisconnectSyncRefs();
        DIGITAL.GetSyncRefs (BurstName);

   Instructions: Execute MPSyncTestMultTrigHUT.ut from command line and verify no error messages.
