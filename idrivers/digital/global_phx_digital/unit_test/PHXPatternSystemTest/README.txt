List each HUT and AUT in this directory separately in this file:

---------------------------------------------------------------------------

HUT's
-----
PHXPatternSystemTestHUT.ut

   Purpose: Test the pattern system working together.  The strategy is to use the interfaces in:
   /vobs/objects/object_access/pattern/Pattern.cpp to modify loaded patterns with random changes, then validate the
   results of running the modified pattern.

   History:
   Date:        Name    Description of change                   
   ================================================
   Jan 26  2015  GLT   Modifeid to use UnitTestSetupObjects instead of SetupEntryObjects.
   Aug 28  2013 GLT     Fixed the problem with the second run and re-enabled the looping on the change vectors. 
   Aug 15, 2013 Hong S  The testcase is converted from XSPatternSystemTest. As of today, there is issue with second run. I wil file spr for it. 

   Supported Tester Model: DMDx with two DPIN96 instruments.

        Required HW: For Site 1 : TCH   0 to TCH  31
                              2 : TCH  32 to TCH  63
                              3 : TCH  64 to TCH  95
                              4 : TCH  96 to TCH 127
                              5 : TCH 128 to TCH 159
                              6 : TCH 160 to TCH 191
        Required Load Board Name:two ODD/EVEN load boards. 
        Associated Adapter Board: odd_even__6sites
        Simulation Supported: Yes

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h
	    
	DIGITAL.TestPattern(PatName)
	DIGITAL.ReadCounter(PinML, counterType, IntM1D, simulatedFailsCount)
	DIGITAL.ReadCounter(PinM, counterType, IntM, simulatedFailsCount)
	DIGITAL.GetPatternInfo()

	non-UTL APIs
	Pattern::GetPatternPins()
	Pattern::GetNumberOfVectors()
	Pattern::GetVectorString(vec) 
	Pattern::ChangeVectorString(vec)
	Pattern::GetMicroInstruction(vec)

   Instructions: Execute PHXTestPatternSystemHUT.ut from command line.
   Requires odd even loadboard

---------------------------------------------------------------------------

