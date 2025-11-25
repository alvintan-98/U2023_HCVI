HUT's
-----
1. PDSyncTest1SiteHUT.ut

    Purpose: Tests the UTL API driver implementations for PD3x on DMDx (using 1 site)
    that are listed in the Sync section of the Digital Syntax Reference.

    History:
    Date:      Name     Description of change       
    ================================================
    05/26/2020 kkaruppa Initial release.
    06/02/2022 athongkh Updated the loadboard information and the API list.

    Supported Tester Model: DiamondX
    Required HW: PD3x on slot 5 and GX1 (or DPIN86) on slot 14.

    Required Load Board:
        The DMDx 50 OHM Fixture Load Board (part # 650-6436) has the PD3x SQA Finger Board (part # 974-1841).
        This finger board has resistors connected to some channels and cable connections from
        the GX1 or DPIN96 channels to PD3x channels.
    Associated Adapter Boards:
        GX1x_PD3x_Board or DPIN96_PD3x_Board
    Simulation Supported: Yes

    Notes: To optimize the SQA HUT testing time, some API's that are not
        required to test on hardware are tested in EUT (../PDSyncTestEUT/PDSyncTestLIB.cpp)

    APIs Tested:

        Connection
            DIGITAL.Connect
            DIGITAL.Disconnect
        Synchronization
            DIGITAL.ConnectSyncRefs
            DIGITAL.ConnectSyncRefTrigger
            DIGITAL.DisconnectSyncRef
            DIGITAL.DisconnectSyncRefs
            DIGITAL.GetSyncRefs           (EUT only)
        Modes
            DIGITAL.SetInstrumentMode
            DIGITAL.SetDriveMode
            DIGITAL.SetLoadMode
        Levels
            DIGITAL.SetVref
            DIGITAL.SetVihVil
        Burst Control
            DIGITAL.TestPattern
            DIGITAL.WaitForFlag
            DIGITAL.WaitForPatternResult
            DIGITAL.StartPattern          (EUT only)
            DIGITAL.ExecutePattern        (EUT only)
        Flags and Counters
            DIGITAL.ReadCounter
            DIGITAL.SetFlag
        States
            DIGITAL.SetDriveState
        Miscellaneous
            DIGITAL.Initialize
        
    Instructions: Execute PDSyncTest1SiteHUT.ut from command line.
        There should be no error message. All tests must pass.


2. PDSyncTestMultiSiteHUT.ut

    Purpose: Tests the UTL API driver implementations for PD3x on DMDx (using 4 sites)
    that are listed in the Sync section of the Digital Syntax Reference.

    History:
    Date:      Name     Description of change       
    ================================================
    05/26/2020 kkaruppa Initial release.
    06/02/2022 athongkh Updated the loadboard information and the API list.

    Supported Tester Model: DiamondX
    Required HW: PD3x on slot 5 and GX1 (or DPIN86) on slot 14.

    Required Load Board:
        The DMDx 50 OHM Fixture Load Board (part # 650-6436) has the PD3x SQA Finger Board (part # 974-1841).
        This finger board has resistors connected to some channels and cable connections from
        the GX1 or DPIN96 channels to PD3x channels.
    Associated Adapter Boards:
        GX1x_PD3x_4Sites_Board or DPIN96_PD3x_4Sites_Board
    Simulation Supported: Yes

    Notes: To optimize the SQA HUT testing time, some API's that are not
        required to test on hardware are tested in EUT (../PDSyncTestEUT/PDSyncTestLIB.cpp)

    APIs Tested:

        Include File for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        Connection
            DIGITAL.Connect
            DIGITAL.Disconnect
        Synchronization
            DIGITAL.ConnectSyncRefs
            DIGITAL.ConnectSyncRefTrigger
            DIGITAL.DisconnectSyncRef
            DIGITAL.DisconnectSyncRefs
            DIGITAL.GetSyncRefs           (EUT only)
        Modes
            DIGITAL.SetInstrumentMode
            DIGITAL.SetDriveMode
            DIGITAL.SetLoadMode
        Levels
            DIGITAL.SetVref
            DIGITAL.SetVihVil
        Burst Control
            DIGITAL.TestPattern
            DIGITAL.WaitForFlag
            DIGITAL.WaitForPatternResult
            DIGITAL.StartPattern          (EUT only)
            DIGITAL.ExecutePattern        (EUT only)
        Flags and Counters
            DIGITAL.ReadCounter
            DIGITAL.SetFlag
        States
            DIGITAL.SetDriveState
        Miscellaneous
            DIGITAL.Initialize
        
    Instructions: Execute PDSyncTestMultiSiteHUT.ut from command line.
        There should be no error message. All tests must pass.


    Connectivity Issue Check:
        As this HUT is relying on PD3x finger board installed on the PD3x and GX1 (or DPIN96) instruments,
        it is exposed to random connectivity issue. In order to make it easy to detect the connectivity issue when
        new load board is installed, this HUT has been updated with connection resistance test as first system level test.
        If the connection test passes, it will continue to run rest of the HUT tests as normal.
        If the connection test fails, it will report the failing pins and skip rest of the HUT
        tests (as they more than likely will fail).
        The user running this HUT should reseat the load board, clean the load board connection (if required) and
        if connectivity problem persist, ask for hardware engineering support to resolve it.
        Always report connection issue to hardware engineering and steps taken to resolve them.

