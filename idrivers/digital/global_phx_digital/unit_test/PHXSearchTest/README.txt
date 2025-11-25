List each HUT and AUT in this directory separately in this file:

HUT's
-----
6. PHXSearchTestHUT.ut

   Purpose: Tests the UTL API driver implementations for Diamond that are listed in the Search section
            of the Digital Syntax Reference.

   Owner: Tom Lamson
   Created: June 28, 2010

   History:
   Date:        Name    Description of change                   
   ================================================
   Jun 28, 2010 BT      Initial release.
   Sep 09, 2010 FDN     Added digital pin connection before PatternBurst.
   Jun 30, 2011 B.White Add this test to the Phoenix HUT set.
   Aug 30, 2011 B.White Re-submit test for SQA Approval.
   May 22, 2012 T.Canup Renamed test
   Jun 19, 2013 C.Jones Update for UDIG platform
   Nov 09, 2014 TL      Replace SetupEntryObject with UnitTestSetupObjects.
                        Change Owner and update required hardware
   Apr 14, 2015 KG      Updated .una file to use Standard cal

   Supported Tester Model: Diamond with DPIN96-16M or DPIN96-32M instruments

        Required HW: One DPIN96 in any slot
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

   Instructions: Execute PHX_TestSearchHUT.ut from command line.


