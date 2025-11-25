GX1D96MixDigitalTestHUT.ut
SharedDatalogTestHUT.ut

   Purpose: Tests Diamondx mixed digital instrumentation using D96 and GX1 instruments.
            Some patterns have pins in 1) D96 only 2) GX1 only 3) both D96 and GX1 (both running at DataRatio=1).

   Owner:   Kalai Karuppaiyan (based on MPD96MixDigitalBurstTest developed by Niraj Rangwala)
   Created: 07-03-2014

   History:
   Date:        Name              Description of change                   
   ==========================================================================
   07-03-2014   Kalai Karuppaiyan Initial release.
   06-04-2015   Denise Nguyen     Create share multisite segment datalog HUT
   01-21-2016   Niraj             Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).
   02-26-2016   Henk Zantman      Updated DSP Send patterns to use the SendPipeline macro vs. hardcoded RPT values

   Supported Tester         : DiamondX with single D96 (32M) and single GX1 instrument
   Required Hardware        : 1 GX1 in any slot and 1 D96 (32M) in any slot.
   Required Load Board Name : GX1 Odd/Even loopback adapter on first GX1 board and D96 Odd/Even loopback adapter on first D96 board
   Associated Adapter Board : AutoConfigMixDigitalAB
   Simulation Supported     : Yes.

   Instructions: 
        Install the required GX1 loopback on first GX1 instrument and D96 Odd-Even finger board on first D96 (32M) instrument.
        Execute MPD96MixDigitalTestHUT.ut from command line.
        Execute SharedDatalogHUT.ut from command line.
        If loading from OperatorTool (or for simulator testing), pre-compile the pattern by executing $ upc -c *.una
        For simulator testing, make sure there is atleast one GX1 and DPIN96 (32M) instrument in the sim.

   Connectivity issue check:
       As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
       In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
       If the connection test passes, it will continue to run rest of the HUT tests as normal.
       If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
       The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
       Always report connection issue to hardware engineering and steps taken to resolve them.
