List each HUT and AUT in this directory separately in this file:

HUT's
-----
 GXDSPTestHUT.ut

   Purpose: Tests the UTL API driver implementations for DiamondX that are listed in the DSP Send
            and DSP Capture sections of the Digital Syntax Reference.  These are implemented in files
            gx_digital_dsp_send.cpp and gx_digital_dsp_capt.cpp from /vobs/idrivers/digital/type_gx_digital folder  
            and files located in /vobs/idrivers/support_lib/gx_digital/dsp_support folder

   Owner: Anatoly Yurtsev
   Created: June 17, 2014

   History:
   Date:        Name        Description of change                   
   ==================================================
   Jun 17, 2014 ayurstev    Created
   Jun 23, 2014 ayurstev    Added notes
   Sep 10, 2014 ayurstev    Edit
   Oct 22, 2014 ayurtsev    Added test for SPR:155329
   Feb 02, 2015 ayurtsev    Added coverage for DIGITAL.ReadCapture (Name, Offset, NumWords, Data, SimulatedValue);
   Feb 31, 2015 ayurtsev    Added test for SPR:158899 
   Nov  6, 2015 ayurtsev    Added Negative online test
   Jan 26, 2016 Niraj       Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).
   Jan 26, 2017 ayurtsev    Added test for SPR:158629 - LoadSend with offset; Refactored.
   Jul  6, 2017 ayurtsev    SPR:167798: new STGPAT version. Changed s2pat51.uno, GXDSPTestLIB.err, GXDSPTestLIB.cpp files.     

   Supported Tester Model: DMDx with GX1 instruments

        Required HW: One GX1 instrument in any slot

        Required Load Board Name: Odd/Even LoadBoard for installed GX1
        Associated Adapter Board:
        Simulation Supported: Yes. 

   Instructions: Execute GXDSPTestHUT.ut from command line.

   Connectivity issue check:
       As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
       In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
       If the connection test passes, it will continue to run rest of the HUT tests as normal.
       If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
       The user running this HUT should reset the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
       Always report connection issue to hardware engineering and steps taken to resolve them.

