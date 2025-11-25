HUT's
-----
PDBurstTestHUT.ut

    Purpose: Tests the UTL API driver implementations for PD3x that are listed in the Burst, Fail Log,
             Flags, Condition Loop, Keep Alive, Non Contigious loop sections of the Digital Syntax Reference.
             These are implemented in the files pd_digital_burst.cpp, pd_digital_fail_log.cpp, and pd_digital_flags.cpp.

    Owner:   Mahesh Dua 
    Created: March 16, 2021

    History:
    Date:      Name     Description of change                   
    ================================================
    03/16/2022 mdua     Initial release.
    06/02/2022 athongkh Updated the loadboard information and the API list.

    Supported Tester Model:   DiamondX with PD3x instruments

    Required HW:              One PD3x board in slot 5.
                              Note: If multiple PD3x boards are in the sysmtem, the PD3x board in the first slot will be used.
                                                 
    Required Load Board Name: None
                              Note: This HUT can be run also if the DMDx 50 OHM Fixture Load Board (part # 650-6436) is docked.

    Associated Adapter Board: PD3x_16Sites_AdapterBoard 
   
    Simulation Supported:     Yes, but not all features can be tested in simulation because some tests rely
                              on specific per-cycle and per-pin failures that are only generated on hardware.
                              Only tests that apply to simulation are run in simulation mode.

    APIs Tested:

        Include File for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs. It also requires other header files to probe for
             the board type.)

        Connection
            DIGITAL.Connect
            DIGITAL.Disconnect
        Burst Control
            DIGITAL.AbortPattern
            DIGITAL.ClearActiveKeepAlivePattern
            DIGITAL.ExecutePattern
            DIGITAL.GetActiveKeepAlivePattern
            DIGITAL.GetJSRIAddress
            DIGITAL.GetNumPatternInfoRecs
            DIGITAL.GetPatternInfo
            DIGITAL.GetPatternPinInfo
            DIGITAL.ReadPatternStatus
            DIGITAL.SetActiveKeepAlivePattern
            DIGITAL.SetJSRIAddress
            DIGITAL.StartPattern
            DIGITAL.TestPattern
            DIGITAL.WaitForPattern
            DIGITAL.WaitForPatternResult
        Flags and Counters
            DIGITAL.ReadCounter
            DIGITAL.ReadFlag
            DIGITAL.SetFlag
            DIGITAL.WaitForFlag
        Fail Log
            DIGITAL.CaptureFailCycles
            DIGITAL.CaptureAllCycles
            DIGITAL.CaptureDomainFailCycles
        Miscellaneous
            DIGITAL.SetTimeout
            DIGITAL.GetTimeout

    Instructions: Execute PDBurstTestHUT.ut from command line.
        There should be no error message. All tests must pass.

