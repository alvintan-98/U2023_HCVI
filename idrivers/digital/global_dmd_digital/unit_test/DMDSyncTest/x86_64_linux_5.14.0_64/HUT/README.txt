List each HUT and AUT in this directory separately in this file:

HUT's
-----
DMDSyncTestHUT.ut

   Purpose: Tests the UTL API driver implementations for Diamond that are listed in the Sync section of the
   Digital Syntax Reference.  These are implemented in the file dmd_digital_sync.cpp.

   Owner: Tom Lamson
   Created: Apr 20, 2010

   History:
   Date:        Name    Description of change                   
   ================================================
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   Nov 04, 2014 TL      Replace SetupEntryObject with UnitTestSetupObjects.
   Jun 18, 2014 TDL     Updated EUT tests. HUT is not affected.
   Jul 22, 2013 TDL     Fixed a bug in WaveformTable that caused intermittant failures.
                        Reordered this history to be most recent first.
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
   May 22, 2012 TDC     renamed test
   Nov 13, 2011 BT      Added checks for doubling connecting and doubly disconnecting pin-based SyncRefs
   Apr 20, 2010 BT      Initial release.

   Supported Tester Model: Diamond

        Required HW: Two DPIN96-32M or -64M instruments with Fpga:DD1096_MC::DesignRev 0x50507 or higher.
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

   Instructions: Execute DMDTestSyncHUT.ut from command line and verify no error messages.

DMDSyncTest2SHUT.ut

   Purpose: Two site version of the DMDSyncTestHUT.ut

   Owner: Tom Lamson
   Created: Jun 21, 2013

   History:
   Date:        Name    Description of change                   
   ================================================
   Jun 18, 2014 TDL     Updated EUT tests. HUT is not affected.
   Jul 22, 2013 TDL     Fixed a bug in WaveformTable that caused intermittant failures.
   Jun 21, 2013 TDL     Initial release.

   Supported Tester Model: Diamond

        Required HW: Two DPIN96-32M or -64M instruments with Fpga:DD1096_MC::DesignRev 0x50507 or higher.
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

   Instructions: Execute DMDTestSync2SHUT.ut from command line and verify no error messages.
