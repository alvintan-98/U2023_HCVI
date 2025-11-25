List each HUT and AUT in this directory separately in this file:

HUT's
-----
 XSDSPTestHUT.ut

   Purpose: Functional testing of DSP Send and DSP Capture API implementations for XS series.
            
            The API are listed in the sections of the Digital Syntax Reference and implemented in files:
	            /vobs/idrivers/digital/fx1_digital/fx1_digital_dsp.cpp
				/vobs/idrivers/digital/fx2_digital/fx2_digital_dsp.cpp
				/vobs/idrivers/digital/fxhs_digital/fxhs_digital_dsp.cpp
	            /vobs/idrivers/digital/fxhv_digital/fxhv_digital_dsp.cpp
	            /vobs/idrivers/digital/global_xs_digital/xs_digital_dsp_capt.cpp
	            /vobs/idrivers/digital/global_xs_digital/xs_digital_dsp_send.cpp
	            /vobs/idrivers/support_lib/include/xs/XS_DSPCapt.h
	            /vobs/idrivers/support_lib/include/xs/XS_DSPSend.h
	            /vobs/idrivers/support_lib/xs_digital/dsp_support/XS_DSPCapt.cpp
	            /vobs/idrivers/support_lib/xs_digital/dsp_support/XS_DSPSend.cpp


   Owner: Anatoly Yurstev
   Created: Feb 26, 2015

   History:
   Date:        Name        Description of change                   
   ==================================================
   Feb 26, 2015 ayurstev    Created
   
   Supported Tester Model: X-Series with FX, FX2, FXHV, or FXHV digital instruments.

        Required HW: At least 2 of any one of the four X-Series digital instruments FX1, FXHV, FXHS, or FX2

        Required Load Board Name: FVLB2
        Associated Adapter Board: Determined at runtime based on installed instruments.

        Simulation Supported: Yes, but very limited coverage. The features tested require actual hardware
        as a reference to the various tests.
     
   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs.  It also requires other header files to probe for
             the board type.)

        DIGITAL DSP Send:

            DIGITAL.DefineParallelSend(Pins, SendName, SendRefName, SendGroupName, MaxWords);
            DIGITAL.DefineSerialSend(Pins, SendName, SendRefName, SendGroupName, MaxWords, WordSize, Orientation);
            DIGITAL.ClearSend(Name);
            DIGITAL.ClearAllSends();
            DIGITAL.LoadSend(SendName, Data)
            DIGITAL.StartSend(SendNames)

        DIGITAL DSP Capture:

            DIGITAL.DefineParallelCapture(Pins, CaptureName, CaptureRefName, MaxWords);
            DIGITAL.DefineSerialCapture(Pins, CaptureName, CaptureRefName, CaptureGroupName, MaxWords, WordSize, Orientation);
            DIGITAL.ClearAllCaptures();
            DIGITAL.ClearCapture(Name);
            DIGITAL.StartCapture(CaptureName);
            DIGITAL.ReadCapture (Name, Data, SimulatedValue);
            DIGITAL.ReadCapture (Name, Offset, NumWords, Data, SimulatedValue);
            DIGITAL.ReadCaptureWordCount(CaptureName);

   Instructions: Execute XSDSPTestHUT.ut from command line.
   
Notes:    
