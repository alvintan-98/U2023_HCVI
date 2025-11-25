HUT's
-----
1. viPADps1HUT.ut

   Purpose: Test the VI APIs on PADPS1 with OVI hardware.
   			Note that the test of the defaults, the negative test, and
 			all other applicable APIs not mentioned here is done in the EUT.
            
   Owner:   Anthony Thongkham
   Created: 10/10/2016

   History:
   Date:        Name     Description of change
   ================================================
   10/10/16	athongkh created
   02/21/17	athongkh Fixed 166564 on viPADps1HUTLIB.cpp to work with
                         faster CPU and viPADps1GangLIB.cpp to work with
                         the UILB2 loadboard.
   09/22/21 dnguyen  Added TEST(SPR185306_NOLOADBOARD) to verify the SPR185306.
                     This test will be run if en_Loadboard opvar is set to false
                     and no lb on, else it will be skipped

   Supported Tester Models: X-series
   Required Hardware: PADPS1 and OVI instruments 
   Required Load Board: UILB (974-0296-01 or later) or UILB2 (974-1164) or None
   Associated Adapter Board(s): using "my_lb"

   Channels, pins, and pin groups:

     Pins        Unison Channels	  
     -----------------------------
     pin1        PADPS1_1, PADPS1_3	 
     pin2        PADPS1_2, PADPS1_4 
     trigpin     SYSTRIGOUT1		 
     ovi1        OVI1, OVI2
     dvmpin 	 DMM34401A1

     	PinGroups     		Pins
     -------------------------------
     allPaDps1Pins		pin1+pin2

   Note that the channels are selected automatically based on the slots in 
   which the boards are installed. The HUT needs one OVI board
   in any of the slots supported by these instruments. The UILB needs to have 
   the corresponding chicklets for those slots.
    
   APIs tested	:

     VI.SetRailsV
     VI.SetConfigIndependent
     VI.SetConfig
     VI.Initialize
     VI.SetInvalidMeasureValue

     VI.Connect
     VI.Disconnect
     VI.ConnectDZ
     VI.Gate
     VI.GetConnectMode
     VI.GetConnectPath
     VI.GetConnectDZMode

     VI.Force
     VI.ForceV
     VI.ForceI
     VI.SetClampsI
     VI.SetClampsV
     VI.GetForceV
     VI.GetForceVRange
     VI.GetForceI
     VI.GetForceIRange
     VI.GetClampVmax
     VI.GetClampVmin
     VI.GetRailVmax
     VI.GetRailVmin

     VI.SetBandwidthV
     VI.SetMeasureMethod
     VI.SetMeasureSamples
     VI.SetMeasureIRange
     VI.SetMeasureVRange
     VI.SetMeasureDelay

     VI.ClearMeasurements
     VI.StartMeasure
     VI.Wait

     VI.ReadMeasureAverage
     VI.ReadMeasureSamples
     VI.ReadMeasureCount

     VI.MeasureVAverage
     VI.MeasureVSamples
     VI.MeasureIAverage
     VI.MeasureISamples

     VI.ConnectMeasureTrigger
     VI.DisconnectMeasureTrigger

     VI.SetTimeout
     VI.ReadAlarms

     
   Other APIs used and somewhat tested	:  

     RunTime.SetActiveSites
     IO.Print

     TIME.Wait
     TIME.StartTimer
     TIME.StopTimer

     DMM.SetMeasureMode
     DMM.Initialize
     DMM.SetMeasureSamples
     DMM.Measure

     SYS.GenerateTrigger
     SYS.ConnectSyncRef
     SYS.DisconnectSyncRef
     SYS.Connect
     SYS.Disconnect
     SYS.DisconnectAll

     SEQ.BeginRecording
     SEQ.EndRecording
     SEQ.Start
     SEQ.Wait

     DCTEST.Setup
     DCTEST.Measure
     DCTEST.GetInfo
     DCTEST.GetHighLimits
     DCTEST.GetLowLimits

