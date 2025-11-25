
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. dmm3458aHUT.ut

   Purpose: Test apps and diag DMM APIs using the 3458A meter.
   Owner:   Ben White
   Created: 2013-08-22

   History:
   Date:      Name       Description of change
   ================================================
	 2014-01-22 dlam       Add tested APIs list.
	 2013-08-22 bwhite     Created.
	 2018-09-10 asawaya    Added support for DxV.

   Supported Tester: DxV, DiamondX, Diamond, Xseries
   Required HW for DxV:      1 VTREF,  3458A meter on USB to GPIB (prologic adapter), 5-wire DMDx meter cable (174-7392-xx)
   Required HW for DiamondX: 1 THCTL,  3458A meter at GPIB addr 22, 5-wire DMDx meter cable (174-7392-xx)
   Required HW for Diamond:  1 DPIN96 (DP80), 3458A meter at GPIB addr 22, 4-wire DMD meter cable (174-7059-xx)
   Required HW for Xseries:  1 HCOVI (HCOVI9), 3458A meter at GPIB addr 22, 6-wire Xseries meter cable (refer to drawing 820-0025-xx for proper cable number)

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
		 Make sure the 3458A meter is connected to the tester as described above
		 under "required hardware." Make sure the meter is set for "rear
		 terminals." 
		 For GPIB:
		   -> Set meter to GPIB address 22
			 -> Connect GPIB cable from meter to CPU.
		 See the Agilent 3458A user manual for instructions on chaning the front
		 panel settings.

		 Remove the loadboard, if present.
     Run dmm3458aHUT.ut on the tester.
     There should be no error messages. All tests must pass.


AUT's
-----
None
