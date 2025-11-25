List each HUT and AUT in this directory separately in this file:

HUT's
-----
 GXDSPMTDTestHUT.ut

   Purpose: To test  GX DSP Send and DSP Capture driver functionality in MultiTime Domain mode.
            These are implemented in files  gx_digital_dsp_send.cpp and gx_digital_dsp_capt.cpp located in /vobs/idrivers/digital/type_gx_digital folder  
            and files located in /vobs/idrivers/support_lib/gx_digital/dsp_support folder


   Owner: Anatoly Yurstev
   Created: June 17, 2014

   History:
   Date:        Name        Description of change                   
   ==================================================
   Jun 17, 2014 ayurstev    Created
   Nov 17, 2014 ayurstev    Update
   Jan 3,  2014 ayurstev    Update
   Jan 28, 2016 Niraj       Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).
   
   Supported Tester Model: DMDx with GX1 instruments

        Required HW: One GX1 instrument in any slot

        Required Load Board Name: Stinger Odd/Even Loopback Adapter
        Associated Adapter Board:
        Simulation Supported: Yes. 

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs.  It also requires other header files to probe for
             the board type.)

        DIGITAL DSP Send:

            DIGITAL.DefineParallelSend();
            DIGITAL.ClearAllSends();
            DIGITAL.LoadSend()
            DIGITAL.StartSend()

        DIGITAL DSP Capture:

            DIGITAL.DefineParallelCapture();
            DIGITAL.ClearAllCaptures();
            DIGITAL.StartCapture();
            DIGITAL.ReadCapture ();
            DIGITAL.ReadCaptureWordCount();

   Instructions: Execute GXDSPMTDTestHUT.ut from command line.

   Connectivity issue check:
       As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
       In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
       If the connection test passes, it will continue to run rest of the HUT tests as normal.
       If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
       The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
       Always report connection issue to hardware engineering and steps taken to resolve them.
