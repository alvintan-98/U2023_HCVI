HUT's

1. viQfviHUT.ut
========================================
   Purpose: Test all VI APIs on QFVIx and QFVI, including defaults.
            Merged HUT for DMDx and Xseries testers.
   Owner:   Levon Babayan
   Created: 04/03/2016

   History DMDx:
   Date:      Name     Description of change
   ================================================
   03/01/2014 dshanaz  Created by based on the X-Series test
   11/27/2014 lbabayan The HUT modified in accordance Osprey SA_SQA LoadBoard for DMDx tester
   10/07/2015 lbabayan SPR159347: The "TransientDetect" HUT test was modified to check changes
                       made in the QFVI driver related to Transient detect limits settings
                       in accordance with Current range.
   11/27/2017 tlamson  Updated TEST (LoadBoardCheck) to use correct load boards.
   08/10/2018 dlam     Test bandwidth gain 0 only, in accordance with loadboard designs.
   07/12/2022 azunino  SPR187799 Updated so SYS.GenerateTrigger() is in context
                       of SYS.ConnectSyncRef() and SYS.DisconnectSyncRef()

   Supported Tester: DMDx, Simulator
   Required HW: One QFVIx, one SWGHSB
   Simulator Supported: Yes
   Required Load Board: Osprey SA_SQA LoadBoard - 979-1574-00
   Associated Adapter Board(s): using "my_lb_phx"

   Channels, pins, pin groups, and resistor values

 	 Pins               Unison Channels           Resistor Values
	 ------------------------------------------------------------
	 pin11			@VI_1_C_HF		@VI_5_C_HF        3 Kom
	 pin1			@VI_1_A_HF		@VI_5_A_HF       10 Ohm 
	 pin2			@VI_2_A_HF		@VI_6_A_HF       10 Ohm
	 pin3			@VI_3_A_HF		@VI_7_A_HF       10 Ohm
	 pin4			@VI_4_A_HF		@VI_8_A_HF       10 Ohm
	 pin1d			@VI_1_D_HF		@VI_5_D_HF      100 Kom
	 pin2d			@VI_2_D_HF		@VI_6_D_HF      100 Kom
	 pin3d			@VI_3_D_HF		@VI_7_D_HF      100 Kom
	 pin4d			@VI_4_D_HF		@VI_8_D_HF      100 Kom
	 pin5			@VI_1_B_HF		@VI_3_B_HF       20 Ohm, 3 Kom
	 pin6			@VI_4_C_HF		@VI_8_C_HF       60 Ohm
	 pin7			@VI_1_D_HF		@VI_3_D_HF      100 Kom
	 pin8			@VI_2_D_HF		@VI_4_D_HF      100 Kom
	 pin9			@VI_1_Alta_HF	@VI_5_AltA_HF     4 Kom
	 pin10			@VI_2_AltB_HF	@VI_6_AltB_HF     4 Kom
	 dspRipple		@AWG_1_BP
	 dspRipple1		@AWG_1_AP
	 trigpin1		@SYSTRIGOUT1	@SYSTRIGOUT2
	 trigpin2		@SYSTRIGOUT5	@SYSTRIGOUT6

	  PinGroups            Pins
	 -------------------------------------------
	 qfvi_group_A	pin1, pin2, pin3, pin4
	 qfvi_group_D	pin1d, pin2d, pin3d, pin4d
	 allqvfipins	pin1, pin2


   History Xseries:
   Date:    Name     Description of change
   ================================================
   08/20/15 pyakovle SPR153914  Readme.txt and AdapterBoard should be changed for all QFVI HUTs 
   03/03/15 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects
   03/26/14 hhovakim Added new checks for VI.SetRails in the Miscellaneous test
                     (SPR 152315)
   03/01/14 hhovakim Added the "SYSConnectQFVItoDVM" test for checking connection
                     of QFVI to DVM through Cal Bus, also added corresponding
                     wrong connections checking in the "Negative" test (SPR 147274).
   12/20/13 hhovakim Added Transient Detect test for QFVIx (Phoenix tester)
   12/12/13 tlamson  Updated XseriesViQfviHUT.una adapterBoard slot numbers to match SQA_UT_Loadboard.
   09/15/13 hhovakim Updated due to a change default value of 
                     "Invalid measure value" to UTL_FAIL_VALUE (SPR 145651)                               
   07/09/13 lbabayan The HUT modified to support X-series SQA_UT_Loadboard (SPR 148225).
   10/03/12 dbaghdas Modified one of VI.BandWidthV() calls for testing SPR 144770
   10/03/12 dbaghdas Added default values check for VClamps to the "Defaults" test, and
   					 Bandwidth wrong setups to the "Negative" test (SPR 144765)
   10/02/12 dbaghdas Added call for VI.SetClampsV API with wrong parameters 
   					 in the Negative test (SPR 141393)
   06/13/12 dbaghdas Updated
   03/30/12 dbaghdas Created
   11/27/17 tlamson  Updated TEST (LoadBoardCheck) to use correct load boards.
   08/10/18 dlam     Test bandwidth gain 0 only, in accordance with loadboard designs.

   Supported Tester: X-series
   Required HW: Two QFVI on the 7 and 11 slots, two OVI and two HCOVI boards on the any avaliable slots
   Simulator Supported: Yes
   Required Load Board: SQA_UT_Loadboard p/n 974-1555-00
   Associated Adapter Board(s): using "my_lb_xs"
   
   Channels, pins, pin groups, and resistor values

     X-Series     	Unison       	Resistor
     Channels    	Channels     	Values
     ----------------------------------------
     Close HCOVI_CBIT14
        ---			 QFVI1			100 kOhms
        ---			 QFVI2			 10 kOhms
        ---			 QFVI3			100  Ohms
        ---			 QFVI4			 10  Ohms

 	 Pins        Unison Channels
	 ----------------------------------------
	 pin1			@QFVI1			@QFVI3
 	 pin2			@QFVI2			@QFVI4
 	 oviPin1		@OVI1			@OVI5
 	 oviRipple		@OVI1
 	 pin11			@QFVI1			@QFVI5
 	 pin22			@QFVI2
 	 pin33			@QFVI3
 	 pin44			@QFVI4
	 mcbit1         CBIT100
	 mcbit2         CBIT102
	 mcbit3         CBIT56
	 mcbit4         CBIT57
 	 trigpin1		@SYSTRIGOUT1	@SYSTRIGOUT2
 	 trigpin2		@SYSTRIGOUT5	@SYSTRIGOUT6
        
     PinGroups		Pins
     ----------------------------------------
     allqvfipins 	pin1	 pin2
     qvfipins		pin1
     ovipins		oviPin1
     hcovicbitpins	mcbit1   mcbit2
     ovicbitpins	mcbit3
     hcovicbit9     mcbit4 

