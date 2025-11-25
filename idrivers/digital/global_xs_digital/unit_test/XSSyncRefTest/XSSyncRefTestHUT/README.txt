List each HUT and AUT in this directory separately in this file:

---------------------------------------------------------------------------

HUT's
-----
XSSyncRefTestHUT.ut

   Purpose: Tests the UTL API driver implementations for X-Series that are listed in the SyncRef section
   of the Digital Syntax Reference.  These are implemented in the file idrivers/digital/xs_digital/xs_digital_sync.cpp.

   Owner: Tom Lamson
   Created: May 25, 2011

   History:
   Date:        Name    Description of change                   
   ================================================
   May 25, 2011 BT      Initial release.
   Jun 22, 2011 BT      Added test XSTestSyncRef_CPUPat_MSDI to check CPU as a trigger source
   Jul 06, 2011 LRS     Corrected MSDIThSyncBusPat.uno for syntax in both
                        SyncRef declaration and micro-instructions (too many commas).
   Oct 03, 2011 BT      Add pin-based trigger tests that don't supply a user sync clock
   May 22, 2012 TDC     Renamed test
   Sep 07, 2012 TL      Added tests for DIGITAL.ConnectSyncRefTrigger and DIGITAL.ConnectSyncRefClock.
                        Updated Required HW to two FX1/FX2 instruments.
                        Renamed Adapter Board to reflect need for Pin16.
   Oct 23, 2012 TL      Added negative test for illegally calling VI.ConnectMeasureTrigger() 
                        after DIGITAL.DisconnectSyncRefs().
   Feb 28, 2013 TDC     Added adapterBoard for testing FXHS boards
   Aug 26  2013 TDL     Updated XSSyncRefTestLIB.err for changed error message for illegal pin.
   Mar 03, 2015 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects
   Jun 30  2015 TDL     Re-write for UDIG:
                        - Update Required HW for TMBD.
                        - Move files to sub-directory XSSyncRefTestHUT
                        - Move all negative tests to XSSyncRefTestSUT
   Sep 11  2015 TDL     Re-write per test plan.
   Sep 15  2015 TDL     Add tests for mixed destination pins (ovi and systrigin) 
                        with pin type and pattern type in the same burst.
   Sep 17  2015 TDL     Add tests for evx2. Modified test to pass with or without a loadboard.
   Jun 15  2017 TDL     Move adapter board initialization to AppsLib.
                        Revise flow to initialize adapter board before changing flow node (see SPR165844)
                        Convert pattern file TestSync.uno to UDIG.
                        Update required HW to allow instrument in any slot.
   Sep 15  2017 TDL     Update Required Load Board to "No loadboard is required, if a loadboard is installed the test will still pass"

   Supported Tester Model: X-Series with FX1,FX2,FXHV, or FXHS digital instruments.

        Required HW: One FX1/FX2/FXHV instrument in any slot.
                     One OVI instrument in slot 2.
                     One TMBD in slot 17 with one of these part numbers: 974-1107, 974-1108, 974-1109, 974-1110.

        Required Load Board: No loadboard is required, if a loadboard is installed the test will still pass.
        Associated Adapter Board: Determined at run time
        Simulation Supported: Yes

   APIs Tested:

        DIGITAL.ClearSyncRefTriggerLatch(SyncRef)
        DIGITAL.ConnectFlag(Flag, SyncRef)
        DIGITAL.ConnectSyncRefClock(SyncRef, ...)
        DIGITAL.ConnectSyncRefTrigger(SyncRef, ...)
        DIGITAL.ConnectSyncRefs(Pattern)
        DIGITAL.DisconnectFlag(Flag)
        DIGITAL.DisconnectSyncRefs()
        DIGITAL.DisconnectSyncRef(SyncRef)
        DIGITAL.GetFlagSyncRef(Flag)
        DIGITAL.GetSyncRefPinInfo(SyncRef)
        DIGITAL.GetSyncRefs(Pattern)

   Instructions: Execute XSTestSyncRefHUT.ut from command line.

---------------------------------------------------------------------------
