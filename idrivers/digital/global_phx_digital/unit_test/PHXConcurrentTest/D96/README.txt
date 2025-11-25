List each HUT and AUT in this directory separately in this file:

HUT's
-----
PHXConcurrentTestHUT

   Purpose: 

   Owner: Niraj Ringwalla
   Created: Apr 30, 2012

   History:
   Date:        Name    Description of change                   
   ================================================
   Jun  4, 2015 HS      Updated the cycle count for stopOnFail test since the feature was removed.
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   Sep 17, 2013 KG      modified .una to add NameSpace for PatternSetup objects.
   Aug 26, 2013 KG      Ported to UDIG
   Jul 31, 2012 KK      Removed deprecated Marker API calls
   May 22, 2012 TDC     Renamed test
   Apr 30, 2012 NR      Initial release.

   Supported Tester Model: Phoenix with at least two  DPIN96-32M instruments

        Required HW: One VIS16 instrument and two DPIN96-32M instruments. 
		     Test uses first two DPIN96-32M on the tester.

        Required Load Board Name: two odd-even finger boards for DPIN96-32M instruments 
        Associated Adapter Board: EvenOddShorted__SecA_SecB_SecC_SecD_SecE
        Simulation Supported: Yes, but not all features can be tested in simulation because some tests rely
                              on specific per-cycle and per-pin failures that are only generated on hardware.
                              Only tests that apply to simulation are run in simulation mode.

	Tested APIs:

   Instructions: Execute PHXConcurrentTestHUT.ut from command line.



