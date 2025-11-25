
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. dmm34461aHUT.ut

   Purpose: Test apps and diag DMM APIs using the 34461A meter.
   Owner:   Adel Sawaya
   Created: 2016-03-22

   History:
   Date:      Name       Description of change
   ================================================
	 2016-03-22 ASawaya     Created.
	 2018-09-10 ASawaya     Added support for DxV.

   Supported Tester: DxV, DiamondX, Diamond, Xseries
   Required HW for DxV:      1 VTREF,  34461A meter on USB port 0, 5-wire DMDx meter cable (174-7392-xx)
   Required HW for DiamondX: 1 THCTL,  34461A meter on USB port 0 or GPIB addr 22, 5-wire DMDx meter cable (174-7392-xx)
   Required HW for Diamond:  1 DPIN96 (DP80), 34461A meter on USB port 0 or GPIB addr 22, 4-wire DMD meter cable (174-7059-xx)
   Required HW for Xseries:  1 HCOVI (HCOVI9), 34461A meter on GPIB addr 22, 6-wire Xseries meter cable (refer to drawing 820-0025-xx for proper cable number)

   Required Load Board:  None
   Associated Adapter Board(s): using Diag auto-generated adapterboard.

   API's Tested:
		 TODO -- This list to be updated by Davit Shahnazaryan.

		 Both apps and diag APIs are tested.  This HUT is unusual in that it runs
		 in diag (UDS) mode, in order to test the diag meter API's.

   Instructions:
		 Make sure the 34461A meter is connected to the tester as described above
		 under "required hardware." Make sure the meter is set for "rear
		 terminals." 
		 For GPIB:
		   -> Set meter to GPIB address 22
			 -> Set "interface" to GPIB
			 -> Connect GPIB cable from meter to CPU.
		 For USB:
			 -> Set "interface" to USB
			 -> Connect USB cable from meter to CPU port.
		 See the Agilent 34461A user manual for instructions on chaning the front
		 panel settings.

		 Remove the loadboard, if present.
     Run dmm34461aHUT.ut on the tester.
     There should be no error messages. All tests must pass.


AUT's
-----
None
