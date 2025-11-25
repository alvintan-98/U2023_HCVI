List each HUT and AUT in this directory separately in this file:

HUT's
-----
PHXMiscTestHUT.ut

   Purpose: Tests miscellaneous features of digital driver

   Owner: all 
   Created: Sep 22, 2010

   History:
   Date:        Name    Description of change                   
   ================================================
   Mar 16  2030 GLT    Added test to check the IC_SCOP_TP1 value which is set based on local_options.cfg/options.cfg.
   Nov 05, 2015 HFZ    Added test for ModifyRepeatCounter and ModifyLoopCounter on vectors using dsp send and capture (SPR 160130)
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   Jan 26  2015  GLT   Modifeid to use UnitTestSetupObjects instead of SetupEntryObjects.
   Jun 03  2014 GLT    Changed P31 to a NULL pin to catch load problems with patterns that have NULL pins.
   Sep 24  2013 GLT    Modified to add a test for loading and running with NULL pins.
   Jul 22  2013 TDL    Fixed WaveformTable bug.
   Jul 09  2013 TDL    Translated for UDIG.
   Mar 21  2013 TDC    Deprecated ModifyVectors -- test removed
   Dec 13  2012 GLT    Update to add test for DefaultVector (was in DMD not in DMDx), also added test for
                       CaptureFails to check for correct pins with some pins inputs, and some outputs.
   Nov 21  2011 GLT    Updated to add tests for new ModifyRepeatCounters, ModifyLoopCounters APIs
   Sep 26  2012 TDL    Updated Supported tester, Required HW, and adapter board.
                       Revised PHXMiscTestLIB.cpp to execute in EUT. No change to HUT functionality.
   Jul 11  2012 LRS    Updated to add tests for testing thread corner cases for multiple load issues.
   Aug 30, 2011 B.White   Submit test for SQA Approval.
   Jun 23, 2011 CJ     Added check for new BurstName field in
                       DigitalPatternInfoStruct
   Oct 27, 2010 CJ     Fixed err file due to a bad merge
   Oct 21, 2010 CJ     Add tests for Set/GetTimeout(), updated err file to catch invalid timeout errors
   Oct  7, 2010 CJ     Changed API Burst and Patter parameter type to StringS to conform with new API format
   Sep   , 2010 TB     Initial release.

   Supported Tester Model: Diamondx with at least one DPIN96-32M instrument.
   Required Load Board Name: Odd-Even loadboard on the first DPIN96.
   Associated Adapter Board: Site2_SlotN
   Simulation Supported: no.

   APIs Tested:
	DIGITAL.ModifyRepeatCounter(Label, CounterValue);
	DIGITAL.ModifyLoopCounter(Label, CounterValue);



