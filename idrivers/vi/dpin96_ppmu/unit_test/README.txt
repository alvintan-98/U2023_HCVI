HUT's
-----
1. viDpin96PpmuHUT.ut

   Purpose: Test all VI APIs on Diamond DPIN96_PPMU, including defaults
   Owner:   Davit Baghdasaryan
   Created: 01/22/2010

   History:
   Date:    Name     Description of change
   ================================================
   06/30/17 dlam     SPR168406 - add vclamp tests after testing SPR162273 
   10/12/16 tmankuly SPR163397 - Increased range tolerance from 3% to 5% and reduced the number of voltage points from 6 to 4 for the "VI connect to DMM using SYS.Connect API" test.
   08/17/16 tlamson  SPR157225 - Updated .una file to use Standard cal
   02/29/16 lbabayan SPR160799: Added test case TEST(SYSConnectDPIN96toDVM) for CalBus connection testing using SYS.Connect() API. 
   03/03/15 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects
   09/18/13 hhovakim SPR145651: Updated due to a change default value of "Invalid measure value" to UTL_FAIL_VALUE.                                
   06/19/13 jimosley SPR148055 - Verified working with UDIG syntax.
   09/26/12 jimosley SPR144713 - Fixed site combinatorial loop to test for minumum of 1 site.
   08/07/12 jimosley SPR143587 - Test to ensure force value does not exceed range value.
                     SPR143607 - Test that VI.InitializeMeasure does not change current range while forcing current.
                     SPR142647 - Test that VClamp and IClamp enable and disable works.
   06/12/12 jimosley SPR143138 - Updated spec values per Diamond Product Specification and Unison range precedents.
   03/26/12 stnelson SPR141493 - added check of different adapterboard constructs and a test of all combinations of pins with all combinations of 4 sites.
			         changed "Supported Tester Models" to show DiamondX
   02/08/12 stnelson SPR140450 - added check of measure with pin group with a two pins with the same channel on both sites
   01/24/12 stnelson SPR138704 
                     Removed tests for VI.MeasureISamples and VI.MeasureVSamples since this API is not supposed to work according to the user documentation.  
                     Added some additional tests for VI.MeasureIAverage and VI.MeasureVAverage including making sure that both Measure V and Measure I have different values on all the pins in order to validate that the new measurement method using the firmware to sequence through the VPM is working correctly.
                     Started a test for the Diamond service layer, but it is still empty.
                     Fixed the failing Voltage measurements on the 2nd board.  This was a driver problem, and was failing in every UIMA build I was able to find. (prior to any of the recent performance changes.
   10/11/11 dbaghdas SPR137332 added SyncTable defination to the viDpin96HUT.una
   					 and updated "Simulator supported" field of this file
   01/30/11 dbaghdas SPR132888 added Samples measurements
   01/05/11 pkoike   SPR132893 changed limits.
   12/14/10 athongkh SPR132829 Updated the HUT to restore back the parallel
                     measure method since VI.MeasureInitialize or 
                     VI.Initialize does not set the parallel measure method.
   11/29/10 dbaghdas Added new test for utilize the parallel measurement capability.
   			For this purpose added "mixPin" and "mixedGrp" to perform measurements on 
   			different instriments.
   11/26/10 athongkh SPR130822 updated HUT to add VI.SelectWaveform
                     and VI.PrepareWaveform calls before VI.StartWaveform.
   10/11/10 smardiya Updated Negative test to run on simulator only. 
                     Updated Measure test to prevent measurements while the PPMU is disconnected. 
   06/16/10 dbaghdas Run Negative tests on HW too.
   04/16/10 dbaghdas Modified list of APIs. Added new pins, pingroups and resistors information
   02/09/10 jabbate  Modified list of APIs in README.txt to reflect the actual viDpin96PpmuLIB.cpp
   01/22/10 dbaghdas Created

   Supported Tester: Diamond
   Required HW: DIBU board on slot 10, Dpin96_32 board on any slot, Dpin96_16 on the next slot and VIS16
                This HUT also works on machines without Dpin96_16 board but with multiple Dpin96_32 boards.
   Simulator Supported: Yes

   Supported Tester Models: DiamondX
   Required Load Board: 2x 671-7148-00 (PCA, DPIN96 PPMU Jig LB) or 2x (FAB 948-1409-00, no assembly part number yet)
     Note: DiamondX testing can be done with D2P adapter with PPMU Jig on first two DPIN96 slots 
	   or using PPMU finger cards mounted on the "Main Street" frame (no part number) in the first two DPIN96 slots.
     Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups, and resistor values

     Diamond     	Unison       	Resistor
     Channels    	Channels     	Values
     ----------------------------------------
     0 6 9 15		0 6 9 15		324 Ohms
     16 22 25		16 22 25 		324 Ohms
     31 32 38		31 32 38		324 Ohms
     41 47 48		41 47 48 		324 Ohms
     54 57 63		54 57 63 		324 Ohms
     64 70 73		64 72 73 		324 Ohms 
     79 80 86		79 80 86 		324 Ohms
     89 95			89 95	 		324 Ohms
     
     1 7 8 14		1 7 8 14		750 KOhms
     17 23 24		17 23 24		750 KOhms
     30 33 39		30 33 39		750 KOhms
     40 46 49		40 46 49		750 KOhms 
     55 56 62		55 56 62		750 KOhms 
     65 71 72		65 71 72		750 KOhms
     78 81 87		78 81 87		750 KOhms
     88 94			88 94			750 KOhms
     
     2 4 11 13		2 4 11 13		4.7 KOhms
     18 20 27		18 20 27		4.7 KOhms
     29 34 36		29 34 36		4.7 KOhms
     43 45 50		43 45 50		4.7 KOhms
     52 59 61		52 59 61		4.7 KOhms
     66 68 75		66 68 75		4.7 KOhms
     77 82 84		77 82 84		4.7 KOhms
     91 93			91 93			4.7 KOhms
     
     3 5 10 12		3 5 10 12		56.2 KOhms
     19 21 26		19 21 26		56.2 KOhms
     28 35 37		28 35 37		56.2 KOhms
     42 44 51		42 44 51		56.2 KOhms
     53 58 60		53 58 60		56.2 KOhms
     67 69 74		67 69 74		56.2 KOhms
     76 83 85		76 83 85		56.2 KOhms
     90 92			90 92			56.2 KOhms

 	 Pins        Unison Channels
	 -------------------------------
	 pin10		@4		@36
 	 pin20		@5		@37
	 pin30		@6		@38
	 pin40		@7		@39
	 pin11		@52		@84
	 pin21		@53		@85
	 pin31		@54		@86
	 pin41		@55		@87
	 pin5		@120	@125
	 mixPin		@23		@135
	 PwrPin1	@VIS16_3	@VIS16_4
        
     PinGroups		Pins
     -------------------------------
	 grp_4_7K		pin10	pin11
	 grp_56_2K		pin20	pin21
	 grp_324		pin30	pin31
	 grp_750K		pin40	pin41
	 pinGroup32		pin10	pin20	pin30	pin40	pin11	pin21	pin31	pin41
	 pinGroup16		pin5
	 pinGroup1		pin10	pin20	pin30	pin40
	 mixedGrp		pin20	pin21	pin5


   API's Tested:
     Config
       VI.SetConfig
       VI.SetConfigIndependent
       VI.GetConfigV
       VI.GetConfigI
       VI.GetConfigMode
     
     Connect
       VI.Connect
       VI.ConnectDZ
       VI.Disconnect
       VI.GetConnectPath
       VI.GetConnectMode
       VI.GetConnectDZMode
       VI.SetSwitchMode
       VI.GetSwitchMode
       VI.Gate
       VI.GetGateState
       VI.DisconnectMeasureTrigger
       VI.DisconnectSourceTrigger
     
     Clamp
       VI.SetClampsI
       VI.GetClampImax
       VI.GetClampImin
       VI.SetClampsV
       VI.GetClampVmax
       VI.GetClampVmin

     Force
       VI.ForceV
       VI.ForceI
       VI.Force
       VI.GetForceV
       VI.GetForceVRange
       VI.GetForceI
       VI.GetForceIRange
       VI.GetForceType
 
     Measure
       VI.SetInvalidMeasureValue
       VI.GetInvalidMeasureValue
       VI.SetMeasureVRange
       VI.GetMeasureVRange
       VI.SetMeasureIRange
       VI.GetMeasureIRange
       VI.SetMeasureSamples
       VI.GetMeasureSamples
       VI.SetMeasureDelay
       VI.GetMeasureDelay
       VI.SetMeasureFilter
       VI.GetMeasureFilterType
       VI.GetMeasureFilterFrequency
       VI.SetMeasureMethod
       VI.GetMeasureMethod
       VI.SetMeasureMethod
       VI.InitializeMeasure
       VI.MeasureVAverage
       VI.MeasureIAverage
       VI.MeasureVSamples
       VI.MeasureISamples
       VI.ClearMeasurements
       VI.StartMeasure
       VI.GetMeasureType
       VI.GetMeasureMode
       VI.ReadMeasureSamples
       VI.ReadMeasureAverage
       VI.ReadMeasureGanged
       VI.ReadMeasureCount

     Compensation
       VI.SetDefaultBandwidth
       
     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       VI.WaitForCharge
       VI.ReadAlarms
       VI.ReadDutyCycleCredit
       VI.SetRailsV
       VI.GetRailVmax
       VI.GetRailVmin
       VI.SetAccuracy
       VI.GetAccuracy
       VI.Initialize
       VI.GetConstraints

	 Negative Tests SW only
       VI.Connect
       VI.ConnectMS
       VI.DisconnectMS
       VI.GetMSState
       VI.Gate
       VI.SetGateMode
       VI.GetGateMode
       VI.SetGateTime
       VI.GetGateTime
       VI.ConnectMeasureTrigger
       VI.GetMeasureTriggerConnectState
       VI.GetMeasureTriggerSyncRef
       VI.ConnectSourceTrigger
       VI.GetSourceTriggerConnectState
       VI.GetSourceTriggerSyncRef
       VI.MeasureVdiffAverage
       VI.MeasureVdiffSamples
       VI.StartMeasure
       VI.StartMeasureDiff
       VI.GetMeasureRefPins
       VI.ConnectRipple
       VI.GetRippleConnectPath
       VI.GetRippleMode
       VI.DisconnectRipple
       VI.SetRippleGain
       VI.GetRippleGain
       VI.DefineWaveform
       VI.DefineSineWaveform
       VI.DefineRampWaveform
       VI.DefineTriangleWaveform
       VI.GetWaveformType
       VI.GetWaveformForceType
       VI.GetWaveformSamples
       VI.SetWaveformSampleRate
       VI.GetWaveformSampleRate
       VI.SetWaveformRange
       VI.GetWaveformRange
       VI.SetWaveformLoopCount
       VI.GetWaveformLoopCount
       VI.GetSineWaveformAmplitude
       VI.GetSineWaveformOffset
       VI.GetSineWaveformPhase
       VI.GetSineWaveformFrequency
       VI.GetRampWaveformStartLevel
       VI.GetRampWaveformStopLevel
       VI.GetTriangleWaveformStartLevel
       VI.GetTriangleWaveformPeakLevel
       VI.LoadWaveform
       VI.SelectWaveform
       VI.PrepareWaveform
       VI.StartWaveform
       VI.StopWaveform
       VI.GetWaveformNames
       VI.DeleteWaveform
       VI.DeleteAllWaveforms
       VI.SetBandwidthV
       VI.GetCompensationVType
       VI.GetCompensationVCload
       VI.SetBandwidth
       VI.GetBandwidth
       VI.SetAmmeterCompensation
       VI.GetAmmeterCompensationState
       VI.SetBandwidthFactors
       VI.GetBandwidthFactors
       VI.ReadOutputResistance
       VI.EnableAutomaticRails
       VI.SetSource
       VI.GetSource
	 

   Instructions: run viDpin96PpmuHUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
