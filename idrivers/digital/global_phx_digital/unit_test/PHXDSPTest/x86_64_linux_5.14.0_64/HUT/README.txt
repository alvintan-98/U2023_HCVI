List each HUT and AUT in this directory separately in this file:

HUT's
-----
 PHXDSPTestHUT.ut

   Purpose: Tests the UTL API driver implementations for Diamond that are listed in the DSP Send
            and DSP Capture sections of the Digital Syntax Reference.  These are implemented in the files
            dmd_digital_dsp_send.cpp and dmd_digital_dsp_capt.cpp.

   Owner: Kui Gong
   Created: May 22, 2010

   History:
   Date:        Name    Description of change                   
   ================================================
   Nov 06, 2015 KK        Added test case for SPR159796, SPR159468 to verify
                          1) Deserializers are allocated only for Active sites resources
                          2) Only one Deserializer allocated for Shared Pin
   Jul 16, 2014 TDL       Updated the test case for SPR153575, just to prove that 
                          calling ConnectSyncRefs() after StartSend() does not affect/clear DSP setup.
  	  	  	  Not needed for DSP test.
   Jul 08, 2014 GLT       Modified DSP Send patterns to use the SendPipeline instead of RPT 96.
   Mar 27, 2014 K Gong    Updated the test case for SPR152597 related large capture data read
   Oct 18, 2013 GLT       Added test for UTLPatternSupport::GetDspControlInfo method
   Aug 12, 2013 K,Gong    Ported this test to UDIG
   Oct 17, 2012 C.Jones   Reduce hardware coverage from up to 8 sites down to 2 sites
   May 22, 2012 T.Canup   Renamed test
   Aug 30, 2011 B.White   Re-submit test for SQA Approval.
   Jun 30, 2011 B.White   Add this test to the Phoenix HUT set.
   Sep 09, 2010 FDN	  Added digital pin connection before PatternBurst.
   May 22, 2010 KG        Initial release.

   Supported Tester Model: Diamond with DPIN96-32M or DPIN96-64M instruments

        Required HW: 2 DPIN96 covering Site 1 and 2

        Required Load Board Name: 2 OddEven LoadBoard for each installed DPIN96
        Associated Adapter Board:
        Simulation Supported: No. 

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

   Instructions: Execute PHX_TestDSPHUT.ut from command line.


