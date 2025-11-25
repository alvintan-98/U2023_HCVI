
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. ObjectsTestHUT.ut

   Purpose: Test core functionality that depends on having a simulator or tester running
   Owner: Sean Hunter
   Created: 20100927

   History:
   Date:	Name		Description of change			
   ================================================
   20100927 shunter     Created
   

   Supported Tester Model: Diamond
	Required HW: None
	Load Board Name: None
	Associated Adapter Board: Adapt
	Simulation Supported: Yes

   API's Tested:
    /vobs/objects/include/user/TestProgram.h
                const StringS TestProg.GetLotInfo(const StringS & Field);

   Instructions: Run ObjectsTestHUT.ut on DMD simulator or tester.


