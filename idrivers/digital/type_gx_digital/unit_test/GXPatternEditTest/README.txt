GXPatternEditTestHUT.ut

   Purpose: Tests the ability of the GX digital driver to do incremental pattern edits. This test uses the 
            Same APIs that are used by PatternTool to modify the pattern. Then it executes the modified
            pattern and checks to see whether the pattern results are consistent with the edits.

   Owner:   Gary Tellgren
   Created: 8/25/2014

   History:
   Date:        Name    Description of change                   
   ================================================
   08-25-2014   GLT     Initial release.
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   01-21-2016   Niraj   Added CheckConnectionResistance testing as part of TEST(GXSystemCheckTest).

   Supported Tester Model: DMDx

        Required HW: One GX in any slot
                                                 
        Required Load Board Name: Stinger Odd/Even Loopback Adapter
        Associated Adapter Board: AutoConfig_SlotNSeg1Site1_16_Slot0
        Simulation Supported: Passes in Simulation but just executes Edit Apis and Translation, the
                              test results for TestPattern is meaningless in simulate mode.

   APIs Tested:

        None, this test is intended for functionality that would normally be driven from
        PatternTool.

   Instructions: Execute GXPatternEditTestHUT.ut from command line.

   Connectivity issue check:
       As this HUT is relying on Odd/Even finger board installed on the GX1 instrument, it's exposed to random connectivity issue seen with micro-spring connectors.
       In order to make it easy to detect the connectivity issue when new load board is installed, this HUT has been updated with connection resistance test as first system level test.
       If the connection test passes, it will continue to run rest of the HUT tests as normal.
       If the connection test fails, it will report the failing pins and skip rest of the HUT tests (as they more than likely will fail).
       The user running this HUT should reseat the load board, clean the load board connection (if required) and if connectivity problem persist, ask for hardware engineering support to resolve it.
       Always report connection issue to hardware engineering and steps taken to resolve them.
