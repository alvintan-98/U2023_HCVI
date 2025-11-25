List each HUT and AUT in this directory separately in this file:

HUT's
-----
MP1FixtureCalTestHUT.ut

   Purpose: Tests the Fixture Cal API driver implementations for MPT on DMDx .
   These are implemented in the file digital.cpp and mp_digital.cpp  .
   The HUT does TDR measurements twice, both times with no loadboard
   installed, and therefore expects the measured trace lengths to be close to
   zero.

   Owner: Adel Sawaya
   Created: Aug 20, 2013

   History:
   Date:        Name      Description of change                   
   ================================================
   Apr 25, 2018 bwhite    Removed diff negative pins from pin list.
   Apr 14, 2015 KG        Updated .una file to use Standard cal
   Aug 20, 2013 asawaya   Initial release.

   Supported Tester Model: DMDx

        Required HW:   One MPT instrument.

        Required Load Board Name: NONE
        Associated Adapter Board: NONE 
        Simulation Supported: Yes

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        DIGITAL.CalibrateFixture (const PinML& Pins, const StringS& FileName, const BoolS& LoadFromFile)      
           

   Instructions: Execute MP1FixtureCalTestHUT.ut from command line and verify no error messages.