===============================================================================

   API's Tested:
     Initialize
       VI.Initialize

     Configuration
       VI.SetConfig
       VI.SetConfigIndependent
       VI.GetConfigV
       VI.GetConfigI
       VI.GetConfigMode

     Connection
       VI.Connect
       VI.Disconnect
       VI.ConnectDZ
       VI.SetSwitchMode
       VI.Gate
       VI.SetGateMode
       VI.SetGateTime
       VI.ConnectMeasureTrigger
       VI.DisconnectMeasureTrigger
       VI.ConnectSourceTrigger
       VI.DisconnectSourceTrigger
       VI.GetConnectPath
       VI.GetConnectMode
       VI.GetConnectDZMode
       VI.GetSwitchMode
       VI.GetGateState
       VI.GetGateMode
       VI.GetGateTime
       VI.GetMeasureTriggerConnectState
       VI.GetMeasureTriggerSyncRef
       VI.GetSourceTriggerConnectState
       VI.GetSourceTriggerSyncRef
     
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
       VI.InitializeMeasure
       VI.SetInvalidMeasureValue
       VI.SetMeasureVRange
       VI.SetMeasureIRange
       VI.SetMeasureSamples
       VI.SetMeasureDelay
       VI.SetMeasureFilter
       VI.SetMeasureMethod
       VI.ClearMeasurements
       VI.StartMeasure
       VI.GetInvalidMeasureValue
       VI.GetMeasureVRange
       VI.GetMeasureIRange
       VI.GetMeasureSamples
       VI.GetMeasureDelay
       VI.GetMeasureFilterType
       VI.GetMeasureFilterFrequency
       VI.GetMeasureType
       VI.GetMeasureMode
       VI.GetMeasureMethod
       VI.MeasureVAverage
       VI.MeasureVSamples
       VI.MeasureIAverage
       VI.MeasureISamples
       VI.ReadMeasureAverage
       VI.ReadMeasureSamples
       VI.ReadMeasureCount
       -- VI.ReadMeasureGanged

     Ripple (Modulation)
       VI.ConnectRipple
       VI.DisconnectRipple
       VI.SetRippleGain
       VI.GetRippleConnectPath
       VI.GetRippleMode
       VI.GetRippleGain

	 TransientDetect
	   VI.SetTransientLimits
	   VI.EnableTransientDetect
	   VI.DisableTransientDetect
	   VI.GetTransientEnable
	   VI.GetTransientMode
	   VI.GetTransientType
	   VI.GetTransientHighLimit
	   VI.GetTransientLowLimit 

     Ammeter and Load Compensation
       VI.SetDefaultBandwidth
       VI.SetBandwidthV
       VI.GetAmmeterCompensationState
       VI.SetAmmeterCompensation
       VI.SetBandwidth
       VI.SetBandwidthFactors
       VI.GetBandwidthFactors
       VI.GetCompensationVType
       VI.GetCompensationVCload
       VI.GetBandwidth

     Miscellaneous
       VI.SetTimeout
       VI.EnableAutomaticRails
       VI.SetRailsV
       VI.Wait
       VI.WaitForCharge
       VI.GetTimeout
       VI.ReadAlarms
       VI.ReadDutyCycleCredit
       VI.GetRailsMode
       VI.GetAutoRailsState
       VI.GetRailVmax
       VI.GetRailVmin
       VI.SetAccuracy
       VI.GetAccuracy
       VI.ReadOutputResistance
       VI.GetConstraints

	 Negative Tests SW only
       VI.Connect
       VI.ConnectMS
       VI.DisconnectMS
       VI.SetSwitchMode
       VI.SetGateMode
       VI.ConnectSourceTrigger
       VI.DisconnectSourceTrigger
       VI.GetMSState
       VI.StartMeasureDiff
       VI.SetSource
       
     System
       SYS.Connect
       SYS.Disconnect  

   Instructions: run viQfviHUT.ut on tester
   There should be no error messages. All tests must pass.


