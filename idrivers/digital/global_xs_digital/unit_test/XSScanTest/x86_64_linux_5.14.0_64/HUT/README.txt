List each HUT and AUT in this directory separately in this file:

---------------------------------------------------------------------------

HUT's
-----
XSScanTestHUT.ut

   Purpose: 

   Owner: 
   Created: 

   History:
   Date:        Name    Description of change                   
   ================================================
      Updated .una file to use Standard cal


  Supported Tester Model: X-Series with FX, FX2, FXHV, or FXHV digital instruments.

        Required HW: At least 2 of any one of the four X-Series digital instruments FX1, FXHV, FXHS, or FX2

        Required Load Board Name: FVLB2
        Associated Adapter Board: Determined at runtime based on installed instruments.

        Simulation Supported: Yes, but very limited coverage. The features tested require actual hardware
        as a reference to the various tests.

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

            (Note: the unit test includes other headers because it sometimes validates correct behavior
             by reaching down into internal interfaces to obtain data such as the executed cycle count
             which is not available via user APIs.)



   Instructions: Execute XSScanTestHUT.ut from command line.

---------------------------------------------------------------------------

