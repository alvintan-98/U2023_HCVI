
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. viHdviHUT.ut

   Purpose: Test all VI APIs on Diamond HDVI, including defaults
   Owner:   Anthony Thongkham
   Created: 11/04/2009

   History:
   Date:    Name     Description of change
   ================================================
   11/04/09 athongkh Created
   01/23/10 kgraham  Modified read statements to return value as parameter.
   04/05/10 athongkh Added tests for VFVM/VFIM/IFIM/IFVM on ganged by 2,
                     ganged by 4, and ganged by 8.
   05/12/10 athongkh Added HUT's for sync trigger tests on both single site
                     multiple sites.
   06/03/10 stang/
            athongkh Updated with separate entries for the new two tests added.
   06/10/10 athongkh Updated to support the new HDVI loadboard
   06/28/10 athongkh Updated EUT/HUT to support voltmeter mode for HDVI by 
                     using VI.Connect with a VI_MODE_VM connect mode. 
   07/12/10 athongkh Updated EUT/HUT to support loading PAS waveform on
                     odd/even channels accross sites.
   07/26/10 athongkh Update HUT to support HDVI loadboard debug using
                     environment variable (setenv LOADBOARD_DEBUG 1).
   10/05/10 athongkh Update HUT to use the correct maximum current clamp in 
                     PinType. Also Improved the HDVI loadboard debug message.
   11/09/10 athongkh SPR131286 updated HUT to support the samples average
                     count.
   11/19/10 stang    Listed addtional 2 measure APIs Added by athongkh for
		     supporting the sampples average
   11/26/10 athongkh SPR130822 updated viHdviLIB.cpp to add VI.SelectWaveform
                     and VI.PrepareWaveform calls before VI.StartWaveform.
   12/11/10 athongkh SPR132682 Updated viHdviLIB.cpp to test VI.StartMeasure
                     and VI.MeasureV/ISamples/Average for the CPU (non-sync)
                     trigger.
   12/14/10 athongkh SPR132829 updated viHdviLIB.cpp to check for measure
                     count correctly.
   12/24/10 athongkh SPR133088 updated the error file to match with the 
                     improved error messages. 
   01/23/11 athongkh SPR132978 updated HUT's to remove the delay after
                     calling VI.ForceV since the physical driver calculates
                     and queues settling time delay based on the vforce
                     chance, voltage range, current measure range, and
                     compensation.
   02/03/11 lschaefe SPR129384 requires that no pattern .uno files contain 
                     the old enVision or enVisionObject header.  Provided a 
                     Unison header in the .uno file so the compiler will not
                     fail.
   06/13/11 bwhite   Submit viHdviHUT (one HUT only) for Phoenix.

   Supported Tester: Diamond
   Required HW: DIBU board on slot 10, HDVI on any other slot

   Supported Tester Models: D10, Phoenix
   Required Load Board: 389-7667-00 PCB, DTP (DUT TEST POINTS) + 
                        (5) 131-8725-00 Connectors
     Note: George Williams added resistor loads on gang and non-gang channels.
     Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups, and resistor values

     Diamond     Unison       Resistor
     Channels    Channels     Values
     ----------------------------------
     0-1         1-2          1 M Ohms
     2-3         3-4          1 M Ohms, 0.1 uF
     4-7         5-8          40 Ohms
     8-11        9-12         392 Ohms
     12-15       13-16        3920 Ohms
     16-19       17-20        8 Ohms (ganged by 2)
     20-23       21-24        8 Ohms (ganged by 2)
     24-31       25-32        6 Ohms (ganged by 4)
     32-39       33-40        6 Ohms (ganged by 4)
     40-55       41-56        2 Ohms (ganged by 8)
     56-71       57-72        2 Ohms (ganged by 8)

     Pins        Unison Channels
     -------------------------------
     Pin1        1, 3
     Pin2        2, 4
     Pin3        5, 7
     Pin4        6, 8
     Pin5        9, 11
     Pin6        10, 12
     Pin7        13, 15
     Pin8        14, 16
     pin9        17, 21
     pin10       19, 23
     pin11       25, 33
     pin12       29, 37
     pin13       41, 57
     pin14       49, 65

     PinGroups   Pins
     -------------------------------
     Odd1        Pin1, Pin3
     Even1       Pin2, Pin4
     All1        Pin1, Pin2, Pin3, Pin4
     Odd2        Pin5, Pin7
     Even2       Pin6, Pin8
     All2        Pin5, Pin6, Pin7, Pin8
     Odd3        Pin7
     Even3       Pin8
     All3        Pin7, Pin8
     Odd4        Pin1
     Even4       Pin2
     All4        Pin1, Pin2
     Odd5        Pin3
     Even5       Pin4
     All5        Pin3, Pin4
     GangBy2     Pin9, Pin10
     GangBy4     Pin11, Pin12
     GangBy8     Pin13, Pin14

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
       VI.Gate
       VI.Disconnect
       VI.ConnectMS
       VI.DisconnectMS
       VI.SetSwitchMode
       VI.SetGateMode
       VI.SetGateTime
       VI.GetConnectPath
       VI.GetConnectMode
       VI.GetConnectDZMode
       VI.GetSwitchMode
       VI.GetGateState
       VI.GetMeasureTriggerConnectState
       VI.GetMeasureTriggerSyncRef
       VI.GetSourceTriggerConnectState
       VI.GetSourceTriggerSyncRef
       VI.GetMSState
       VI.GetGateTime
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
       VI.InitializeMeasure
       VI.MeasureVAverage
       VI.MeasureVSamples
       VI.MeasureVdiffAverage
       VI.MeasureVdiffSamples
       VI.MeasureIAverage
       VI.MeasureISamples
       VI.ClearMeasurements
       VI.StartMeasure
       VI.StartMeasureDiff
       VI.GetMeasureType
       VI.GetMeasureMode
       VI.GetMeasureRefPins
       VI.ReadMeasureAverage
       VI.ReadMeasureSamples
       VI.ReadMeasureGanged
       VI.ReadMeasureCount
       VI.SetSamplesAverageCount
       VI.GetSamplesAverageCount
     Ripple
       VI.ConnectRipple
       VI.DisconnectRipple
       VI.GetRippleConnectPath
       VI.GetRippleMode
       VI.SetRippleGain
       VI.GetRippleGain      
     Waveform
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
       VI.DeleteWaveform
       VI.DeleteAllWaveforms
       VI.GetWaveformNames
     Compensation
       VI.SetDefaultBandwidth
       VI.SetBandwidthV
       VI.GetCompensationVType
       VI.GetCompensationVCload
       VI.SetBandwidth
       VI.SetAmmeterCompensation
       VI.SetBandwidthFactors
       VI.GetBandwidth
       VI.GetAmmeterCompensation
       VI.GetBandwidthFactors       
     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       VI.WaitForCharge
       VI.ReadAlarms
       VI.ReadDutyCycleCredit
       VI.EnableAutomaticRails
       VI.SetRailsV
       VI.GetRailVmax
       VI.GetRailVmin
       VI.SetSource
       VI.GetSource
       VI.SetAccuracy
       VI.GetAccuracy
       VI.Initialize
       VI.GetConstraints

   Limitations
     Since an odd and even pins are connected together on the loadboard,
     we can only test the zero diff voltage of the odd and even pin pair.

     Need the external trigger support to capture the waveform in the measured
     memory. Currently, we need to use a scope to see a waveform.

   Instructions: run viHdviHUT.ut on tester.
     There should be no error messages. All tests must pass.

