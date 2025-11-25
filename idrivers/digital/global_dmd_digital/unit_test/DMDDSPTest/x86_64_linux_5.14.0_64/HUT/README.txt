List each HUT and AUT in this directory separately in this file:

HUT's
-----
 DMDDSPTestHUT.ut

   Purpose: Tests the UTL API driver implementations for Diamond that are listed in the DSP Send
            section of the Digital Syntax Reference.  It is implemented in the file
            DMDDSPTestHUT.cpp.

   Owner: Kui Gong
   Created: May 22, 2010

   History:
   Date:        Name    Description of change                   
   ================================================
   Nov 06, 2015 KK        Added test case for SPR159796, SPR159468 to verify
                          1) Deserializers are allocated only for Active sites resources
                          2) Only one Deserializer allocated for Shared Pin
   Jul 16, 2014 TDL     Updated the test case for SPR153575, just to prove that 
                        calling ConnectSyncRefs() after StartSend() does not affect/clear DSP setup.
  	  	  	Not needed for DSP test.
   Jul 08, 2014 GLT     Modified DSP Send patterns to use <RPT SendPipeline> instead of <RPT 96>
   Mar 27, 2014 K Gong  Updated the test case for SPR152597 related large capture data read
   Oct 18, 2013 GLT     Added test for UTLPatternSupport::GetDspControlInfo method
   Aug 12, 2013 KG      ported this test to UDIG. Two sub-tests are temporary commented 
			out due to SPR149527 in UDIG. They need to be put back later.
   Sep 09, 2010 FDN	Added digital pin connection before PatternBurst.
   May 22, 2010 KG      Initial release.

   Supported Tester Model: Diamond with DPIN96-32M or DPIN96-64M instruments

        Required HW: One DPIN96 in slot 0.  Site 1: pins 0-31.  Site 2: pins 48-79.

        Required Load Board Name: Single Sot OddEven LoadBoard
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

   Instructions: Execute DMDDSPTestHUT.ut from command line.


