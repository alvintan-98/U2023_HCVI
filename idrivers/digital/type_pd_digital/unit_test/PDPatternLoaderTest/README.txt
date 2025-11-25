HUT's
-----
PDPatternLoaderTestHUT.ut

    Purpose: Test parallel pattern load under different scenarios. Modifies
             the patterns and executes a burst to cause the pattern to load.
             Verifies functional pass and verifies the pattern memory
             against known good pattern memory images.

    History:
    Date:      Name     Description of change                   
    ================================================
    10/02/2020 gtellgre Initial release.
    06/03/2022 athongkh Updated the loadboard information and the API list.

    Supported Tester Model:   DiamondX with PD3x instruments

    Required HW:              One PD3x board in slot 5.
                              Note: If multiple PD3x boards are in the sysmtem, the PD3x board in the first slot will be used.
                                                 
    Required Load Board Name: None
                              Note: This HUT can be run also if the DMDx 50 OHM Fixture Load Board (part # 650-6436) is docked.

    Associated Adapter Board: PD3x_16Sites_AdapterBoard 
   
    Simulation Supported:     No

    Pattern Descriptions:

        DIGFormats.uno        40 vectors with RPTi and LOOP_CPU
        DIGPat1.uno           1 vector
        DIGPat10k.uno         10K vectors             <ENDLOOP*> at the first vector of next block
        DIGPat128.uno         128 vectors
        DIGPat8kminus1.uno    8K-1 vectors
        DIGPat7Blocks.uno     51200 vectors

    APIs Tested:

        Include File for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        Connection
            DIGITAL.Connect
            DIGITAL.Disconnect
        Burst Control
            DIGITAL.AbortPattern
            DIGITAL.TestPattern
            DIGITAL.ClearActiveKeepAlivePattern
            DIGITAL.SetActiveKeepAlivePattern
        Miscellaneous
            DIGITAL.SetTimeout
            DIGITAL.ModifyRepeatCounter

    Instructions: Execute PDPatternLoaderTestHUT.ut from command line.
        There should be no error message. All tests must pass.