2. viHdviSyncSSiteHUT.ut

   Purpose: Test all VI APIs on Diamond HDVI for sync trigger on siggle site
   Owner:   Anthony Thongkham
   Created: 05/12/2010

   History:
   Date:    Name     Description of change
   ================================================
   06/03/10 stang/
            athongkh Updated with a separate entry for viHdviSyncSSiteHUT.ut
   06/10/10 athongkh Updated to support new HDVI loadboard
   09/09/10 FDN      Added digital pin connection before PatternBurst.
   11/26/10 athongkh SPR130822 updated viHdviSyncSSiteHUT.cpp to add 
                     VI.SelectWaveform and VI.PrepareWaveform calls before 
                     VI.StartWaveform.

   Supported Tester: Diamond
   Required HW: DIBU board on slot 10, HDVI on any other slot

   Supported Tester Models: D10
   Required Load Board: 389-7667-00 PCB, DTP (DUT TEST POINTS) + 
                        (5) 131-8725-00 Connectors
     Note: George Williams added resistor loads on gang and non-gang channels.
     Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups, and resistor values

     Diamond     Unison       Resistor
     Channels    Channels     Values
     ----------------------------------
     0-1         1-2          1 M Ohms
     2-3         3-4          1 M Ohms, 0.1 uF
     4-7         5-8          40 Ohms
     8-11        9-12         392 Ohms
     12-15       13-16        3920 Ohms
     16-19       17-20        8 Ohms (ganged by 2)
     20-23       21-24        8 Ohms (ganged by 2)
     24-31       25-32        6 Ohms (ganged by 4)
     32-39       33-40        6 Ohms (ganged by 4)
     40-55       41-56        2 Ohms (ganged by 8)
     56-71       57-72        2 Ohms (ganged by 8)

     Pins        Unison Channels
     -------------------------------
     PwrPin1        13
     PwrPin2        14
     PwrPin3        15
     PwrPin4        16
     PwrPin5        5
     PwrPin6        6
     PwrPin7        7
     PwrPin8        8
     P00-P31        0-30,96

     PinGroups   Pins
     -------------------------------
     OddPwrPins  PwrPin1, PwrPin3
     EvenPwrPins PwrPin2, PwrPin4
     AllPwrPins  PwrPin1, PwrPin2, PwrPin3, PwrPin4
     OddPwrPins2 PwrPin5, PwrPin7
     EvenPwrPins2PwrPin6, PwrPin8
     AllPwrPins2 PwrPin5, PwrPin6, PwrPin7, PwrPin8
     Lbus        P00-P15
     Hbus        P16-P31
     DataPins    Lbus, Hbus
     AllPins     DataPins
     ChanA       P00, P04, P08, P12, P16, P20, P24,P28
     ChanA       P01, P05, P09, P13, P17, P21, P25,P29
     ChanA       P02, P06, P10, P14, P18, P22, P26,P30
     ChanA       P03, P07, P11, P15, P19, P23, P27,P31
     

   API's Tested:
     Config
       None (tested in viHdviHUT.ut)
     Connect
       VI.Connect 
       VI.Gate 
       VI.Disconnect
       VI.ConnectMeasureTrigger 
       VI.ConnectSourceTrigger  
       VI.DisconnectMeasureTrigger 
      VI.DisconnectSourceTrigger  
     Clamp
       None (tested in viHdviHUT.ut)     
     Force
       VI.Force
     Measure
       VI.SetInvalidMeasureValue
       VI.GetInvalidMeasureValue
       VI.SetMeasureMethod
       VI.GetMeasureMethod
       VI.InitializeMeasure
       VI.ClearMeasurements 
       VI.StartMeasure
       VI.ReadMeasureAverage
       VI.ReadMeasureSamples
       VI.ReadMeasureCount
     Ripple
       None (tested in viHdviHUT.ut)    
     Waveform
       VI.DefineWaveform 
       VI.DefineSineWaveform 
       VI.DefineRampWaveform 
       VI.DefineTriangleWaveform 
       VI.SetWaveformSampleRate
       VI.GetWaveformSampleRate
       VI.SetWaveformRange
       VI.GetWaveformRange
       VI.LoadWaveform
       VI.SelectWaveform
       VI.PrepareWaveform
       VI.StartWaveform
       VI.StopWaveform
       VI.DeleteWaveform
     Compensation
       None (tested in viHdviHUT.ut)
     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       
   Instructions:  viHdviSyncSSiteHUT.ut on tester.
     There should be no error messages. All tests must pass.

