List each HUT and AUT in this directory separately in this file:

HUT's
-----
DMDSearchTestHUT.ut

   Purpose: Tests the UTL API driver implementations for Diamond that are listed in the Search section
            of the Digital Syntax Reference.

   Owner: Tom Lamson
   Created: June 28, 2010

   History:
   Date:        Name    Description of change                   
   ================================================
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   Nov 04, 2014 TL      Replace SetupEntryObject with UnitTestSetupObjects.
                        Update owner and required HW.
   Jun 19, 2013 CJ      Update for UDIG platform.
   Jun 19, 2013 CJ      Update for UDIG platform.
   Jun 28, 2010 BT      Initial release.
   Sep 09, 2010 FDN     Added digital pin connection before PatternBurst.
   Apr 26, 2011 BT      Corrected the interpretation of the Value parameter to ExecuteSearchStep(),
                        which required a corresponding change to the values used by this unit test.
   May 22, 2012 TDC     Renamed

   Supported Tester Model: Diamond with DPIN96-16M or DPIN96-32M instruments

        Required HW: Two DPIN96s in any slot.
        Required Load Board Name: None
        Associated Adapter Board: Site2_Slot0 or Site2_Slot2
        Simulation Supported: Yes

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        DIGITAL SEARCH:
            DIGITAL.SetupSearch(Pins, Parameter, Minimum, Maximum)
            DIGITAL.SetupSearch(Pins, Parameter, Minimum, Maximum, BurstName)
            DIGITAL.ExecuteSearchStep(BurstName, Value)
            DIGITAL.ExecuteSearch(Pins, AxisObject, BurstName, Algorithm)
            DIGITAL.ReadSearchResult(Result, SimulatedValue)
            DIGITAL.ReadSearchAllPass(Result, SimulatedValue)
            DIGITAL.ReadSearchLastPass(Result, SimulatedValue)

   Instructions: Execute DMD_TestSearchHUT.ut from command line.


