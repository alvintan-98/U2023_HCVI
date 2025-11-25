
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. tmu_fxtmp_MeasureFrequencyByCountHUT.ut

   Purpose: Test the MeasureFrequencyByCount API for FX1 hardware
   Owner: Peter Reiter
   Created: 6/14/2011

   History:
   Date:	Name		Description of change			
   ================================================
   6/14/2011	preiter     Created
   4/11/2012    smardiya    Changed Supported Tester Model and Required HW fields in README.txt (SPR 136131)
   9/13/2012	tcanup      Added TriggerLocation API, test for attempt to use <TR> microInst for trigger
  11/06/2012	tcanup      Added additional test using different style pattern labels reworked pattern
  09/19/2013    hhovakim    Updated due to a change default value of "Invalid measure value" to UTL_FAIL_VALUE (SPR145651).                                
  03/03/2015    vkurkchi    Replace SetupEntryObject with UnitTestSetupObjects
  10/11/2016    preiter     Fixed adapterboard issues, fixed readme required hardware description
   

    Supported Tester Model: ca-sqa-ex1, simulator
	Required HW: MX/EX tester with with at least 2 digital boards (FX, FX2, FXHV)
	Load Board Name: Don't Care
	Associated Adapter Board: Site2
	Simulation Supported: Yes

   API's Tested:
     	/vobs/idrivers/tmu/tmu.h
		- TMU.MeasureFrequencyByCount (Pins, PulseCount, Expected, Result, SimulatedValue);
		- TMU.MeasureFrequencyByCount (Pins, Name, ExecMode, PulseCount, Expected, 
			TriggerMode, Result, SimulatedValue);
		- TMU.MeasureFrequencyByCount (Pins, Pattern, StartLabel, ExecMode, PulseCount, 
			Expected, TriggerMode, Result, SimulatedValue);	
		- TMU.MeasureFrequencyByCount (Pins, Pattern, StartLabel, ExecMode, PulseCount, 
			Expected, TriggerLocation, Result, SimulatedValue);	

Instructions: Execute tmu_fxtmp_MeasureFrequencyByCountHUT.ut from command line.









