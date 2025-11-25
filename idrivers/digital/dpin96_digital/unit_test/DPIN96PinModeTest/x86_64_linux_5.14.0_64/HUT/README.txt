List each HUT and AUT in this directory separately in this file:

HUT's
-----
DPIN96PinModeTestHUT.ut

   Purpose: Tests pinmode driver implementations for Diamond instruments.

   Owner: Frank D. Nguyen
   Created: Aug. 24th, 2012

   History:
   Date:        Name    Description of change                   
   ================================================
   Aug 24 2012 gshakoby      Initial release.
   Jun 21 2013 jimosley      Converted test to Unison Digital format.
   Jul 11 2013 jimosley      Added Dynamic Pattern Tests for DIGITAL_DRV_MODE_ON
   Oct 15 2013 jhanson       Fixed HUT to not fail checking SetupEntryObject and to copy the options file to the directory.

   Supported Tester Model: Diamond or DMDx with DPIN96-16M,DPIN96-32M or DPIN96-64M  instruments

        Required HW: First two DPIN96 in any 2 slots.   Site 1: pins 0-31.  Site 2: pins 96-127.
                                                 OR
                     Second two DPIN96 in any 2 slots.  Site 1: pins 192-223.  Site 2: pins 288-319.

        Required Load Board Name: DMD: Odd-Even shorted loadboard on first two slots containing DPIN96's
                                                 OR
                                  Odd-Even shorted loadboard on second two slots containing DPIN96's

                                  DMDx: "ODD_EVEN_Fixture"

        Associated Adapter Board: Site2_Slot01 or Site2_Slot23
        Simulation Supported: No

   APIs Tested:  
	DIGITAL.Connect
	DIGITAL.GetCompareMode
	DIGITAL.GetDriveMode
	DIGITAL.GetLoadMode
	DIGITAL.GetLoadMode
	DIGITAL.TestPattern(StringS
	DLOG.Functional

   Instructions: Execute DPIN96PinModeTestHUT.ut from command line.  All tests should PASS!

