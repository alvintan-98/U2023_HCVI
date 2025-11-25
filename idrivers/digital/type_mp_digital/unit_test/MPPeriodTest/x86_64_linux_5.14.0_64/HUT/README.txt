List each HUT and AUT in this directory separately in this file:

HUT's
-----
MPPeriodTestHUT.ut

	 Purpose: Tests the Diag generic driver SetPeriod API implementation for
	 Tornado.

   Owner: Ben White
   Created: Dec 3, 2012

   History:
   Date:        Name    Description of change                   
   ================================================
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   Dec  3 2012 B. White      Initial release.

   Supported Tester Model: DiamondX with MP1 board in slot any slot.

        Required HW: MP1 board in any slot.

        Required Load Board Name: None
        Associated Adapter Board: DIAG_AUTOGEN_ADAPTERBOARD
        Simulation Supported: Yes

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/diag/DIGITAL.h

        DIGITAL PERIOD:

                DIGITAL.SetPeriod();


   Instructions:  Execute
       ut_sequencer MPPeriodTestHUT.ut
   from the command line.

	 The HUT uses an independent on-board 100 MHz counter to measure the
	 programmed DDS period.

