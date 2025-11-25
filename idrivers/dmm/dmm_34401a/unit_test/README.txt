
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. dmm34401aHUT.ut

   Purpose: Test apps and diag DMM APIs using the 34401A meter.
   Owner:   Ben White
   Created: 2013-08-22

   History:
   Date:      Name       Description of change
   ================================================
	 2014-01-22 dlam       Add tested APIs list.
	 2013-08-22 bwhite     Created.

   Supported Tester: DiamondX, Diamond, Xseries
   Required HW for DiamondX: 1 THCTL,  34401A meter on RS232 port 0 or GPIB addr 22, 5-wire DMDx meter cable (174-7392-xx)
   Required HW for Diamond:  1 DPIN96 (DP80), 34401A meter on RS232 port 0 or GPIB addr 22, 4-wire DMD meter cable (174-7059-xx)
   Required HW for Xseries:  1 HCOVI (HCOVI9), 34401A meter on GPIB addr 22, 6-wire Xseries meter cable (refer to drawing 820-0025-xx for proper cable number)

   Required Load Board:  None
   Associated Adapter Board(s): using Diag auto-generated adapterboard.

   API's Tested:
     DMM.Initialize
     DMM.GetMeasureRange
     DMM.GetMeasureResolution
     DMM.GetConnectState
     DMM.GetPowerFrequency
     DMM.GetPowerLevel
     DMM.SetMeasureSamples
     DMM.GetMeasureSamples
     DMM.SetMeasureMode
     DMM.GetMeasureMode
     DMM.Measure
     DMMDIAG.SetMeasureRange
     DMMDIAG.SetMeasureResolution
     DMMDIAG.SetMeasureRate
     DMMDIAG.SetAutoZero
     DMMDIAG.SetInputImpedance
     DMMDIAG.GetInputImpedance
     DMMDIAG.SetVoltageConfig
     DMMDIAG.SetResistanceConfig
     DMMDIAG.UsingRearTerminals
     DMMDIAG.setNPLC
     DMMDIAG.getNPLC
     DMMDIAG.GetSerialNum
     DMMDIAG.GetConnectState
     DMMDIAG.DisplayOff
     DMMDIAG.Measure
     SYS.Connect
     SYS.Disconnect
     SYS.DisconnectAll
     SYS.GetConnectState

		 Both apps and diag APIs are tested.  This HUT is unusual in that it runs
		 in diag (UDS) mode, in order to test the diag meter API's.

   Instructions:
		 Make sure the 34401A meter is connected to the tester as described above
		 under "required hardware." Make sure the meter is set for "rear
		 terminals." 
		 For GPIB:
		   -> Set meter to GPIB address 22
			 -> Set "interface" to GPIB
			 -> Connect GPIB cable from meter to CPU.
		 For RS232:
			 -> Set "interface" to RS232
			 -> Connect RS232 serial cable from meter to CPU serial port 0.
		 See the Agilent 34401A user manual for instructions on chaning the front
		 panel settings.

		 Remove the loadboard, if present.
     Run dmm34401aHUT.ut on the tester.
     There should be no error messages. All tests must pass.


AUT's
-----
None
