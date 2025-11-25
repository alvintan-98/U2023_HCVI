HUT's
-----
1. PDPatternSystemHUT.ut

  Purpose: Test PD3x incremental pattern editing functionality. 
    History:
    Date:      Name     Description of change                   
    ================================================
    02/02/2020 gtellgre Initial release.
    06/03/2022 athongkh Updated the loadboard information and the API list.
  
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

        Connection
            DIGITAL.Connect
        Modes
            DIGITAL.SetCompareMode
        Burst Control
            DIGITAL.TestPattern
        Flags and Counters
            DIGITAL.ReadCounter
        Fail Log
            DIGITAL.CaptureFailCycles
        Miscellaneous
            DIGITAL.SetTimeout
            DIGITAL.GetInvalidFloatValue
            DIGITAL.ModifyRepeatCounter
            DIGITAL.ModifyLoopCounter

    Instructions: Execute PDPatternSystemHUT.ut from command line.
        There should be no error message. All tests must pass.


2. PDPatternSystemHwmsHUT.ut

    Purpose: Test PD3x incremental pattern editing functionality for hardware multi sites.

    History:
    Date:      Name     Description of change                   
    ================================================
    02/02/2020 gtellgre Initial release.
    06/03/2022 athongkh Updated the loadboard information and the API list.
  
    Supported Tester Model:   DiamondX with PD3x instruments

    Required HW:              One PD3x board in slot 5.
                              Note: If multiple PD3x boards are in the sysmtem, the PD3x board in the first slot will be used.
                                                 
    Required Load Board Name: None
                              Note: This HUT can be run also if the DMDx 50 OHM Fixture Load Board (part # 650-6436) is docked.

    Associated Adapter Board: PD3x_4Sites_AdapterBoard 
   
    Simulation Supported:     No

    APIs Tested:

        Include File for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        Connection
            DIGITAL.Connect
        Modes
            DIGITAL.SetCompareMode
        Burst Control
            DIGITAL.TestPattern
        Flags and Counters
            DIGITAL.ReadCounter
        Miscellaneous
            DIGITAL.SetTimeout
            DIGITAL.ModifyRepeatCounter
            DIGITAL.ModifyLoopCounter

    Instructions: Execute PDPatternSystemHwmsHUT.ut from command line.
        There should be no error message. All tests must pass.

