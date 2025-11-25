MPPatternEditTestHUT.ut

   Purpose: Tests the ability of the MP digital driver to do incremental pattern edits. This test uses the 
            Same APIs that are used by PatternTool to modify the pattern. Then it executes the modified
            pattern and checks to see whether the pattern results are consistent with the edits.

   Owner:   Peter Reiter
   Created: 6/23/2014

   History:
   Date:        Name    Description of change                   
   ================================================
   06-23-2014   PAR     Initial release.

   Supported Tester Model: DMDx

        Required HW: One MP1 in any slot
                                                 
        Required Load Board Name: Tornado Loopback Adapter
        Associated Adapter Board: AdapterBoard_MP1_slot0
        Simulation Supported: Passes in Simulation, but doesn't really test anything

   APIs Tested:

        None, this test is intended for functionality that would normally be driven from
        PatternTool.

   Instructions: Execute MPPatternEditTestHUT.ut from command line.


