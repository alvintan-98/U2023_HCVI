List each HUT and AUT in this directory separately in this file:

HUT's
-----
FixtureCalTestHUT.ut

   Purpose: Tests the Fixture Cal API driver implementations for GX1 on DMDx .
     These are implemented in the file digital.cpp, gx_digital_misc.cpp.

   Owner: Adel Sawaya
   Created: Dec 1, 2014

   History:
   Date:        Name    Description of change                   
   ================================================
   Dec 1, 2014 asawaya      Initial release.

   Supported Tester Model: DMDx

        Required HW: one GX1 instruments
		  
        Required Load Board Name: NONE
        Associated Adapter Board: NONE
        Simulation Supported: Yes

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        DIGITAL.CalibrateFixture (const PinML& Pins, const StringS& FileName, const BoolS& LoadFromFile)      
           

   Instructions: Execute GX1FixtureCalTestHUT.ut from command line and verify no error messages.


