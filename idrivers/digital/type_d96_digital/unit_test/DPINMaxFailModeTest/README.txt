List each HUT and AUT in this directory separately in this file:

HUT's
-----
DPIN96MaxFailModeTestHUT.ut

   Purpose: Tests pinmode driver implementations for Diamond instruments.

   Owner: D Nguyen
   Created: 05/28/2020 

   History:
   Date:        Name    Description of change                   
   ================================================
   May 28 2020  DN      Initial release.
   Aug  4 2020  JEP     Updated LoadboardCheck Test to accurately group code to execute if DMDx

   Supported Tester Model: DMD and DMDx with DPIN96  instruments

        Required HW: First one DPIN96 in any slots.  
        Loadboard  : single OddEven lb
        Associated Adapter Board: DPINAdapterboard 
        Simulation Supported: No

   Instructions: Execute DPIN96MaxFailModeTestHUT.ut from command line.  All tests should PASS!


