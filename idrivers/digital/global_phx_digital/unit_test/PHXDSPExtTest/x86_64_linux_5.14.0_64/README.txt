List each HUT and AUT in this directory separately in this file:

EUT's
-----
 PHXDSPExtTestEUT.ut

   Purpose: Tests the UTL API driver implementations for Diamond that are listed in the DSP Send
            and DSP Capture sections of the Digital Syntax Reference.  These are implemented in the files
            phx_digital_dsp_send.cpp and phx_digital_dsp_capt.cpp.

   Owner: Kalai Karuppaiyan
   Created: Mar 28, 2014

   History:
   Date:        Name    Description of change                   
   ================================================
   May 28, 2010 KK        Initial release.

   Supported Tester Model: Diamond with DPIN96-32M or DPIN96-64M instruments

        Simulation Supported: Yes. 

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs.  It also requires other header files to probe for
             the board type.)

        DIGITAL DSP Send:

            DIGITAL.DefineParallelSend(Pins, SendName, SendRefName, MaxWords);
            DIGITAL.DefineSerialSend(Pins, SendName, SendRefName, SendGroupName, MaxWords, WordSize, Orientation);
            DIGITAL.GetSendNames();
            DIGITAL.GetSendInfo(SendName);
            DIGITAL.ClearSend(SendName);
            DIGITAL.ClearAllSends();
            DIGITAL.LoadSend(SendName, Data)
            DIGITAL.StartSend(SendNames)

        DIGITAL DSP Capture:

            DIGITAL.DefineParallelCapture(Pins, CaptureName, CaptureRefName, MaxWords);
            DIGITAL.DefineSerialCapture(Pins, CaptureName, CaptureRefName, CaptureGroupName, MaxWords, WordSize, Orientation);
            DIGITAL.GetCaptureNames();
            DIGITAL.GetCaptureInfo(CaptureName);
            DIGITAL.ClearCapture(CaptureName);
            DIGITAL.ClearAllCaptures();
            DIGITAL.StartCapture(CaptureName);
            DIGITAL.ReadCapture(CaptureName);
            DIGITAL.ReadCaptureWordCount(CaptureName);

   Instructions: Execute PHX_DSPExtTestEUT.ut from command line.