================================================
2. viQfviPulseTestHUT.ut
================================================
   Purpose: Test Pulse Mode routines on QFVIx and QFVI
            Merged HUT for DMDx and Xseries testers.
   Owner:   Levon Babayan
   Created: 04/23/2016

   History DMDX:
   Date:    Name     Description of change
   ================================================
   03/01/14 dshahnaz Created on base of X-series 
   09/17/14 mmkhitar Rework to conform DMDx with OSPREY SA_SQA Loadboard - 979-1574-00
   11/27/17 tlamson  Updated TEST (LoadBoardCheck) to use correct load boards.

   Supported Tester: DMDx 
   Required HW: One QFVIx
   Simulator Supported: Yes
   Required Load Board: OSPREY SA_SQA Loadboard - 979-1574-00
   Associated Adapter Board(s): using "my_lb_phx"


   Channels, pins, pin groups, and resistor values


 	 Pins        Unison Channels      resistor values
	 -------------------------------------------------
	 pin1hf			Slot4.VI_1_A_HF        10 Ohm
	 pin1lf			Slot4.VI_1_A_LF     
	 pin2hf			Slot4.VI_2_A_HF        10 Ohm
	 pin2lf			Slot4.VI_2_A_LF
	 pin3hf			Slot4.VI_3_A_HF        10 Ohm
	 pin3lf			Slot4.VI_3_A_LF
	 pin4hf			Slot4.VI_4_A_HF        10 Ohm
	 pin4lf			Slot4.VI_4_A_LF
	 pin5hf			Slot4.VI_5_A_HF        10 Ohm
	 pin5lf			Slot4.VI_5_A_LF
	 pin6hf			Slot4.VI_6_A_HF        10 Ohm
	 pin6lf			Slot4.VI_6_A_LF
	 pin7hf			Slot4.VI_7_A_HF        10 Ohm
	 pin7lf			Slot4.VI_7_A_LF
	 pin8hf			Slot4.VI_8_A_HF        10 Ohm
	 pin8lf			Slot4.VI_8_A_LF


   History Xseries:
   Date:    Name     Description of change
   ================================================
   07/25/13 yserobya The HUT modified to support X-series SQA_UT_Loadboard(SPR 149230).
   10/30/12 dbaghdas The permissible duration of the pulse was exceeded. I modified Rails
   					 setups for performing correct measurement. (SPR 145185)   
   04/10/12	mmkhitar Created
   11/07/12 lbabayan Test changed to conform with SPR144511.
                     Added some VI.SetRailsV functions.
   11/27/17 tlamson  Updated TEST (LoadBoardCheck) to use correct load boards.

   Supported Tester: X-series
   Required HW: Two QFVI on the 7 and 11 slots, one FX1 and two HCOVI boards on the any avaliable slots
   Simulator Supported: ---
   Required Load Board: SQA_UT_Loadboard p/n 974-1555-00
   Associated Adapter Board(s): using "my_lb_xs"


   Channels, pins, pin groups, and resistor values

     X-Series     	Unison       	Resistor
     Channels    	Channels     	Values
     -----------------------------------------
     Close HCOVI_CBIT14
        ---			 QFVI1			100 kOhms
        ---			 QFVI2			 10 kOhms
        ---			 QFVI3			100  Ohms
        ---			 QFVI4			 10  Ohms

 	 Pins        Unison Channels     DMDx Pins
	 -----------------------------------------
	 pin1			@QFVI1            pin1hf
	 pin2			@QFVI2            pin2hf
	 pin3			@QFVI3            pin3hf
	 pin4			@QFVI4            pin4hf
	 pin5			@QFVI5
	 pin6			@QFVI6
	 pin7			@QFVI7
	 pin8			@QFVI8
	 fxpin1			@FXCBIT1
	 fxpin2			@FXCBIT2
	 fxpin3			@FXCBIT3
	 fxpin4			@FXCBIT4
	 fxpin5			@FXCBIT5
	 fxpin6			@FXCBIT6
	 fxpin7			@FXCBIT7
	 fxpin8			@FXCBIT8
	 fxpin9			@FXCBIT9
	 fxpin10		@FXCBIT10
	 fxpin11		@FXCBIT11
	 fxpin12		@FXCBIT12
	 fxpin13		@FXCBIT13
	 fxpin14		@FXCBIT14
	 fxpin15		@FXCBIT15
	 fxpin16		@FXCBIT16
	 hcovicbit1		@HCOVICBIT1
	 hcovicbit2		@HCOVICBIT2
	 hcovicbit6		@HCOVICBIT6
        
     PinGroups		Pins
     -------------------------------
     ---			---

   Instructions: run viQfviPulseTestHUT.ut on tester
     There should be no error messages. All tests must pass.

   Note: OSPREY SA_SQA Loadboard - 979-1574-00  does not support 5A balanced mode and 3A balanced mode,
         so tests Test(PULSE_5A_BAL) and Test(PULSE_3A_BAL) skipped on the DMDx testers.