2. viPADps1Gang1HUT.ut, viPADps1Gang2HUT.ut, viPADps1Gang3HUT.ut, viPADps1Gang4HUT.ut

   Purpose: Test the VI APIs on PADPS1 hardware.
   			Note that the test of the defaults, the negative test, and
 			all other applicable APIs not mentioned here is done in the EUT.
            
   Owner:   Anthony Thongkham
   Created: 10/10/2016

   History:
   Date:        Name     Description of change
   ================================================
   10/10/16	athongkh created
   10/10/18	dlam     test VI.Force with clamps

   Supported Tester Models: X-series
   Required Hardware: PADPS1 instrument
   Required Load Board: UILB (974-0296) or UILB2 (974-1164)
   Associated Adapter Board(s): using "AdapterBoard1", "AdapterBoard2", "AdapterBoard3", and "AdapterBoard4"

   Channels, pins, and pin groups using AdapterBoard1:
     Pins        Unison Channels	  
     -----------------------------
     pin1        PADPS1_1
     pin2        PADPS1_2
     pin3        PADPS1_3
     pin3        PADPS1_4
     trigOut     SYSTRIGOUT1		 

     	PinGroups     		Pins
     -------------------------------
     allPaDps1Pins		pin1+pin2+pin3+pin4

   Channels, pins, and pin groups using AdapterBoard2:
     Pins        Unison Channels	  
     -----------------------------
     pin1        PADPS1_1
     pin2        NoPin
     pin3        PADPS1_3
     pin3        PADPS1_4
     trigOut     SYSTRIGOUT1		 

     	PinGroups     		Pins
     -------------------------------
     allPaDps1Pins		pin1+pin2+pin3+pin4

   Channels, pins, and pin groups using AdapterBoard3:
     Pins        Unison Channels	  
     -----------------------------
     pin1        PADPS1_1
     pin2        NoPin 
     pin3        NoPin
     pin3        PADPS1_4
     trigOut     SYSTRIGOUT1		 

     	PinGroups     		Pins
     -------------------------------
     allPaDps1Pins		pin1+pin2+pin3+pin4

   Channels, pins, and pin groups using AdapterBoard4:
     Pins        Unison Channels	  
     -----------------------------
     pin1        PADPS1_1
     pin2        NoPin
     pin3        NoPin
     pin3        NoPin
     trigOut     SYSTRIGOUT1		 

     	PinGroups     		Pins
     -------------------------------
     allPaDps1Pins		pin1+pin2+pin3+pin4

   Note that the channels are selected automatically based on the slots in 
   which the boards are installed.  The UILB needs to have the corresponding
   chicklets for those slots.
    
   APIs tested	:

     VI.SetConfigIndependent
     VI.SetConfig
     VI.Initialize
     VI.SetInvalidMeasureValue
     VI.GetConfigI

     VI.Connect
     VI.Disconnect
     VI.Gate
     VI.ConnectDZ

     VI.Force
     VI.ForceV
     VI.ForceI
     VI.SetClampsI
     VI.SetClampsV

     VI.SetMeasureSamples
     VI.SetMeasureIRange
     VI.SetMeasureVRange

     VI.ClearMeasurements
     VI.StartMeasure
     VI.Wait

     VI.ReadMeasureAverage
     VI.ReadMeasureSamples
     VI.ReadMeasureCount

     VI.MeasureVAverage
     VI.MeasureVSamples
     VI.MeasureIAverage
     VI.MeasureISamples

     VI.ConnectMeasureTrigger
     VI.DisconnectMeasureTrigger

     VI.SetTimeout
     VI.ReadAlarms
     
   Other APIs used and somewhat tested	:  

     TIME.Wait

     SYS.GenerateTrigger
     SYS.ConnectSyncRef
     SYS.DisconnectSyncRef

   Limitations	:
     None.

   Instructions	:
     Run viPADps1HUT.ut, viPADps1Gang1HUT.ut, viPADps1Gang2HUT.ut, viPADps1Gang3HUT.ut, and
     viPADps1Gang4HUT.ut on tester. All tests must pass.