3. viHdviSyncMSiteHUT.ut

   Purpose: Test all VI APIs on Diamond HDVI for sync trigger on multiple sites
   Owner:   Anthony Thongkham
   Created: 05/12/2010

   History:
   Date:    Name     Description of change
   ================================================
   06/03/10 stang/
            athongkh Updated with a separate entry for viHdviSyncMSiteHUT.ut
   06/10/10 athongkh Updated to support new HDVI loadboard
   09/09/10 FDN      Added digital pin connection before PatternBurst.
   11/09/10 athongkh SPR131286 updated HUT to support the samples average
                     count.
   12/11/10 athongkh SPR132682 Updated viHdviSyncMSiteLIB.cpp to test
                     VI.StartMeasure and VI.MeasureV/ISamples/Average for the
                     sync trigger.

   Supported Tester: Diamond
   Required HW: DIBU board on slot 10, HDVI on any other slot

   Supported Tester Models: D10
   Required Load Board: 389-7667-00 PCB, DTP (DUT TEST POINTS) + 
                        (5) 131-8725-00 Connectors
     Note: George Williams added resistor loads on gang and non-gang channels.
     Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups, and resistor values

     Diamond     Unison       Resistor
     Channels    Channels     Values
     ----------------------------------
     0-1         1-2          1 M Ohms
     2-3         3-4          1 M Ohms, 0.1 uF
     4-7         5-8          40 Ohms
     8-11        9-12         392 Ohms
     12-15       13-16        3920 Ohms
     16-19       17-20        8 Ohms (ganged by 2)
     20-23       21-24        8 Ohms (ganged by 2)
     24-31       25-32        6 Ohms (ganged by 4)
     32-39       33-40        6 Ohms (ganged by 4)
     40-55       41-56        2 Ohms (ganged by 8)
     56-71       57-72        2 Ohms (ganged by 8)

     Pins        Unison Channels
     -------------------------------
     Pin1        1, 3
     Pin2        2, 4
     Pin3        5, 7
     Pin4        6, 8
     Pin5        9, 11
     Pin6        10, 12
     Pin7        13, 15
     Pin8        14, 16
     pin9        17, 21
     pin10       19, 23
     pin11       25, 33
     pin12       29, 37
     pin13       41, 57
     pin14       49, 65
     P00-P31     0-31, 96-127

     PinGroups   Pins
     -------------------------------
     Odd1        Pin1, Pin3
     Even1       Pin2, Pin4
     All1        Pin1, Pin2, Pin3, Pin4
     Odd2        Pin5, Pin7
     Even2       Pin6, Pin8
     All2        Pin5, Pin6, Pin7, Pin8
     Odd3        Pin7
     Even3       Pin8
     All3        Pin7, Pin8
     Odd4        Pin1
     Even4       Pin2
     All4        Pin1, Pin2
     Odd5        Pin3
     Even5       Pin4
     All5        Pin3, Pin4
     GangBy2     Pin9, Pin10
     GangBy4     Pin11, Pin12
     GangBy8     Pin13, Pin14

   API's Tested:
     Config
       None (tested in viHdviHUT.ut)
     Connect
       VI.Connect
       VI.Disconnect
       VI.ConnectMeasureTrigger 
       VI.DisconnectMeasureTrigger    
     Clamp
       None (tested in viHdviHUT.ut)
     Force
       VI.Force
     Measure
       VI.SetMeasureMethod
       VI.GetMeasureMethod
       VI.InitializeMeasure
       VI.ClearMeasurements
       VI.StartMeasure
       VI.StartMeasureDiff
       VI.ReadMeasureAverage
       VI.ReadMeasureCount
     Ripple
       None (tested in viHdviHUT.ut)   
     Waveform
       None (tested in viHdviHUT.ut and viHdviSyncSSiteHUT.ut)
     Compensation
       None (tested in viHdviHUT.ut)    
     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       VI.Initialize

   Instructions: viHdviSyncMSiteHUT.ut on tester.
     There should be no error messages. All tests must pass.

   Notes: Since DPIN96 can only generate one source sync per instrument and 
     there are mostly two DPIN96 instruments per D10 tester in our labs, I had
     to create two HDVI Sync HUT's. The first HUT is viHdviSyncMSiteHUT that 
     is focusing on testing Sync in multiple sites (one Source Sync pin per
     site on DPIN96 but multiple Destination pins on HDVI). It tests 
     exhaustively on ADC measurements for VFVM, VFVMDiff, VFIM, IFIM, IFVM 
     on non-gang, ganged by 2, ganged by 4, and ganged by 8 with constant force
     voltage or current. The second HUT is viHdviSyncSSiteHUT that is focusing
     on testing the VIS/PAS waveform generation on HDVI odd channels and ADC 
     measurements on the even channels of the odd/even pairs. One sync line 
     from DPIN96 will trigger the VIS/PAS source memory on HDVI odd channels
     and another sync line from DPIN96 will trigger the ADC measurements on 
     HDVI even channels.

AUT's
-----
None


