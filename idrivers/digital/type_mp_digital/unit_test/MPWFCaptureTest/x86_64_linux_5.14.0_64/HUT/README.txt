MPWFCapTestHUT.ut

   Purpose: Tests the UTL API driver implementations for MP1 that are listed in the Waveform Capture sections of the Digital Syntax Reference.
            These are implemented in the file mp_digital_capture.cpp.

   Owner:   Peter Reiter
   Created: 08-07-2014

   History:
   Date:        Name    Description of change
   ================================================
   08-07-2014   dlam    Initial release.
   10-23-2014   par     First complete release
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   07-14-2015   par     Updated required loadboard

   Supported Tester Model: DMDx

        Required HW: One MP1 in any slot

        Required Load Board Name: Tornado Loopback Adapter
        Associated Adapter Board: MP_TriSites_Adapterboard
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

   Instructions: Execute MPWFCapTestHUT.ut from command line.
