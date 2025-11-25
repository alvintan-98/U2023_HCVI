HUT's
-----
PDHWMSTestHUT.ut

    Purpose: Functionally test the Hardware Multisite features of the PD3x WFCompiler.

    Owner:   Mahesh Dua
    Created: 05-01-2021

    History:
    Date:      Name     Description of change                   
    ================================================
    05/01/2021 mdua     Initial release.
    06/03/2022 athongkh Updated the loadboard information and the API list.

    Supported Tester Model:   DiamondX with PD3x instruments

    Required HW:              One PD3x board in slot 5.
                              Note: If multiple PD3x boards are in the sysmtem, the PD3x board in the first slot will be used.
                                                 
    Required Load Board Name: None
                              Note: This HUT can be run also if the DMDx 50 OHM Fixture Load Board (part # 650-6436) is docked.

    Associated Adapter Boards: PD3x_4Sites_AdapterBoard 

    Simulation Supported:     Yes, but not all features can be tested in simulation because some tests rely
                              on specific per-cycle and per-pin failures that are only generated on hardware.
                              Only tests that apply to simulation are run in simulation mode.

    Features Tested:

        PDBasicFunc Tests:
            Basic functional test to insure tester is an appropriate reference.
            Tests:
                BasicFunc1 (Single timeset, test for pass)
            HW References:
                Pattern Pass / Fail (TestPattern)
                Fail Counters (ReadCounter)
        
        PDHWMS Tests:    
            Test in HWMS mode with a match pattern that is designed to converge after different match
            loops per site. Verify the end cycle counts are different per site with running separate
            and are the same cycle counts when running synchronized.
            Tests:
                HWMSBurst (Each site / segment separate)
                GlobalBurst (Each site / segment synchronized)
            HW References:
                Test Counters (ReadCounter)

        PDHWMSSyncReference Tests:
            Test trigger logs in HWMS mode to insure triggers are different per site when running
            separate and are the same when running synchronized.
            Tests:
               HWMSSyncBurst (Each site / segment separate)
               GlobalSyncBurst (Each site / segment synchronized)
            HW References:
                Trigger logs (ReadTriggerState)

    APIs Tested:

        Include File for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        Connection
            DIGITAL.Connect
            DIGITAL.Disconnect
        Burst Control
            DIGITAL.AbortPattern
            DIGITAL.StartPattern
            DIGITAL.TestPattern
            DIGITAL.ReadPatternStatus
            DIGITAL.SetJSRIAddress
            DIGITAL.WaitForPattern
        Flags and Counters
            DIGITAL.ReadCounter
            DIGITAL.ReadFlag
            DIGITAL.SetFlag
            DIGITAL.WaitForFlag
        Syncchronization 
            DIGITAL.ConnectSyncRefs
            DIGITAL.DisconnectSyncRefs(
        Miscellaneous
            DIGITAL.SetTimeout

    Instructions: Execute PDHWMSTestHUT.ut from command line.
        There should be no error message. All tests must pass.

