List each HUT and AUT in this directory separately in this file:

HUT's
-----
 DMDMiscTestHUT.ut

   Purpose: Tests miscellaneous features of digital driver

   Owner: all 
   Created: Sep 22, 2010

   History:
   Date:        Name    Description of change                   
   ================================================
   Nov 05, 2015 HFZ    Added test for ModifyRepeatCounter and ModifyLoopCounter on vectors using dsp send and capture (SPR 160130)
   Apr 14, 2015 KG     Updated .una file to use Standard cal
   Jan 26  2015  GLT   Modifeid to use UnitTestSetupObjects instead of SetupEntryObjects.
   Jun 03  2014 GLT    Changed P31 to a NULL pin to catch load problems with patterns that have NULL pins.
   Sep 24  2013 GLT    Modified to add a test for loading and running with NULL pins.
   Jul 22  2013 TDL    Fixed WaveformTable bug.
   Jul 09  2013 TDL    Translated for UDIG.
   Mar 21  2013 TDC    Deprecated ModifyVectors -- test removed
   Feb 15  2013 LRS    Resolved issues from merging UTL into U4.1.X.
   Jan 18  2013 LRS    Negative test added to exercise the check for a new alias character.
   Dec 13  2012 GLT    Update to add test for DefaultVector (was in DMD not in DMDx), also added test for
                       CaptureFails to check for correct pins with some pins inputs, and some outputs.
   Oct  4  2012 LRS    Add tests to exercise the use of the Default Vector
   Sep 26  2012 TDL    Revised DMDMiscTestLIB.cpp to execute in EUT. No change to HUT functionality.
   Jul 10  2012 LRS    Updated to add tests for testing thread corner cases for multiple load issues.
   Nov 21  2011 GLT    Updated to add tests for new ModifyRepeatCounter, ModifyLoopCounter APIs
   Jun 23, 2011 CJ     Added check for new BurstName field in
                       DigitalPatternInfoStruct
   Oct 27, 2010 CJ     Fixed err file due to a bad merge
   Oct 21, 2010 CJ     Add tests for Set/GetTimeout(), updated err file to catch invalid timeout errors
   Oct  7, 2010 CJ     Changed API Burst and Patter parameter type to StringS to conform with new API format
   Sep   , 2010 TB     Initial release.

   Supported Tester Model: Diamond with DPIN96-16M or DPIN96-32M instruments

        Required HW: One DPIN96 in slot 0.  Site 1: pins 0-31.  Site 2: pins 32-63.
                                                 OR
                     One DPIN96 in slot 1.  Site 1: pins 96-127.  Site 2: pins 128-159.

        Required Load Board Name: Odd-Even shorted loadboard on slot 0
        Associated Adapter Board: Site2_Slot0 or Site2_Slot1
        Simulation Supported: no.

         The default is to use slot0, which will contain a 32M board on many available testers.

   APIs Tested:
	DIGITAL.ModifyRepeatCounter(Label, CounterValue);
	DIGITAL.ModifyLoopCounter(Label, CounterValue);
	
