List each HUT and AUT in this directory separately in this file:

---------------------------------------------------------------------------

HUT's
-----
XSPatternLoadTestHUT.ut

   Purpose: Verify the pattern vector data, micro-instructions, period timesets are loaded 
            corrently for DPM only, CPM only, CPM/DPM  patterns etc. Also verify the CPM
            pattern overlay is working correctly.

   Owner: Gary Tellgren
   Created: June 16, 2015

   History:
   Date:        Name    Description of change                   
   ================================================
   Jun 16, 2011 GLT      Initial release.

   Supported Tester Model: X-Series with FX, FX2, FXHV, or FXHV digital instruments.

        Required HW: At least 2 of any one of the four X-Series digital instruments FX1, FXHV, FXHS, or FX2

        Required Load Board Name: FVLB2
        Associated Adapter Board: FVLB2_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0064_Site4_FXn_0096

        Simulation Supported: Yes, but very limited coverage. The features tested require actual hardware
	                      as a reference to the various tests.
   APIs Tested:

        The tests in this unit-test are mainly focused on verifying that the pattern is loaded
        corretly. The tests are not necessarily for specific UTL API. 

   Instructions: Execute XSPatternLoadTestHUT.ut from command line.