================================================
3. viQfviGangTestHUT.ut
================================================
   Purpose: Test Gang Mode routines on QFVIx and QFVI
            Merged HUT for DMDx and Xseries testers.
   Owner:   Levon Babayan
   Created: 04/23/2016

   History DMDx:
   Date:    Name     Description of change
   ================================================
   03/01/14 dshahnaz Created on base of X-series 
   09/23/14 mmkhitar Rework to conform DMDx with OSPREY SA_SQA Loadboard - 979-1574-00
   11/27/17 tlamson  Updated TEST (LoadBoardCheck) to use correct load boards.

   Supported Tester: DMDx 
   Required HW: One QFVIx, one SDU
   Simulator Supported: Yes
   Required Load Board: OSPREY SA_SQA Loadboard - 979-1574-00
   Associated Adapter Board(s): using "my_lb_phx"

   Channels, pins, pin groups, and resistor values

 	 Pins               Unison Channels			resistor values
	 ---------------------------------------------------------
	 current_pin1hf		Slot4.VI_1_AltB_HF			10 Ohm
	 current_pin1lf		Slot4.VI_1_AltB_LF
	 current_pin2hf		Slot4.VI_2_AltB_HF			10 Ohm
	 current_pin2lf		Slot4.VI_2_AltB_LF
	 current_pin3hf		Slot4.VI_3_AltB_HF			10 Ohm
	 current_pin3lf		Slot4.VI_3_AltB_LF
	 current_pin4hf		Slot4.VI_4_AltB_HF			10 Ohm
	 current_pin4lf		Slot4.VI_4_AltB_LF
	 current_pin5hf		Slot4.VI_5_AltB_HF			10 Ohm
	 current_pin5lf		Slot4.VI_5_AltB_LF
	 current_pin6hf		Slot4.VI_6_AltB_HF			10 Ohm
	 current_pin6lf		Slot4.VI_6_AltB_LF
	 current_pin7hf		Slot4.VI_7_AltB_HF			10 Ohm
	 current_pin7lf		Slot4.VI_7_AltB_LF
	 current_pin8hf		Slot4.VI_8_AltB_HF			10 Ohm
	 current_pin8lf		Slot4.VI_8_AltB_LF
	 voltage1_pin1hf	Slot4.VI_1_AltA_HF			4 kOhm
	 voltage1_pin1lf	Slot4.VI_1_AltA_LF
	 voltage1_pin2hf	Slot4.VI_2_AltA_HF
	 voltage1_pin2lf	Slot4.VI_2_AltA_LF
	 voltage1_pin3hf	Slot4.VI_3_AltA_HF
	 voltage1_pin3lf	Slot4.VI_3_AltA_LF
	 voltage1_pin4hf	Slot4.VI_4_AltA_HF
	 voltage1_pin4lf	Slot4.VI_4_AltA_LF
	 voltage1_pin5hf	Slot4.VI_5_AltA_HF			4 kOhm
	 voltage1_pin5lf	Slot4.VI_5_AltA_LF
	 voltage1_pin6hf	Slot4.VI_6_AltA_HF
	 voltage1_pin6lf	Slot4.VI_6_AltA_LF
	 voltage1_pin7hf	Slot4.VI_7_AltA_HF
	 voltage1_pin7lf	Slot4.VI_7_AltA_LF
	 voltage1_pin8hf	Slot4.VI_8_AltA_HF
	 voltage1_pin8lf	Slot4.VI_8_AltA_LF
	 voltage2_pin1hf	Slot4.VI_1_C_HF				3 kOhm
	 voltage2_pin1lf	Slot4.VI_1_C_LF
	 voltage2_pin2hf	Slot4.VI_2_C_HF
	 voltage2_pin2lf	Slot4.VI_2_C_LF
	 voltage2_pin3hf	Slot4.VI_3_C_HF
	 voltage2_pin3lf	Slot4.VI_3_C_LF
	 voltage2_pin4hf	Slot4.VI_4_C_HF				60 Ohm
	 voltage2_pin4lf	Slot4.VI_4_C_LF
	 voltage2_pin5hf	Slot4.VI_5_C_HF				3 kOhm
	 voltage2_pin5lf	Slot4.VI_5_C_LF
	 voltage2_pin6hf	Slot4.VI_6_C_HF
	 voltage2_pin6lf	Slot4.VI_6_C_LF
	 voltage2_pin7hf	Slot4.VI_7_C_HF
	 voltage2_pin7lf	Slot4.VI_7_C_LF
	 voltage2_pin8hf	Slot4.VI_8_C_HF				60 Ohm
	 voltage2_pin8lf	Slot4.VI_8_C_LF
	 voltage3_pin3hf	Slot4.VI_3_B_HF				2 kOhm
	 voltage3_pin3lf	Slot4.VI_3_B_LF
	 voltage3_pin4hf	Slot4.VI_4_B_HF
	 voltage3_pin4lf	Slot4.VI_4_B_LF
	 voltage3_pin5hf	Slot4.VI_5_B_HF				2 kOhm
	 voltage3_pin5lf	Slot4.VI_5_B_LF
	 voltage3_pin6hf	Slot4.VI_6_B_HF
	 voltage3_pin6lf	Slot4.VI_6_B_LF
	 cbit9	       		Slot0.CBIT_9
	 

   History Xseries:
   Date:    Name     Description of change
   ================================================
   06/27/13 lbabayan The HUT modified to support X-series SQA_UT_Loadboard (SPR 148224).
   10/30/12 dbaghdas Modified "Voltage_Stacking" test. The permissible duration of the pulse 
   					 was exceeded. I combined pin1 and pin3 to the one PinGroup and and 
   					 modified test for operate with pin group not with separate pins. It is 
   					 decreased setup time and rest time is enough for performing correct 
   					 measurement. (SPR 145185)
   04/10/12	mmkhitar Created
   11/27/17 tlamson  Updated TEST (LoadBoardCheck) to use correct load boards.

   Supported Tester: X-series
   Required HW: Two QFVI on the 7 and 11 slots, two OVI, two HCOVI and one FX1 boards on the any avaliable slots
   Simulator Supported: ---
   Required Load Board: SQA_UT_Loadboard p/n 974-1555-00
   Associated Adapter Board(s): using "my_lb_xs"


   Channels, pins, pin groups, and resistor values

     X-Series     	Unison       	Resistor
     Channels    	Channels     	Values
     -----------------------------------------
        ---			 QFVI1			100 kOhms
        ---			 QFVI2			 10 kOhms
        ---			 QFVI3			100  Ohms
        ---			 QFVI4			 10  Ohms

 	 Pins           Unison Channels
	 -------------------------------
	 pin1			@QFVI1
	 pin2			@QFVI2
	 pin3			@QFVI3
	 pin4			@QFVI4
	 pin5			@QFVI5
	 pin6			@QFVI6
	 pin7			@QFVI7
	 pin8			@QFVI8
	 mcbit68        CBIT68
	 mcbit69        CBIT69
	 mcbit70        CBIT70
	 mcbit71        CBIT71
	 mcbit72        CBIT72
	 mcbit57        CBIT57
	 mcbit52        CBIT52
	 mcbit53        CBIT53
	 mcbit54        CBIT54
	 mcbit55        CBIT55
	 mcbit56        CBIT56
	 mcbit66        CBIT66
	 mcbit67        CBIT67
	 
        
     PinGroups		Pins
     -------------------------------
     ---			---

   Instructions: run viQfviGangTestHUT.ut on tester
     There should be no error messages. All tests must pass.
