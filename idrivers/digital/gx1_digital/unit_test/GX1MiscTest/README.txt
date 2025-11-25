List each HUT and AUT in this directory separately in this file:

HUT's
-----
GX1MiscTestHUT.ut

	Purpose: Tests the DIGITAL generic driver API implementations for Stinger.
	These are implemented in the files gx1_digital_connect.cpp, gx1_digital_levels.cpp, 
	gx_digital_pin_modes.cpp, gx1_digtial_pin_states.cpp


   Owner: Karen Sahakyan
   Created: May 4, 2014

   History:
   Date:        Name          Description of change       
   ================================================
   May  4 2014 Karen Sahakyan      Initial release.
   Aug 17 2016 Tom Lamson          Updated .una file to use Standard cal
   Jul 23 2021 Tom Lamson          Add TEST(SYSConnectDisconnect) requires DMM

   Supported Tester Model: DiamondX with GX1 instrument.

        Required HW: GX1 board and a DMM (DMM34401A,DMM3458A,DMM34461A)

        Required Load Board Name: None
        Associated Adapter Board: my_bd
        Simulation Supported: Yes

   APIs Tested:

        Include Files for API's listed below:
            /vobs/idrivers/digital/diag/DIGITAL.h


     Pin Modes
       DIGITAL.SetDriveMode
       DIGITAL.GetDriveMode
       DIGITAL.SetCompareMode
       DIGITAL.GetLoadMode
       DIGITAL.SetLoadMode
       DIGITAL.GetCompareMode
     Levels
       DIGITAL.SetVih
       DIGITAL.GetVih
       DIGITAL.SetVil
       DIGITAL.GetVil
       DIGITAL.SetVihVil
       DIGITAL.SetVoh
       DIGITAL.GetVoh
       DIGITAL.SetVol
       DIGITAL.GetVol
       DIGITAL.SetVohVol
       DIGITAL.SetVref
       DIGITAL.GetVref
       DIGITAL.SetRlv
       DIGITAL.GetRlv
     Pin States
       DIGITAL.SetDriveState
       DIGITAL.GetDriveState
       DIGITAL.ReadCompareState
       DIGITAL.TestCompareState
       DIGITAL.TestCompareStateSequential
     Connect
       DIGITAL.Connect
       DIGITAL.Disconnect
       DIGITAL.GetConnectState
     Miscellaneous
       DIGITAL.Initialize

   Instructions:  Execute 
       GX1MiscTestHUT.ut
   from the command line.
     There should be no error messages. All tests must pass.

AUT's
-----
None
