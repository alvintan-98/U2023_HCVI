HUT's
-----
PDWFCaptureHUT.ut

    Purpose: Tests the UTL API driver implementations for PD3x that are listed in the Waveform Capture sections
             of the Digital Syntax Reference. These are implemented in the file gx_digital_capture.cpp.

    History:
    Date:      Name     Description of change                   
    ================================================
    01/12/2022 gtellgre Initial release.
    06/02/2022 athongkh Updated the loadboard information and the API list.

    Supported Tester Model:   DiamondX with PD3x instruments

    Required HW:              One PD3x board in slot 5.
                              Note: If multiple PD3x boards are in the sysmtem, the PD3x board in the first slot will be used.
                                                 
    Required Load Board Name: None
                              Note: This HUT can be run also if the DMDx 50 OHM Fixture Load Board (part # 650-6436) is docked.

    Associated Adapter Boards: PD_4Sites_Adapterboard 
   
    Simulation Supported:     Yes, but simulation data is included that will be introduced into the driver via special
                              hooks when the test is run in simulation mode.

    APIs Tested:

        Include Files for API's listed below:
            /vobs/objects/include/UTL_ModelInterface.h
            /vobs/idrivers/digital/apps/DIGITAL.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs.  It also requires other header files to probe for
             the board type.)

        WAVEFORM CAPTURE:
            UTL_WFCaptureSave
            UTL_WFCaptureRestore
            UTL_WFCalcProgress
            UTL_WFCaptureExecResponse
            UTL_WFCaptureExecScope

            Note: The unit test does not call these APIs directly, rather it executes waveform capture which calls them.

        Connection
            DIGITAL.Connect
        Burst Control
            DIGITAL.ExecutePattern
        Miscellaneous
            DIGITAL.SetTimeout

    Instructions: Execute PDWFCaptureHUT.ut from command line.
        There should be no error message. All tests must pass.
