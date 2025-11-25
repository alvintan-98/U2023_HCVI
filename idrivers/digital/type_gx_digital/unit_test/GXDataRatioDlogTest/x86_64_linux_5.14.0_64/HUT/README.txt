List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. GXDataRatioDlogHUT.ut

   Purpose: Tests patterns which use DataRatio > 1. These patterns are tested for functional pass/fail and 
            the datalog records are verified for passing and failing patterns. Currently the test contains
            patterns with DataRatio = 3, and DataRatio = 8.

   Owner:   Gary Tellgren
   Created: August 23, 2017

   History:
   Date:        Name    Description of change                   
   ================================================
   08-23-2017   GLT     Initial release.

   Supported Tester Model:   DiamondX with GX instruments

   Required HW:              Single GX1 instrument
                                                 
   Required Load Board Name: Stinger Odd/Even Loopback Adapter

   Associated Adapter Board: 

   Simulation Supported:     Yes, but not all features can be tested in simulation because some tests rely
                             on specific per-cycle and per-pin failures that are only generated on hardware.
                             Only tests that apply to simulation are run in simulation mode.
   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs.  It also requires other header files to probe for
             the board type.)

        DIGITAL BURST CONTROL:
            DIGITAL.GetNumPatternInfoRecs();
            DIGITAL.GetPatternInfo();
            DIGITAL.GetPatternPinInfo();
            DIGITAL.TestPattern();

        DIGITAL FAIL LOG:

            DIGITAL.CaptureFailCycles(Pins, Burst, MaxExecs, PackMode, StartCycle, MaxFailCycles)
            DIGITAL.CaptureAllCycles(Pins, Burst, MaxExecs, PackMode, StartCycle, MaxCycles)

        DATALOGGING:

            DIGITAL.TestPattern(StringS Name, DigitalBurstModes Modes, BoolS EnableDlog, TMResultM SimResult)
                where Modes tested are DIGITAL_COLLECT_PATTERN, DIGITAL_COLLECT_PIN_FAILS, and DIGITAL_COLLECT_ALL_PINS

   Instructions: Execute GXDataRatioDlogHUT.ut from command line.

   Connectivity issue check:
       As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
       In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
       If the connection test passes, it will continue to run rest of the HUT tests as normal.
       If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
       The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
       Always report connection issue to hardware engineering and steps taken to resolve them.

   Pattern Descriptions:

       DIGPatDR3.uno           Passing DataRatio 3 pattern with 3296 user vectors (9888 tester vectors).
       DIGPatDR3Fail.uno       Failing DataRatio 3 pattern with 3296 user vectors (9888 tester vectors).
       DIGPatDR8.uno           Passing DataRatio 8 pattern with 1259 user vectors (10072 tester vectors)
       DIGPatDR8Fail.uno       Failing DataRatio 8 pattern with 1259 user vectors (10072 tester vectors)
       SystemCheckPat.uno      Pattern used for connectivity test.
