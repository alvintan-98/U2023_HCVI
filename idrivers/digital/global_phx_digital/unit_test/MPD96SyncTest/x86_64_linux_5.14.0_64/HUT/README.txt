List each HUT and AUT in this directory separately in this file:

HUT's
-----
MPD96SyncTest1SiteHUT.ut

   Purpose: Tests the UTL API driver implementations for MP with D96 on DMDx (using 1 site)
   that are listed in the Sync section of the Digital Syntax Reference.

   Owner: Tom Lamson
   Created: Oct 25, 2013

   History:
   Date:        Name    Description of change                   
   ================================================
   Oct 25, 2013 TL      Initial release.
   Jan 03, 2014 TL      Renamed to MPD96SyncTest1SiteHUT.ut
   May 08, 2014 TL      Updated Required HW to allow instruments in any slot
   Jun 13, 2014 TL      Updated APIs Tested
   Nov 09, 2014 TL      Replace SetupEntryObject with UnitTestSetupObjects.
   Feb 23, 2015 TL      Added missing awghsb and dighsb to Required HW.
   Apr 30, 2015 TL      Added MTD (Multi Time Domain) tests.

   Supported Tester Model: DMDx

        Required HW: One MP1 instrument in any slot.
                     One D96 instrument in any slot.
                     One digMW instrument in any slot.
                     One awghsb instrument in any slot.
                     One dighsb instrument in any slot.

        Required Load Board Name: None
        Associated Adapter Board: AdapterBoardSync
        Simulation Supported: Yes

   APIs Tested:

        DIGITAL.ConnectSyncRefs(BurstName);    
        DIGITAL.DisconnectSyncRefs();
        DIGITAL.GetSyncRefs (BurstName);

   Instructions: Execute MPD96SyncTest1SiteHUT.ut from command line and verify no error messages.

MPD96SyncTest2SiteHUT.ut

   Purpose: Tests the UTL API driver implementations for MP with D96 on DMDx (using 2 sites)
   that are listed in the Sync section of the Digital Syntax Reference.

   Owner: Tom Lamson
   Created: Jan 03, 2014

   History:
   Date:        Name    Description of change                   
   ================================================
   Jan 03, 2014 TL      Initial release.
   May 08, 2014 TL      Updated Required HW to allow instruments in any slot
   Jun 13, 2014 TL      Updated APIs Tested
   Sep 25, 2014 TL      Revise "no trigger" test due to behavior change from U5.0.X.
                        This unit test calls DIGITAL.ConnectSyncRefs() but uses a pattern that has no pattern-type sync refs.
                        Revise the calls to DSP.ConnectTrigger() to only occur in the EUT since we don't want errors in the HUT.
                        Revise the check for DSP.Wait() from true (timed out) to false (did not time out).
   Nov 09, 2014 TL      Replace SetupEntryObject with UnitTestSetupObjects.
   Dec 23, 2014 TL      Add TEST(MPD96TestSync2) which uses a different set of pattern triggers to ensure that some come from D96.
   Feb 23, 2015 TL      Added missing awghsb and dighsb to Required HW.
   Apr 30, 2015 TL      Added MTD (Multi Time Domain) tests.

   Supported Tester Model: DMDx

        Required HW: Two MP1 instruments in any slot.
                     Two D96 instruments in any slot.
                     One digMW instrument in any slot.
                     One awghsb instrument in any slot.
                     One dighsb instrument in any slot.

        Required Load Board Name: None
        Associated Adapter Board: AdapterBoardSync
        Simulation Supported: Yes

   APIs Tested:

        DIGITAL.ConnectSyncRefs(BurstName);
        DIGITAL.DisconnectSyncRefs();
        DIGITAL.GetSyncRefs (BurstName);

   Instructions: Execute MPD96SyncTest2SiteHUT.ut from command line and verify no error messages.

