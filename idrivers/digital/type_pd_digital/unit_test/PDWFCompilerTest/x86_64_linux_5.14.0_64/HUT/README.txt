HUT's
-----
PDWFCompilerTestHUT.ut

    Purpose: Functionally test the features of the PD WFCompiler on hardware.

    Owner:   Mahesh Dua
    Created: 02-12-2022

    History:
    Date:      Name     Description of change                   
    ================================================
    02/12/2022 mdua     Initial release.
    06/03/2022 athongkh Updated the loadboard information and the API list.

    Supported Tester Model:   DiamondX/DxV with PD3x instruments

    Required HW:              One PD3x board in slot 5.
                              Note: If multiple PD3x boards are in the sysmtem, the PD3x board in the first slot will be used.
                                                 
    Required Load Board Name: None
                              Note: This HUT can be run also if the DMDx 50 OHM Fixture Load Board (part # 650-6436) is docked.

    Associated Adapter Board: PD3x_16Sites_AdapterBoard 
   
    Simulation Supported:     Yes, but not all features can be tested in simulation.

    Features Tested:

        PinModes:
            Drive (Off)
            Compare (Pattern, Mask) 
            Load (ActiveLoad, RLoad and Off) 
        Waveforms:
            Edge, Mask and Events (Strobe Data, Float and Valid)
        Tests:
            Utilizing internal loopback mode of PD3x firmware
            BasicFunctional - Multiple timesets, Test LHMV using format based timing, test for pass.
            BasicFunctional - Multiple pins failing at different locations, test for fail.
            BasicFunctional - Mask the failing pins via the pin-mode driver. test for pass.
            CmpMask - Esablish compare masks on PD3x. Perform functional all pass and incremental pass tests.
            CmpSearch - Vary the drive edge to validate the compare edge is programmed correctly.
            SearchAPI - Vary the strobe edge to validate the Search APIs.
            PeriodSearch - Vary the strobe edge to validate the period is programmed correctly.
            TimingExceptions - Validate the AdjustTiming.AdjustPeriod and AdjustFrequency APIs.
            MidBand/Valid -  Verify Midband(M) and Valid(V) using event based timing, test for pass.
            Stored States - Verify functional pass and fail tests with StoredStates Off and On.
            TerminationsCheck - Verify ActiveLoad, RLoad and Off terminations using pin modes. 
        HW References:
            Pattern Pass/Fail (TestPattern)
            Fail Counters (ReadCounter)
            Fail Flags (ReadFlag)

    APIs Tested:

        Include File for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h
 
        Connection
            DIGITAL.Connect
            DIGITAL.Disconnect
        Burst Control
            DIGITAL.TestPattern
        Modes
            DIGITAL.SetCompareMode
            DIGITAL.SetLoadMode
            DIGITAL.GetDriveMode
            DIGITAL.GetCompareMode
            DIGITAL.GetLoadMode
        Flags and Counters
            DIGITAL.ReadCounter
            DIGITAL.ReadFlag
        Parameter Search
            DIGITAL.ReadSearchResult
            DIGITAL.ReadSearchAllPass
            DIGITAL.ReadSearchLastPass
            DIGITAL.ExecuteSearch
            DIGITAL.ExecuteSearchStep
            DIGITAL.SetupSearch
            DIGITAL.RestoreSearchParam
        Timing Exceptions
            DIGITAL.AdjustTiming
            DIGITAL.GetTiming
            DIGITAL.AdjustPeriod
            DIGITAL.GetPeriod
            DIGITAL.AdjustFrequency
            DIGITAL.GetFrequency
        Miscellaneous
            DIGITAL.SetTimeout
            DIGITAL.SetInvalidFloatValue
            DIGITAL.GetInvalidFloatValue

    Instructions: Execute PDWFCompilerTestHUT.ut from command line.
        There should be no error message. All tests must pass.
