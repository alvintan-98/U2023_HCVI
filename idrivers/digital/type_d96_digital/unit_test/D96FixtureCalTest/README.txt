List each HUT and AUT in this directory separately in this file:

HUT's
-----
FixtureCalTestHUT.ut

   Purpose: Tests the Fixture Cal API driver implementations for D96 on DMD and DMDx .
     These are implemented in the file digital.cpp, D96_digital.cpp.

   Owner: Adel Sawaya
   Created: Aug 20, 2013

   History:
   Date:        Name    Description of change                   
   ================================================
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   Aug 20, 2013 asawaya      Initial release.

   Supported Tester Model: DMD and DMDx

        Required HW: one DPIN96-32M or -64M instruments
		  
        Required Load Board Name: NONE
        Associated Adapter Board: NONE
        Simulation Supported: Yes

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        DIGITAL.CalibrateFixture (const PinML& Pins, const StringS& FileName, const BoolS& LoadFromFile)      
           

   Instructions: Execute D96FixtureCalTestHUT.ut from command line and verify no error messages.


