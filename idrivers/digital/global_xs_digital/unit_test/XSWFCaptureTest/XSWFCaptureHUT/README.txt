XSWFCaptureHUT.ut

   Purpose: Tests the UTL API driver implementations for XS that are listed in the Waveform Capture sections of the Digital Syntax Reference.
            These are implemented in the file gx_digital_capture.cpp.

   Owner:   Peter Reiter
   Created: 12-04-2014

   History:
   Date:        Name    Description of change
   ================================================
   12-04-2014   par    Initial release.
   06-09-2015   ayu    Removed SUT test, Added Automatic Adapter Board Selection

   Supported Tester Model: FX

        Required HW: One of F1, FX2 , FXHS, and FXHV in one of following slots:
         		13, 14, 15, 16, 18, 19, 20, 21, 45, 46, 47, 48, 50, 51, 52, 53, 77,
                78, 79, 80, 82, 83, 84, 85, 109, 110, 111, 112, 114, 115, 116, 117

        Required Load Board Name: No loadboard is required, if a loadboard is installed the test will still pass
        Associated Adapter Board: Automatic board selection 
        Simulation Supported: The test will pass, but no testing is done.

   APIs Tested:

        Include Files for API's listed below:
            /vobs/objects/include/UTL_ModelInterface.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs.  It also requires other header files to probe for
             the board type.)

        WAVEFORM CAPTURE:
            UTL_WFCaptureCalcProgress
            UTL_WFCaptureExecResponse
            UTL_WFCaptureExecScope

            Note: The unit test does not call these APIs directly, rather it executes waveform capture which calls them.

   Instructions: Execute XSWFCaptureHUT.ut from command line.
