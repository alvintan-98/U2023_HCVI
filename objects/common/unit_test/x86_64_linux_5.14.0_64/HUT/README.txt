
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. ObjectsTestHUT.ut

   Purpose: Test core functionality that depends on having a tester running
   Owner: Sean Hunter
   Created: 20100927

   History:
   Date:	Name		Description of change			
   ================================================
   20100927 shunter     Created
   20111011 shunter     Made this work on all three tester platforms.
   20130819 shunter     Removed PatternSequence
   20160219 shunter     Simplified run instructions to mention only DMDx.
   

   Supported Tester Model: Diamond
	 Required HW: None
	 Load Board Name: None
	 Associated Adapter Board: Adapt
	 Simulation Supported: No

   API's Tested:
    /vobs/objects/include/user/TestProgram.h
                const StringS TestProg.GetLotInfo(const StringS & Field);
    /vobs/src/stgcore_licensing/licensing/client/Licensing.h
                bool TestAndCheckoutHW(std::string const & key, uint32_t count = 1);

   Instructions: Run ObjectsTestHUT.ut on DMD or DMDx tester.


