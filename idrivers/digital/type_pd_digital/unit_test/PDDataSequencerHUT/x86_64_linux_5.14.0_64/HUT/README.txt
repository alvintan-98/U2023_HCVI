HUT's
-----
PDDataSequencerHUT.ut

    Purpose: Test PD3x DIGITAL APIs that are supported with a data sequencer recording.

    Owner:   Mahesh Dua
    Created: 03-17-2022

    History:
    Date:      Name     Description of change                   
    ================================================
    03/17/2022 mdua     Initial release.
    06/03/2022 athongkh Updated the loadboard information and the API list.

    Supported Tester Model:   DiamondX/DxV with PD3x instruments

    Required HW:              One PD3x board in slot 5.
                              Note: If multiple PD3x boards are in the sysmtem, the PD3x board in the first slot will be used.
                                                 
    Required Load Board Name: None
                              Note: This HUT can be run also if the DMDx 50 OHM Fixture Load Board (part # 650-6436) is docked.

    Associated Adapter Boards: PD3x_4Sites_AdapterBoard 
   
    Simulation Supported:     Yes, 

    APIs Tested:

        Include File for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        Connection
            DIGITAL.Connect
            DIGITAL.Disconnect
        Burst Control
            DIGITAL.AbortPattern
            DIGITAL.TestPattern;
            DIGITAL.StartPattern
            DIGITAL.WaitForPatternResult
            DIGITAL.ReadPatternStatus
            DIGITAL.GetPatternInfo
            DIGITAL.GetPatternPinInfo
        Flags and Counters
            DIGITAL.ReadCounter
            DIGITAL.SetFlag 
            DIGITAL.ReadFlag
            DIGITAL.WaitForFlag
        Miscellaneous
            DIGITAL.SetTimeout

    Instructions: Execute PDDataSequencerHUT.ut from command line.
        There should be no error message. All tests must pass.
