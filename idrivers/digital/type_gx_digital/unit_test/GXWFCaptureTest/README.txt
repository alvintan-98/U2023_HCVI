GXWFCapTestHUT.ut

   Purpose: Tests the UTL API driver implementations for GX1 that are listed in the Waveform Capture sections of the Digital Syntax Reference.
            These are implemented in the file gx_digital_capture.cpp.

   Owner:   Peter Reiter
   Created: 12-04-2014

   History:
   Date:        Name    Description of change
   ================================================
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   12-04-2014   par    Initial release.

   Supported Tester Model: DMDx

        Required HW: One GX in any slot

        Required Load Board Name: No loadboard is required to run this test, the test will still pass if a loadboard is installed.
        Associated Adapter Board: GX_QuadSites_PerInstrument_Adapterboard
        Simulation Supported: Yes, simulation data is included that will be introduced into the driver via special hooks when
                              the test is run in simulation mode.

   APIs Tested:

        Include Files for API's listed below:
            /vobs/objects/include/UTL_ModelInterface.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs.  It also requires other header files to probe for
             the board type.)

        WAVEFORM CAPTURE:
            UTL_WFCaptureSave
            UTL_WFCaptureRestore
            UTL_WFCaptureCalcProgress
            UTL_WFCaptureExecResponse
            UTL_WFCaptureExecScope

            Note: The unit test does not call these APIs directly, rather it executes waveform capture which calls them.

   Instructions: Execute GXWFCapTestHUT.ut from command line.
