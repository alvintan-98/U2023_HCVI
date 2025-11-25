
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. <uniqueName1>HUT.ut

   Purpose: <what does the test exercise>
   Owner: <name of current engineer responsible for this unit test>
   Created: <date the test case was first submitted>

   History:
   Date:	Name		Description of change			
   ================================================
   <date>	<login>     Modified for bug or Added test etc ...
   <date>	<login>     Modified for bug or Added test etc ...
   <date>	<login>	    Created
   // Example
   20091207	jabbate	    Added support for DIGITAL.GetVihh
   

   Supported Tester Model: Diamond, LX/MX/EX, Phoenix etc.
	Required HW: Pins[...]
	Load Board Name: description of the load board needed to run the test case (or None if no load board needed)
	Associated Adapter Board: name of adapter board object to run test case with
	Simulation Supported: <Yes/No>
		  If No, Why: <since simulation should be supported, explain why it isn't>
	NOTE: if more than one set of Required HW is supported list each under the supported tester model
   Supported Tester Model: Diamond, LX/MX/EX, Phoenix etc. (if more than one supported)

   // Example: Supported Tester Model //
   Supported Tester Model: Diamond
	Required HW: cbit_dibu  [1..64]
		     dd1096_16  [97..192]
		     dd1096_32  [1..96,193..288]
		     dps16      [65..80]
		     hdvi       [577..649]
		     multiwave  [25..28]
		     vis16      [49..64]
	Load Board Name: Dual 193 Device load board.
	Associated Adapter Board: my_lb
	Simulation Supported: No
		  If No, why: Without the device, the results cannot be simulated so this test is worthless.

   API's Tested:
         List of the API include files containing the supported API's:
	 List of the API's this unit test covers. Show parameter types and return value types. 
	 NOTE: For each API tested, list all overloaded variations and indicate if they are not all tested.
	       If a variation is not tested, indicate why. (Deprecated, Tested in EUT only etc.)
// Example
   API's Tested:
	/vobs/idrivers/digital/apps/DIGITAL.h
	                     void DIGITAL.SetTimeout()
	    DigitalMultisiteModeS DIGITAL.GetMultisiteMode ();
	                     void DIGIGAL.SetMultisiteMode (const DigitalMultisiteModeS& Mode);
	                TMResultM DIGITAL.TestPattern (const StringS& Name, const BoolS &EnableDlog = false, const TMResultM& SimulatedValue = TM_PASS);
	                TMResultM DIGITAL.TestPattern (const StringS& Name, const DigitalBurstModes& Modes, const BoolS& EnableDlog = false, const TMResultM& SimulatedValue = TM_PASS);
	                TMResultM DIGITAL.TestPattern (const PatternBurst& Burst);   // NOT TESTED: Deprecated
	                TMResultM DIGITAL.TestPattern (const PatternBurst& Burst, const IntS& IgnoreCount);   // NOT TESTED: Deprecated
	                TMResultM DIGITAL.TestPattern (const Pattern& Pattrn);   // NOT TESTED: Deprecated
	                TMResultM DIGITAL.TestPattern (const Pattern& Pattrn, const StringS& StartLabel, const IntS& IgnoreCount); // NOT TESTED: Deprecated

   Instructions: <Any additional information the user needs to run the test case besides executing ./uniqueNameHUT.ut>


2.  <uniqueName2>HUT.ut
    Repeat above infor for each HUT

AUT's
-----
1. <uniqueName1>AUT.ut

   Purpose: <what does the test exercise>
   Owner: <name of current engineer responsible for this unit test>
   Created: <date the test case was first submitted>

   History:
   Date:	Name		Description of change			
   ================================================
   <date>	<login>     Modified for bug or Added test etc ...
   <date>	<login>     Modified for bug or Added test etc ...
   <date>	<login>	    Created
   // Example
   20091207	jabbate	    Added support for DIGITAL.GetVihh


   Supported Tester: Diamond, LX/MX/EX, Phoenix etc.
	Required HW: Pins[...]

   Supported Tester Model: Diamond, LX/MX/EX, Phoenix etc.
	Required HW: Pins[...]
	Load Board Name: description of the load board needed to run the test case (or None if no load board needed)
	Associated Adapter Board: name of adapter board object to run test case with
	Simulation Supported: <Yes/No>
		  If No, Why: <since simulation should be supported, explain why it isn't>
	NOTE: if more than one set of Required HW is supported list each under the supported tester model
   Supported Tester Model: Diamond, LX/MX/EX, Phoenix etc. (if more than one supported)

   API's Tested:
         List of the API include files containing the supported API's:
	 List of the API's this unit test covers. Show parameter types and return value types. 
	 NOTE: For each API tests, list all overloaded variations and indicate if they are tested or not.
	       If a variation is not tested, indicate why.
// Example
   API's Tested:
	/vobs/idrivers/digital/apps/DIGITAL.h
	                     void DIGITAL.SetTimeout()
	    DigitalMultisiteModeS DIGITAL.GetMultisiteMode ();
	                     void DIGIGAL.SetMultisiteMode (const DigitalMultisiteModeS& Mode);
	                TMResultM DIGITAL.TestPattern (const StringS& Name, const BoolS &EnableDlog = false, const TMResultM& SimulatedValue = TM_PASS);
	                TMResultM DIGITAL.TestPattern (const StringS& Name, const DigitalBurstModes& Modes, const BoolS& EnableDlog = false, const TMResultM& SimulatedValue = TM_PASS);
	                TMResultM DIGITAL.TestPattern (const PatternBurst& Burst);   // NOT TESTED: Deprecated
	                TMResultM DIGITAL.TestPattern (const PatternBurst& Burst, const IntS& IgnoreCount);   // NOT TESTED: Deprecated
	                TMResultM DIGITAL.TestPattern (const Pattern& Pattrn);   // NOT TESTED: Deprecated
	                TMResultM DIGITAL.TestPattern (const Pattern& Pattrn, const StringS& StartLabel, const IntS& IgnoreCount); // NOT TESTED: Deprecated

   Instructions: <Any additional information the user needs to run the test case besides executing ./uniqueNameHUT.ut>   

2.  <uniqueName2>AUT.ut
    Repeat above info for each AUT

