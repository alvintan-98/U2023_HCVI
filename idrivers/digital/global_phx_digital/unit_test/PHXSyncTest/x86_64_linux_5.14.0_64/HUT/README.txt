List each HUT and AUT in this directory separately in this file:

HUT's
-----
PHXSyncTestHUT.ut

   Purpose: Tests the UTL API driver implementations for Diamond on DMDx that are listed in the Sync section of the
   Digital Syntax Reference.  These are implemented in the file dmd_digital_sync.cpp.

   Owner: Tom Lamson
   Created: Apr 20, 2010

   History:
   Date:        Name    Description of change                   
   ================================================
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   Nov 09, 2014 TL      Replace SetupEntryObject with UnitTestSetupObjects.
   Jun 02, 2014 TDL     Added TEST(PHXTestNoSyncRefs). See SPR153575
                        "DIGITAL.ConnectSyncRefs() API disable selected DspSend."
   May 23, 2014 TDL     Disabled TEST(PHXTestSyncPinPat). See SPR153568 
                        "D96 Pin trigger and pattern trigger from one instrument does not work"
                        Added some negative EUT tests for this scenario.
   May 14, 2014 TDL     Added some additional debug statements. No functional changes to test.
   Nov 06, 2013 TDL     Fixed a bug that prevented test of awg settling time.
                        Changed DrNorm NRZ format to match original waveform.
   Jul 22, 2013 TDL     Fixed a bug in WaveformTable that caused intermittant failures.
   Jun 21, 2013 TDL     Translated to UDIG, renamed adapterboard, and revised required HW.
                        Note: HUT has been qualified for CentOS6 only.
                        Modified test so that it also runs as EUT and HUT passes in simulation.
                        Removed obsolete calls to internal interfaces.
                        Removed note that "Error messages will appear in the ErrorDisplay..."
                        Added Pattern based Sync tests for these newly supported APIs:
                        DIGITAL.ConnectSyncRef(SyncRef, Burst)
                        DIGITAL.ConnectSyncRef(SyncRef, Pattern)
                        DIGITAL.ConnectSyncRefs(Burst)
                        DIGITAL.ConnectSyncRefs(Pattern)
                        DIGITAL.GetSyncRefs(Burst)
                        DIGITAL.GetSyncRefs(Pattern)
   May 22, 2012 TDC     Renamed test
   Nov 13, 2011 BT      Added checks for doubling connecting and doubly disconnecting pin-based SyncRefs
   Aug 30, 2011 B.White Re-Submit test for SQA Approval.
   Jun 30, 2011 B.White Add this test to the Phoenix HUT set.
   Apr 20, 2010 BT      Initial release.

   Supported Tester Model: DMDx

        Required HW: Two DPIN96-32M or -64M instruments
                     One digMW instrument.

        Required Load Board Name: None
        Associated Adapter Board: AdapterBoardSync
        Simulation Supported: Yes

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        DIGITAL SYNC:
            DIGITAL.ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TriggerMode)
                Only CmpPath DIGITAL_CMP_VOH is legal on Diamond and is tested.
                Both EdgeType EDGE_RISING and EDGE_FALLING are tested.
                Only TriggerMode DIGITAL_TRIGGER_PULSE is legal on Diamond and is tested.
            DIGITAL.DisconnectSyncRefs()
            DIGITAL.DisconnectSyncRef(SyncRef)
            DIGITAL.GetSyncRefPinInfo(SyncRef)

            DIGITAL.ConnectSyncRef(SyncRef, Burst)
            DIGITAL.ConnectSyncRef(SyncRef, Pattern)
            DIGITAL.ConnectSyncRefs(Burst)
            DIGITAL.ConnectSyncRefs(Pattern)
            DIGITAL.GetSyncRefs(Burst)
            DIGITAL.GetSyncRefs(Pattern)

            The following are not applicable on Diamond and are not supported:
                DIGITAL.ConnectSyncRefClock(SyncRef, Pin, CmpPath, EdgeType)
                DIGITAL.ClearSyncRefTriggerLatch(SyncRef)
                DIGITAL.ConnectFlag(Flag, SyncRef)
                DIGITAL.GetFlagSyncRef(Flag)
                DIGITAL.DisconnectFlag(Flag)

   Instructions: Execute PHXTestSyncHUT.ut from command line and verify no error messages.

PHXSyncTest2SHUT.ut

   Purpose: Two site version of the PHXSyncTestHUT.ut

   Owner: Tom Lamson
   Created: Jun 21, 2013

   History:
   Date:        Name    Description of change                   
   ================================================
   Nov 09, 2014 TL      Replace SetupEntryObject with UnitTestSetupObjects.
   May 14, 2014 TDL     Added some additional debug statements. No functional changes to test.
   Nov 06, 2013 TDL     Changed DrNorm NRZ format to match original waveform.
   Jul 22, 2013 TDL     Fixed a bug in WaveformTable that caused intermittant failures.
   Jun 21, 2013 TDL     Initial release.

   Supported Tester Model: Diamond

        Required HW: Two DPIN96-32M or -64M instruments.
                     One digMW instrument.

        Required Load Board Name: None
        Associated Adapter Board: AdapterBoardSync2S
        Simulation Supported: Yes

   APIs Tested:

        DIGITAL SYNC:
            DIGITAL.ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TriggerMode)
                Only CmpPath DIGITAL_CMP_VOH is legal on Diamond and is tested.
                Both EdgeType EDGE_RISING and EDGE_FALLING are tested.
                Only TriggerMode DIGITAL_TRIGGER_PULSE is legal on Diamond and is tested.
            DIGITAL.DisconnectSyncRefs()
            DIGITAL.DisconnectSyncRef(SyncRef)
            DIGITAL.GetSyncRefPinInfo(SyncRef)

            DIGITAL.ConnectSyncRef(SyncRef, Burst)
            DIGITAL.ConnectSyncRef(SyncRef, Pattern)
            DIGITAL.ConnectSyncRefs(Burst)
            DIGITAL.ConnectSyncRefs(Pattern)
            DIGITAL.GetSyncRefs(Burst)
            DIGITAL.GetSyncRefs(Pattern)

            The following are not applicable on Diamond and are not supported:
                DIGITAL.ConnectSyncRefClock(SyncRef, Pin, CmpPath, EdgeType)
                DIGITAL.ClearSyncRefTriggerLatch(SyncRef)
                DIGITAL.ConnectFlag(Flag, SyncRef)
                DIGITAL.GetFlagSyncRef(Flag)
                DIGITAL.DisconnectFlag(Flag)

   Instructions: Execute PHXTestSync2SHUT.ut from command line and verify no error messages.
