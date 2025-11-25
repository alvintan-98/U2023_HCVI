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

   Supported Tester Model: DMDx

        Required HW: One GX in any slot
                                                 
        Required Load Board Name: Stinger Loopback Adapter
        Associated Adapter Board: AutoConfig_SlotNSeg1Site1_16_Slot0
        Simulation Supported: Passes in Simulation but just executes Edit Apis and Translation, the
                              test results for TestPattern is meaningless in simulate mode.

   APIs Tested:

        None, this test is intended for functionality that would normally be driven from
        PatternTool.

   Instructions: Execute GXPatternEditTestHUT.ut from command line.


