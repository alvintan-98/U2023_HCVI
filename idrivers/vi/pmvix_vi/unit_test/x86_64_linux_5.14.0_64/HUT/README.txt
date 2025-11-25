
List each EUT, HUT and AUT in this directory separately in this file:

EUT's
-----
1. vis72_viEUT.ut

   Purpose: Test all VI APIs on VIS72, including defaults
   Owner:   Alfred Doorn
   Created: 03/14/2013

   History:
   Date:    Name     Description of change
   ================================================
   03/14/13 AlfredD  Created
   03/09/15 NiekC    Ready for SQA Approval
   03/17/15 AlfredD  Added MeasureDelay test
   03/19/15 AlfredD  Removed SettlingDelay test
   03/25/15 AlfredD  Changed Compensation test 
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   04/01/15 AlfredD  Reworked review comments from LTX. Non system includes <> changed to "".
   04/07/15 NiekC    Updated err file for Wait and WaitForCharge during bus sequences.
   04/09/15 NiekC    Removed required loadboard from EUT.
   05/21/15 NiekC    Fixed PCL MI range value
   06/05/15 NiekC    Updated Defaults and Initialize test to match the correct setting of the Measure Delay property
   06/15/15 NiekC    Fixed error messages in err file (HDVI -> PMVIx)
   06/15/15 NiekC    Added test coverage for connecting from THROUGH to VM and VM to THROUGH.
   05/02/19 ryoung   Added test coverage for VI.InitializeMeasure
   06/11/21 athongkh Added a new test (ForceVAfterWaveformStopped) in the vis72_viSysTrigSSiteHUT
                     as part of the SPR184475 fix.

   Supported Testers: Phoenix
   Required Load Board: NA
   Associated Adapter Board(s): using "my_lb"
   
    API's Tested:
        ExtendedValidation
            
        Defaults
            VI.GetConfigV
            VI.GetConfigI
            VI.GetConfigMode
            VI.GetConnectPath
            VI.GetConnectMode
            VI.GetConnectDZMode
            VI.GetSwitchMode
            VI.GetGateState
            VI.GetMeasureTriggerConnectState
            VI.GetMeasureTriggerSyncRef
            VI.GetSourceTriggerConnectState
            VI.GetSourceTriggerSyncRef
            VI.GetClampImax
            VI.GetClampImin
            VI.GetClampVmax
            VI.GetClampVmin
            VI.GetForceType
            VI.GetForceV
            VI.GetForceI
            VI.GetForceVRange
            VI.GetForceIRange
            VI.GetInvalidMeasureValue
            VI.GetMeasureVRange
            VI.GetMeasureIRange
            VI.GetMeasureSamples
            VI.GetMeasureDelay
            VI.GetMeasureFilterType
            VI.GetMeasureFilterFrequency
            VI.GetMeasureMethod
            VI.GetMeasureType
            VI.GetMeasureMode
            VI.GetTimeout
            VI.ReadAlarms
            VI.ReadDutyCycleCredit
            VI.GetRailVmax
            VI.GetRailVmin
            VI.GetAccuracy

        NoOp
            VI.SetMeasureFilter
            VI.GetMeasureFilterType
            VI.GetMeasureFilterFrequency
            VI.SetSwitchMode
            VI.GetSwitchMode
            VI.SetClampsV
            VI.GetClampVmax
            VI.GetClampVmin
            VI.WaitForCharge
            VI.ReadDutyCycleCredit
            VI.ReadOutputResistance
            VI.SetRailsV
            VI.GetRailVmax
            VI.GetRailVmin
            VI.SetConfig
            VI.GetConfigMode
            VI.GetConfigV
            VI.GetConfigI

        Constraints
            VI.GetConstraints
        
        NegativeTests
            SYS.Connect
            SYS.Disconnect
            SYS.DisconnectAll
            VI.ForceV
            VI.Connect
            VI.Gate
            VI.ConnectMS
            VI.GetMSState
            VI.GetConnectMSMode
            VI.DisconnectMS
            VI.SetGateMode
            VI.GetGateMode
            VI.SetGateTime
            VI.GetGateTime
            VI.ConnectSourceTrigger
            VI.DisconnectSourceTrigger
            VI.GetSourceTriggerConnectState
            VI.GetSourceTriggerSyncRef
            VI.ForceI
            VI.SetClampsI
            VI.SetMeasureSamples
            VI.SetMeasureDelay
            VI.SetSamplesAverageCount
            VI.StartMeasure
            VI.ConnectRipple
            VI.GetRippleConnectPath
            VI.DisconnectRipple
            VI.SetRippleGain
            VI.GetRippleGain
            VI.GetRippleMode
            VI.SetBandwidth
            VI.SetAmmeterCompensation
            VI.SetBandwidthFactors
            VI.GetBandwidth
            VI.GetAmmeterCompensationState
            VI.GetBandwidthFactors
            VI.EnableAutomaticRails
            VI.GetAutoRailsState
            VI.DefineRampWaveform
            VI.LoadWaveform
            VI.SelectWaveform
            VI.PrepareWaveform
            VI.StartWaveform
            VI.StopWaveform
            VI.DeleteWaveform
            VI.DefineTriangleWaveform
            VI.DefineSineWaveform
            VI.DefineWaveform
            VI.GetRailsMode
            VI.MeasureVdiffAverage
            VI.MeasureVdiffSamples
            VI.StartMeasureDiff
            VI.SetGuardDisconnectMode
            VI.GetGuardDisconnectMode
            VI.SetChargeWaitThreshold
            VI.GetChargeWaitThreshold
            VI.SetSource
            VI.GetSource

        ABUSConnect
            SYS.Connect
            VI.GetConnectPath
            VI.GetConnectMode
            VI.GetConnectDZMode
            SYS.GetConnectState
            SYS.Disconnect
            
        ConnectGate
            VI.GetGateState
            VI.GetConnectPath
            VI.GetConnectMode
            VI.Connect
            VI.Gate
            VI.GetGateState
            VI.Disconnect
            
        Connect
            VI.Connect
            VI.GetConnectPath
            VI.GetConnectMode
            VI.Gate
            VI.GetGateState
            VI.ConnectDZ
            VI.SetSwitchMode
            VI.ConnectDZ
            VI.GetConnectDZMode
            VI.GetSwitchMode
            VI.Disconnect
            
        ConnectThrough
            VI.Gate
            VI.GetConnectMode
            VI.GetConnectPath
            VI.Connect
            VI.GetGateState
            VI.Disconnect(pins);
            
        Force
            VI.ForceV
            VI.SetMeasureIRange
            VI.SetClampsI
            VI.GetForceType
            VI.GetForceV
            VI.GetForceVRange
            VI.GetClampImax
            VI.GetClampImin
            VI.GetMeasureIRange
            VI.Gate
            VI.Disconnect
            VI.SetClampsV
            VI.ForceI
            VI.GetForceI
            VI.GetForceIRange
            VI.GetClampVmax
            VI.GetClampVmin
            VI.Force
            VI.SetMeasureVRange
            
        ForceWithIRangeIClamp
            VI.Force
            VI.GetMeasureIRange
            VI.GetClampImax
            VI.GetClampImin
            VI.GetForceVRange
            
        IClamp
            VI.SetMeasureIRange
            VI.SetClampsI
            VI.Force
            

        VFVMCpuTrigger
            VI.SetTimeout
            VI.GetTimeout
            VI.DisconnectMeasureTrigger
            VI.SetInvalidMeasureValue
            VI.GetInvalidMeasureValue
            VI.ClearMeasurements
            VI.Gate
            VI.Connect
            VI.ConnectDZ
            VI.SetBandwidthV
            VI.SetMeasureMethod
            VI.GetMeasureMethod
            VI.SetAccuracy
            VI.GetAccuracy
            VI.Force
            VI.InitializeMeasure
            VI.ReadMeasureCount
            VI.StartMeasure
            VI.Wait
            VI.GetMeasureType
            VI.GetMeasureMode
            VI.GetMeasureVRange
            VI.GetMeasureSamples
            VI.GetMeasureDelay
            VI.GetSamplesAverageCount
            VI.ReadMeasureAverage
            VI.ReadMeasureSamples
            VI.ReadMeasureGanged
            VI.SetMeasureVRange
            VI.SetMeasureSamples

        VFIMCpuTrigger
            VI.SetTimeout
            VI.GetTimeout
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.InitializeMeasure
            VI.SetBandwidthV
            VI.Force
            VI.ClearMeasurements
            VI.StartMeasure
            VI.Wait
            VI.GetMeasureType
            VI.GetMeasureMode
            VI.GetMeasureIRange
            VI.GetMeasureSamples
            VI.GetMeasureDelay
            VI.GetSamplesAverageCount
            VI.ReadMeasureAverage
            VI.ReadMeasureSamples
            VI.SetMeasureIRange
            VI.SetMeasureSamples
            VI.MeasureIAverage
            VI.MeasureISamples
            VI.Disconnect(pins)
            
        IFIMCpuTrigger
            VI.ConnectDZ
            VI.SetTimeout
            VI.GetTimeout
            VI.SetConfigIndependent
            VI.SetConfig
            VI.Connect
            VI.Gate
            VI.InitializeMeasure
            VI.ForceV
            VI.StartMeasure
            VI.Wait
            VI.GetMeasureMode
            VI.ReadMeasureSamples
            VI.SetBandwidthV
            VI.SetMeasureMethod
            VI.GetMeasureMethod
            VI.Force
            VI.GetForceIRange
            VI.GetMeasureIRange
            VI.ReadAlarms
            VI.ClearMeasurements
            VI.GetMeasureType
            VI.GetMeasureSamples
            VI.GetMeasureDelay
            VI.GetSamplesAverageCount
            VI.ReadMeasureAverage
            VI.SetMeasureSamples
            VI.MeasureIAverage
            VI.MeasureISamples
            VI.Disconnect

        IFVMCpuTrigger
            VI.SetTimeout
            VI.GetTimeout
            VI.SetConfigIndependent
            VI.SetConfig
            VI.SetAccuracy
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.InitializeMeasure
            VI.ForceV
            VI.StartMeasure
            VI.Wait
            VI.GetMeasureMode
            VI.ReadMeasureSamples
            VI.SetBandwidthV
            VI.SetMeasureMethod
            VI.GetMeasureMethod
            VI.Force
            VI.ClearMeasurements
            VI.GetMeasureType
            VI.GetMeasureVRange
            VI.GetMeasureSamples
            VI.GetMeasureDelay
            VI.GetSamplesAverageCount
            VI.ReadMeasureAverage
            VI.SetMeasureSamples
            VI.MeasureVAverage
            VI.MeasureVSamples
            VI.Disconnect

        IFRangeChange
            VI.Disconnect
            VI.ForceI
            VI.Connect
            VI.Gate
            VI.GetConnectPath
            VI.GetGateState
            VI.GetForceIRange
            VI.GetForceI
            
        Waveform
            VI.DeleteAllWaveforms
            VI.DefineSineWaveform
            VI.GetWaveformType
            VI.GetWaveformForceType
            VI.GetSineWaveformAmplitude
            VI.GetSineWaveformOffset
            VI.GetSineWaveformPhase
            VI.GetSineWaveformFrequency
            VI.GetWaveformSamples
            VI.Force
            VI.LoadWaveform
            VI.SelectWaveform
            VI.PrepareWaveform
            VI.StartWaveform
            VI.StopWaveform
            VI.DeleteWaveform
            VI.DefineRampWaveform 
            VI.GetRampWaveformStartLevel
            VI.GetRampWaveformStopLevel
            VI.DefineTriangleWaveform 
            VI.GetTriangleWaveformStartLevel
            VI.GetTriangleWaveformPeakLevel
            VI.ForceV
            VI.DefineWaveform 
            VI.SetWaveformRange
            VI.GetWaveformRange
            VI.GetWaveformNames
            
        Compensation
            VI.SetDefaultBandwidth
            VI.GetCompensationVType
            VI.GetCompensationVCload
            VI.SetBandwidthV
            VI.InitializeMeasure
            VI.ForceV
            VI.SetMeasureIRange
            VI.Connect

        Miscellaneous
            VI.SetTimeout
            VI.GetTimeout
            VI.Wait
            VI.ReadAlarms
            VI.ReadDutyCycleCredit
            VI.GetRailVmax
            VI.GetRailVmin
            VI.SetAccuracy
            VI.GetAccuracy

        WaveformWithScope
            VI.Connect
            VI.Gate
            VI.SetMeasureVRange
            VI.Force
            VI.DefineSineWaveform
            VI.GetWaveformType
            VI.GetWaveformForceType
            VI.GetSineWaveformAmplitude
            VI.GetSineWaveformOffset
            VI.GetSineWaveformPhase
            VI.GetSineWaveformFrequency
            VI.GetWaveformSamples
            VI.LoadWaveform
            VI.SetWaveformLoopCount
            VI.GetWaveformLoopCount
            VI.SelectWaveform
            VI.PrepareWaveform
            VI.StartWaveform
            VI.StopWaveform
            VI.DeleteWaveform
            VI.Disconnect
            VI.DefineRampWaveform 
            VI.GetRampWaveformStartLevel
            VI.GetRampWaveformStopLevel
            VI.SetWaveformRange
            VI.GetWaveformRange
            VI.DefineTriangleWaveform 
            VI.GetTriangleWaveformStartLevel
            VI.GetTriangleWaveformPeakLevel
            VI.DefineWaveform 

        VFIMSiteSequence
            VI.SetTimeout
            VI.GetTimeout
            VI.Connect
            VI.Gate
            VI.InitializeMeasure
            VI.SetMeasureMethod
            VI.GetMeasureMethod
            VI.Force
            VI.ClearMeasurements
            VI.StartMeasure
            VI.Wait
            VI.GetMeasureType
            VI.GetMeasureMode
            VI.GetMeasureIRange
            VI.GetMeasureSamples
            VI.GetMeasureDelay
            VI.GetSamplesAverageCount
            VI.ReadMeasureAverage
            VI.ReadMeasureSamples
            VI.SetMeasureIRange
            VI.SetMeasureSamples
            VI.MeasureIAverage
            VI.MeasureISamples
            VI.Disconnect        

        Measure
            VI.InitializeMeasure
            VI.ClearMeasurements
            VI.ReadMeasureCount
            VI.GetInvalidMeasureValue
            VI.SetInvalidMeasureValue
            VI.StartMeasure
            VI.Force
            VI.SetSamplesAverageCount
            VI.SetMeasureSamples
            VI.SetMeasureDelay
            VI.GetMeasureDelay
            VI.GetMeasureSamples
            VI.Wait
            VI.SetAccuracy
            VI.ForceV
            VI.ForceI
            VI.GetSamplesAverageCount
            VI.SetMeasureMethod
            VI.GetMeasureMethod
            
        MeasureDelay
            VI.SetAccuracy
            VI.InitializeMeasure
            VI.ClearMeasurements
            VI.ReadMeasureCount
            VI.GetInvalidMeasureValue
            VI.SetInvalidMeasureValue
            VI.StartMeasure
            VI.Force
            VI.SetSamplesAverageCount
            VI.SetMeasureSamples
            VI.SetMeasureDelay
            VI.GetMeasureDelay
            VI.ForceV
            VI.SetMeasureMethod
            VI.GetMeasureMethod

        MeasureIRangeGang
            VI.SetConfig
            VI.Connect
            VI.Gate
            VI.SetClampsI
            VI.GetConfigV
            VI.GetConfigI
            VI.SetMeasureIRange
            VI.GetMeasureIRange
            VI.ForceV
            VI.Disconnect
            VI.SetConfigIndependent
            VI.SetMeasureMethod
            VI.GetMeasureMethod
        
        Config
            VI.SetConfigIndependent
            VI.SetConfig
            VI.GetConnectMode
            VI.GetConnectDZMode
            VI.GetConfigV
            VI.GetConfigI
            VI.GetForceType
            VI.GetClampImin
            VI.GetClampImax
            VI.GetForceVRange
            VI.GetForceIRange
            VI.GetMeasureVRange
            VI.GetMeasureIRange
            VI.Disconnect
            VI.Gate
            VI.SetDefaultBandwidth        
            
        GangConfig
            VI.SetConfig
            VI.GetConfigV
            VI.GetConfigI
            VI.ForceV
            VI.GetGateState
            VI.GetConnectPath
            VI.SetMeasureIRange
            VI.Connect
            VI.Gate
            VI.Disconnect
            VI.SetConfigIndependent  

        NonScalar
            VI.SetConfigIndependent
            VI.SetSamplesAverageCount
            VI.SetConfig
            VI.GetConfigV
            VI.GetConfigI
            VI.GetForceType
            VI.GetClampImin
            VI.GetClampImax
            VI.GetForceVRange
            VI.GetForceIRange
            VI.GetMeasureVRange
            VI.GetMeasureIRange
            VI.GetForceV
            VI.Connect
            VI.Gate
            VI.StartMeasure
            VI.Wait
            VI.GetMeasureMode
            VI.Disconnect
            VI.ForceI
            VI.ForceV

        SlaveBlocking
            VI.Initialize
            VI.SetConfig
            VI.SetConfigIndependent
            VI.Connect
            VI.ConnectDZ
            VI.Disconnect
            VI.SetClampsI
            VI.Force
            VI.ForceV
            VI.ForceI
            VI.SetBandwidthV
            VI.SetDefaultBandwidth
            VI.DefineTriangleWaveform
            VI.SetWaveformSampleRate(
            VI.LoadWaveform
            VI.SelectWaveform
            VI.PrepareWaveform
            VI.StartWaveform
            VI.StopWaveform
            VI.DeleteWaveform
            VI.ReadAlarms
    
        VFVMDCTest
            VI.ForceV
            VI.Connect
            VI.Gate 
            VI.Disconnect 
            
        Sequencer
            VI.SetTimeout
            VI.GetTimeout
            VI.InitializeMeasure
            VI.SetAccuracy
            VI.ForceV
            VI.SetMeasureIRange
            VI.SetClampsI
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.ClearMeasurements
            VI.StartMeasure
            VI.Disconnect
            VI.GetConnectMode
            VI.GetConnectPath

        Initialize
            VI.GetConfigV
            VI.GetConfigI
            VI.GetConnectMode
            VI.GetConnectDZMode
            VI.GetClampVmax
            VI.GetClampVmin
            VI.GetMeasureFilterFrequency
            VI.ReadDutyCycleCredit
            VI.Force
            VI.Connect
            VI.Gate
            VI.SetAccuracy
            VI.SetMeasureVRange
            VI.SetBandwidthV
            VI.Initialize
            VI.GetConfigMode
            VI.GetRailVmax
            VI.GetRailVmin
            VI.GetConnectPath
            VI.GetSwitchMode
            VI.GetGateState
            VI.GetMeasureTriggerConnectState
            VI.GetSourceTriggerConnectState
            VI.GetMeasureTriggerSyncRef
            VI.GetSourceTriggerSyncRef
            VI.GetClampImax
            VI.GetClampImin
            VI.GetForceI
            VI.GetForceV
            VI.GetCompensationVType
            VI.GetCompensationVCload
            VI.GetMeasureIRange
            VI.GetMeasureSamples
            VI.GetMeasureDelay
            VI.GetMeasureFilterType
            VI.GetInvalidMeasureValue
            VI.ReadAlarms
            VI.GetMeasureVRange
            VI.GetForceVRange
            VI.GetForceIRange
            VI.GetMeasureMethod
            VI.GetMeasureType
            VI.GetTimeout


HUT's
-----
1. vis72_viHUT.ut 

   Purpose: Test all VI APIs on VIS72, including defaults
   Owner:   Alfred Doorn
   Created: 03/14/2013

   History:
   Date:    Name     Description of change
   ================================================
   03/14/13 AlfredD  Created
   03/06/15 AlfredD  Fixed function list in ReadMe
   03/09/15 NiekC    Ready for SQA Approval
   03/25/15 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects
   03/17/15 AlfredD  Added MeasureDelay test
   03/23/15 NiekC    Added samplesize check to TEST_VFVM_CPU_TRIGGER, was commented out
                     Fixed measure delay check after MeasureInitialize in TEST_MEASURE 
   04/01/15 AlfredD  Reworked review comments from LTX. Non system includes <> changed to "".
   05/21/15 NiekC    Fixed PCL MI range value
   06/05/15 NiekC    Updated Defaults and Initialize test to match the correct setting of the Measure Delay property
   12/19/15 athongkh Added the vis72_viHUTLIB.err for HUT negative test.
   08/17/16 tlamson  Updated .una file to use Standard cal
   07/18/17 athongkh Add a test to force voltage with changing irange on site2
                     pin1 to verify the fix for SPR168482.
   01/10/19 tlamson  Added tests for scalar DCTEST.Measure
   05/02/19 ryoung   Updated tests so that any calls to SetSamplesAverageCount happen after 
                     any calls to Initialize or InitializeMeasure since these API's now reset 
                     the samples average count
   02/16/22 wtsu     Add a test to force voltage and do SYS.Connect. Then call DMM.Measure to check the forced voltage value.
   03/22/22 wtsu     Add a test to check that PMVIx/2 supports multiple measurements in 
                     capture memory and readback later in that sequence.
   04/15/22 kwu      Added DxV support in LoadBoardCheck

   Supported Testers: DMDx, DxV
   Required Load Board: Osprey(979-1574) on DMDx and SQA DxV fixture #2(979-2014) on DxV using HAWK72 HUT Loopback finger board 974-1539-00F00_BA
   Associated Adapter Board(s): using "my_lb"
            
     HAWK          Unison        Resistor
     Channels      Channels      Values
     -------------------------------------
     50, 44        51, 45        1 M Ohms, 0.1 uF
     51, 45        52, 46        200k Ohms
     52, 46        53, 47        20k Ohms
     53, 47        54, 48        2000 Ohms
     54, 48        55, 49        200 Ohms
     55, 49        56, 50        16 Ohms (ganged by 1)
     40-41, 42-43  41-42, 43-44  8 Ohms (ganged by 2)
     16-19, 20-23  17-20, 21-24  4 Ohms (ganged by 4)
     64-71, 56-63  65-72, 57-64  2 Ohms (ganged by 8)
     00-15, 25-39  01-16, 25-40  1 Ohms (ganged by 16)

     Pins        Unison Channels
     -------------------------------
     Pin1        51, 45
     Pin2        52, 46
     Pin3        53, 47
     Pin4        54, 48
     Pin5        55, 49
     Pin6        56, 50
     pin9        41-42, 43-44
     pin11       17-20, 21-24
     pin13       65-72, 57-64
     pin14       01-16, 25-40

     PinGroups   Pins
     -------------------------------
     Odd1        Pin1, Pin3
     Even1       Pin2, Pin4
     All1        Pin1, Pin2, Pin3, Pin4
     Odd2        Pin5
     Even2       Pin6
     All2        Pin5, Pin6
     Odd4        Pin1
     Even4       Pin2
     All4        Pin1, Pin2
     Odd5        Pin3
     Even5       Pin4
     All5        Pin3, Pin4
     GangBy2     Pin9
     GangBy4     Pin11
     GangBy8     Pin13
     GangBy16    Pin14


    API's Tested:
        ExtendedValidation
            
        Defaults
            VI.GetConfigV
            VI.GetConfigI
            VI.GetConfigMode
            VI.GetConnectPath
            VI.GetConnectMode
            VI.GetConnectDZMode
            VI.GetSwitchMode
            VI.GetGateState
            VI.GetMeasureTriggerConnectState
            VI.GetMeasureTriggerSyncRef
            VI.GetSourceTriggerConnectState
            VI.GetSourceTriggerSyncRef
            VI.GetClampImax
            VI.GetClampImin
            VI.GetClampVmax
            VI.GetClampVmin
            VI.GetForceType
            VI.GetForceV
            VI.GetForceI
            VI.GetForceVRange
            VI.GetForceIRange
            VI.GetInvalidMeasureValue
            VI.GetMeasureVRange
            VI.GetMeasureIRange
            VI.GetMeasureSamples
            VI.GetMeasureDelay
            VI.GetMeasureFilterType
            VI.GetMeasureFilterFrequency
            VI.GetMeasureMethod
            VI.GetMeasureType
            VI.GetMeasureMode
            VI.GetTimeout
            VI.ReadAlarms
            VI.ReadDutyCycleCredit
            VI.GetRailVmax
            VI.GetRailVmin
            VI.GetAccuracy

        Constraints
            VI.GetConstraints

        Connect
            VI.Connect
            VI.GetConnectPath
            VI.GetConnectMode
            VI.Gate
            VI.GetGateState
            VI.ConnectDZ
            VI.SetSwitchMode
            VI.ConnectDZ
            VI.GetConnectDZMode
            VI.GetSwitchMode
            VI.Disconnect
            
        Force
            VI.ForceV
            VI.SetMeasureIRange
            VI.SetClampsI
            VI.GetForceType
            VI.GetForceV
            VI.GetForceVRange
            VI.GetClampImax
            VI.GetClampImin
            VI.GetMeasureIRange
            VI.Gate
            VI.Disconnect
            VI.SetClampsV
            VI.ForceI
            VI.GetForceI
            VI.GetForceIRange
            VI.GetClampVmax
            VI.GetClampVmin
            VI.Force
            VI.SetMeasureVRange
            
        ForceWithIRangeIClamp
            VI.Force
            VI.GetMeasureIRange
            VI.GetClampImax
            VI.GetClampImin
            VI.GetForceVRange
            
        Loadboard
            VI.SetTimeout
            VI.GetTimeout
            VI.GetConfigI
            VI.SetConfigIndependent
            VI.SetConfig
            VI.InitializeMeasure
            VI.SetAccuracy
            VI.ForceV
            VI.SetMeasureIRange
            VI.SetClampsI
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.SetMeasureMethod
            VI.GetForceV
            VI.ClearMeasurements
            VI.SetMeasureSamples
            VI.SetMeasureDelay
            VI.SetSamplesAverageCount
            VI.StartMeasure
            VI.Wait
            VI.GetAccuracy
            VI.GetMeasureType
            VI.ReadMeasureCount
            VI.ReadMeasureAverage
            VI.GetMeasureIRange
            VI.Disconnect

        LoadboardClamp
            VI.SetTimeout
            VI.GetTimeout
            VI.SetConfigIndependent
            VI.SetConfig
            VI.InitializeMeasure
            VI.SetAccuracy
            VI.ForceV
            VI.SetMeasureIRange
            VI.SetClampsI
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.SetMeasureMethod
            VI.GetForceV
            VI.ClearMeasurements
            VI.SetMeasureSamples
            VI.SetMeasureDelay
            VI.SetSamplesAverageCount
            VI.StartMeasure
            VI.Wait
            VI.GetMeasureIRange
            VI.GetMeasureType
            VI.GetAccuracy
            VI.ReadMeasureCount
            VI.ReadMeasureAverage
            VI.Disconnect
            
        TEST_SEQUENCER
            VI.SetTimeout
            VI.GetTimeout
            VI.InitializeMeasure
            VI.SetAccuracy
            VI.ForceV
            VI.SetMeasureIRange
            VI.SetClampsI
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.ClearMeasurements
            VI.StartMeasure
            VI.Disconnect
            VI.GetConnectMode
            VI.GetConnectPath
            VI.ReadMeasureSamples        

        VFVMCpuTrigger
            VI.SetTimeout
            VI.GetTimeout
            VI.DisconnectMeasureTrigger
            VI.SetInvalidMeasureValue
            VI.GetInvalidMeasureValue
            VI.ClearMeasurements
            VI.Gate
            VI.Connect
            VI.ConnectDZ
            VI.SetBandwidthV
            VI.SetMeasureMethod
            VI.GetMeasureMethod
            VI.SetAccuracy
            VI.GetAccuracy
            VI.Force
            VI.InitializeMeasure
            VI.ReadMeasureCount
            VI.StartMeasure
            VI.Wait
            VI.GetMeasureType
            VI.GetMeasureMode
            VI.GetMeasureVRange
            VI.GetMeasureSamples
            VI.GetMeasureDelay
            VI.GetSamplesAverageCount
            VI.ReadMeasureAverage
            VI.ReadMeasureSamples
            VI.ReadMeasureGanged
            VI.SetMeasureVRange
            VI.SetMeasureSamples

        VFIMCpuTrigger
            VI.SetTimeout
            VI.GetTimeout
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.InitializeMeasure
            VI.SetBandwidthV
            VI.Force
            VI.ClearMeasurements
            VI.StartMeasure
            VI.Wait
            VI.GetMeasureType
            VI.GetMeasureMode
            VI.GetMeasureIRange
            VI.GetMeasureSamples
            VI.GetMeasureDelay
            VI.GetSamplesAverageCount
            VI.ReadMeasureAverage
            VI.ReadMeasureSamples
            VI.SetMeasureIRange
            VI.SetMeasureSamples
            VI.MeasureIAverage
            VI.MeasureISamples
            VI.Disconnect(pins)
            
        Waveform
            VI.DefineSineWaveform
            VI.GetWaveformType
            VI.GetWaveformForceType
            VI.GetSineWaveformAmplitude
            VI.GetSineWaveformOffset
            VI.GetSineWaveformPhase
            VI.GetSineWaveformFrequency
            VI.GetWaveformSamples
            VI.Force
            VI.LoadWaveform
            VI.SelectWaveform
            VI.PrepareWaveform
            VI.StartWaveform
            VI.StopWaveform
            VI.DeleteWaveform
            VI.DefineRampWaveform 
            VI.GetRampWaveformStartLevel
            VI.GetRampWaveformStopLevel
            VI.SetWaveformSampleRate
            VI.GetWaveformSampleRate
            VI.DefineTriangleWaveform 
            VI.GetTriangleWaveformStartLevel
            VI.GetTriangleWaveformPeakLevel
            VI.ForceV
            VI.DefineWaveform 
            VI.SetWaveformRange
            VI.GetWaveformRange
            VI.GetWaveformNames
            VI.DeleteAllWaveforms
            
        Compensation
            VI.SetDefaultBandwidth
            VI.GetCompensationVType
            VI.GetCompensationVCload
            VI.SetBandwidthV

        Miscellaneous
            VI.SetTimeout
            VI.GetTimeout
            VI.Wait
            VI.ReadAlarms
            VI.ReadDutyCycleCredit
            VI.GetRailVmax
            VI.GetRailVmin
            VI.SetAccuracy
            VI.GetAccuracy

        WaveformWithScope
            VI.Connect
            VI.Gate
            VI.SetMeasureVRange
            VI.Force
            VI.DefineSineWaveform
            VI.GetWaveformType
            VI.GetWaveformForceType
            VI.GetSineWaveformAmplitude
            VI.GetSineWaveformOffset
            VI.GetSineWaveformPhase
            VI.GetSineWaveformFrequency
            VI.GetWaveformSamples
            VI.LoadWaveform
            VI.GetWaveformSampleRate
            VI.GetWaveformLoopCount
            VI.SetWaveformLoopCount
            VI.SelectWaveform
            VI.PrepareWaveform
            VI.StartWaveform
            VI.StopWaveform
            VI.DeleteWaveform
            VI.Disconnect
            VI.DefineRampWaveform 
            VI.GetRampWaveformStartLevel
            VI.GetRampWaveformStopLevel
            VI.SetWaveformRange
            VI.GetWaveformRange
            VI.SetWaveformSampleRate
            VI.DefineTriangleWaveform 
            VI.GetTriangleWaveformStartLevel
            VI.GetTriangleWaveformPeakLevel
            VI.DefineWaveform 

        VFIMSiteSequence
            VI.SetTimeout
            VI.GetTimeout
            VI.Connect
            VI.Gate
            VI.InitializeMeasure
            VI.SetMeasureMethod
            VI.GetMeasureMethod
            VI.Force
            VI.ClearMeasurements
            VI.StartMeasure
            VI.Wait
            VI.GetMeasureType
            VI.GetMeasureMode
            VI.GetMeasureIRange
            VI.GetMeasureSamples
            VI.GetMeasureDelay
            VI.GetSamplesAverageCount
            VI.ReadMeasureAverage
            VI.ReadMeasureSamples
            VI.SetMeasureIRange
            VI.SetMeasureSamples
            VI.MeasureIAverage
            VI.MeasureISamples
            VI.Disconnect        

        Measure
            VI.InitializeMeasure
            VI.ClearMeasurements
            VI.ReadMeasureCount
            VI.GetInvalidMeasureValue
            VI.SetInvalidMeasureValue
            VI.StartMeasure
            VI.Force
            VI.SetSamplesAverageCount
            VI.SetMeasureSamples
            VI.SetMeasureDelay
            VI.GetMeasureDelay
            VI.GetMeasureSamples
            VI.Wait
            VI.SetAccuracy
            VI.ForceV
            VI.ForceI
            VI.GetSamplesAverageCount
            VI.SetMeasureMethod
            VI.GetMeasureMethod
            VI.SetMeasureFilter
            
        InvalidMeasure
            VI.ReadAlarms
            VI.SetAccuracy
            VI.ForceV
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.InitializeMeasure
            VI.ClearMeasurements
            VI.SetMeasureSamples
            VI.SetInvalidMeasureValue
            VI.SetMeasureIRange
            VI.SetClampsI
            VI.GetClampImax
            VI.GetMeasureIRange
            VI.SetMeasureVRange
            VI.MeasureVAverage
            VI.MeasureVSamples
            VI.Disconnect

        AlarmsDps
            VI.ReadAlarms
            VI.SetAccuracy
            VI.SetClampsI
            VI.ForceV
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.InitializeMeasure
            VI.ClearMeasurements
            VI.SetMeasureSamples
            VI.MeasureIAverage
            VI.Disconnect
            VI.SetInvalidMeasureValue        
        
        ConfigIndependent
            VI.SetConfigIndependent
            VI.ReadAlarms
            VI.InitializeMeasure
            VI.ClearMeasurements
            VI.SetAccuracy
            VI.ForceV
            VI.SetConfig
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.SetMeasureSamples
            VI.SetClampsI
            VI.SetMeasureVRange
            VI.MeasureVAverage
            VI.SetMeasureIRange
            VI.MeasureIAverage
            VI.Disconnect
            VI.SetInvalidMeasureValue        
        
        AdcError
            VI.SetSamplesAverageCount
            VI.ReadAlarms
            VI.InitializeMeasure
            VI.ClearMeasurements
            VI.SetAccuracy
            VI.ForceV
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.SetMeasureSamples
            VI.MeasureVAverage
            VI.Disconnect        
        
        Bypass
            VI.SetTimeout
            VI.GetTimeout
            VI.ForceV
            VI.InitializeMeasure 
            VI.SetMeasureMethod
            VI.SetMeasureSamples
            VI.SetMeasureDelay
            VI.SetSamplesAverageCount
            VI.Gate
            VI.Connect
            VI.ConnectDZ
            VI.ClearMeasurements
            VI.ReadMeasureCount
            VI.MeasureVAverage
            VI.SetMeasureIRange
            VI.GetConnectPath
            VI.GetGateState
            VI.Disconnect        
        
        MeasureAsynchronous
            VI.SetTimeout
            VI.GetTimeout
            VI.SetAccuracy
            VI.ForceV
            VI.ForceI
            VI.InitializeMeasure
            VI.ClearMeasurements
            VI.GetMeasureSamples
            VI.SetMeasureSamples
            VI.SetSamplesAverageCount
            VI.StartMeasure
            VI.Wait        
        
        WaveMeasWithInternalTrigger
            VI.SetTimeout
            VI.InitializeMeasure
            VI.SetAccuracy
            VI.ForceV
            VI.DefineRampWaveform
            VI.SetWaveformSampleRate
            VI.SetWaveformLoopCount
            VI.LoadWaveform
            VI.SelectWaveform
            VI.PrepareWaveform
            VI.GetWaveformRange
            VI.GetWaveformSampleRate
            VI.GetWaveformLoopCount
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.ClearMeasurements
            VI.SetMeasureVRange
            VI.SetMeasureSamples
            VI.SetMeasureDelay
            VI.SetClampsI
            VI.StartMeasure
            VI.Wait
            VI.StartWaveform
            VI.MeasureVSamples
            VI.Disconnect
            VI.StopWaveform
            VI.DeleteAllWaveforms 
            VI.SetMeasureIRange        
        
        Config
            VI.SetConfigIndependent
            VI.SetConfig
            VI.GetConnectMode
            VI.GetConnectDZMode
            VI.GetConfigV
            VI.GetConfigI
            VI.GetForceType
            VI.GetClampImin
            VI.GetClampImax
            VI.GetForceVRange
            VI.GetForceIRange
            VI.GetMeasureVRange
            VI.GetMeasureIRange
            VI.Disconnect
            VI.Gate
            VI.SetDefaultBandwidth 

        VFVMDCTest
            VI.ForceV
            VI.Connect
            VI.Gate
            VI.Disconnect
            
        MeasureDelay
            VI.GetSamplesAverageCount
            VI.GetMeasureSamples
            VI.InitializeMeasure
            VI.ClearMeasurements
            VI.ReadMeasureCount
            VI.GetInvalidMeasureValue
            VI.SetInvalidMeasureValue
            VI.Force
            VI.SetAccuracy
            VI.SetMeasureDelay
            VI.SetSamplesAverageCount
            VI.SetMeasureSamples
            VI.StartMeasure
            VI.Wait
            VI.GetMeasureDelay
            VI.Gate
            VI.Disconnect
            VI.SetMeasureMethod
            VI.SetTimeout
            
        Initialize
            VI.GetConfigV
            VI.GetConfigI
            VI.GetConnectMode
            VI.GetConnectDZMode
            VI.GetClampVmax
            VI.GetClampVmin
            VI.GetMeasureFilterFrequency
            VI.ReadDutyCycleCredit
            VI.Force
            VI.Connect
            VI.Gate
            VI.SetAccuracy
            VI.SetMeasureVRange
            VI.SetBandwidthV
            VI.Initialize
            VI.GetConfigMode
            VI.GetRailVmax
            VI.GetRailVmin
            VI.GetConnectPath
            VI.GetSwitchMode
            VI.GetGateState
            VI.GetMeasureTriggerConnectState
            VI.GetSourceTriggerConnectState
            VI.GetMeasureTriggerSyncRef
            VI.GetSourceTriggerSyncRef
            VI.GetClampImax
            VI.GetClampImin
            VI.GetForceI
            VI.GetForceV
            VI.GetCompensationVType
            VI.GetCompensationVCload
            VI.GetMeasureIRange
            VI.GetMeasureSamples
            VI.GetMeasureDelay
            VI.GetMeasureFilterType
            VI.GetInvalidMeasureValue
            VI.ReadAlarms
            VI.GetMeasureVRange
            VI.GetForceVRange
            VI.GetForceIRange
            VI.GetMeasureMethod
            VI.GetMeasureType
            VI.GetTimeout
            
        PowerOverload
            VI.ForceV
            VI.SetClampsI
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.Disconnect

        ABUSConnection
            SYS.Connect
            SYS.Disconnect

        ContinuousStartMeasure
            VI.SetMeasureSamples
            VI.StartMeasure
            VI.ReadMeasureCount
            VI.ReadMeasureSamples
                        
2. vis72_viFiHUT.ut 

   Purpose: Test all VI APIs Which need FI on VIS72
   Owner:   Alfred Doorn
   Created: 03/14/2013

   History:
   Date:    Name     Description of change
   ================================================
   03/14/13 AlfredD  Created
   03/06/15 AlfredD  Fixed function list in ReadMe
   03/09/15 NiekC    Ready for SQA Approval
   04/01/15 AlfredD  Reworked review comments from LTX. Non system includes <> changed to "".
   08/17/16 tlamson  Updated .una file to use Standard cal
   01/10/19 tlamson  Added tests for scalar DCTEST.Measure
   04/15/22 kwu      Added DxV support in LoadBoardCheck
   
   Supported Testers: DMDx, DxV
   Required Load Board: Osprey(979-1574) on DMDx and SQA DxV fixture #2(979-2014) on DxV using HAWK72 HUT Loopback finger board 974-1539-00F00_BA
   Associated Adapter Board(s): using "my_lb"
   
     HAWK          Unison        Resistor
     Channels      Channels      Values
     -------------------------------------
     40, 43        41, 44        8 Ohms (pcl1)
     41, 42        42, 43        8 Ohms (dps1)
     68-79, 60-61  69-70, 61-62  2 Ohms (dps1)
     64-67, 56-69  65-68, 57-60  2 Ohms (dps2)
     04-13, 25-37  05-14, 29-38  1 Ohms (pcl4)
     00-03, 25-39  01-04, 25-28  1 Ohms (dps4)
     16, 20        17, 21        4 Ohms
     17, 21        18, 22        4 Ohms

     Pins        Unison Channels
     -------------------------------
     pcl1        41, 44
     dps1        42, 43
     dps1        69-70, 61-62
     dps2        65-68, 57-60
     pcl4        05-14, 29-38
     dps4        01-04, 25-28
     dpsVm       17, 21
     dpsTest     18, 22

    API's Tested:
        GateDisable
            VI.InitializeMeasure
            
        ConnectVM
            VI.SetTimeout
            VI.GetTimeout
            VI.Gate
            VI.Disconnect
            VI.InitializeMeasure 
            VI.SetMeasureMethod
            VI.SetMeasureSamples
            VI.SetMeasureDelay
            VI.SetSamplesAverageCount
            VI.SetMeasureVRange
            VI.Connect
            VI.ConnectDZ
            VI.ClearMeasurements
            VI.ReadMeasureCount
            VI.MeasureVAverage
            VI.SetMeasureIRange
            VI.SetClampsI
            VI.ForceV
            VI.MeasureIAverage
            
        IFRangeChange
            VI.Disconnect
            VI.ForceI
            VI.Connect
            VI.Gate
            VI.GetConnectPath
            VI.GetGateState
            VI.GetForceIRange
            VI.GetForceI
        
        DPSDisable
            VI.ConnectDZ
            VI.Disconnect
            VI.Force
            VI.SetBandwidthV
            VI.SetAccuracy
            VI.SetSamplesAverageCount
            VI.SetMeasureSamples
            VI.Gate
            VI.ForceI
            VI.Connect
            VI.ForceV
            VI.MeasureIAverage
            VI.MeasureVAverage
            VI.ReadAlarms
            
        IFIMCpuTrigger
            VI.SetTimeout
            VI.GetTimeout
            VI.InitializeMeasure
            VI.ClearMeasurements
            VI.SetConfigIndependent
            VI.SetConfig
            VI.Connect
            VI.Gate
            VI.SetSamplesAverageCount
            VI.SetMeasureSamples
            VI.ForceV
            VI.StartMeasure
            VI.Wait
            VI.GetMeasureMode
            VI.ReadMeasureSamples
            VI.SetBandwidthV
            VI.SetMeasureMethod
            VI.GetMeasureMethod
            VI.ReadAlarms
            VI.Force
            VI.ReadMeasureAverage
            VI.GetMeasureSamples
            VI.MeasureIAverage
            VI.MeasureISamples
            VI.Disconnect
        
        IFVMCpuTrigger
            VI.SetTimeout
            VI.GetTimeout
            VI.SetConfigIndependent
            VI.SetConfig
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.InitializeMeasure
            VI.ForceV
            VI.StartMeasure
            VI.Wait
            VI.GetMeasureMode
            VI.ReadMeasureSamples
            VI.SetBandwidthV
            VI.SetMeasureMethod
            VI.GetMeasureMethod
            VI.Force
            VI.ReadAlarms
            VI.ClearMeasurements
            VI.ReadMeasureAverage
            VI.SetMeasureSamples
            VI.GetMeasureSamples
            VI.MeasureVAverage
            VI.MeasureVSamples
            VI.Disconnect
            
        AlarmsCheck
            VI.SetConfigIndependent
            VI.SetConfig
            VI.InitializeMeasure
            VI.SetBandwidthV
            VI.ForceV
            VI.SetClampsI
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.StartMeasure
            VI.Wait
            VI.ReadMeasureSamples
            VI.ForceI
            VI.Force
            VI.Disconnect        
        
        AlarmsPcl
            VI.ReadAlarms
            VI.SetConfigIndependent
            VI.SetConfig
            VI.InitializeMeasure
            VI.SetBandwidthV
            VI.ForceV
            VI.SetClampsI
            VI.Connect
            VI.ConnectDZ
            VI.Gate
            VI.StartMeasure
            VI.Wait
            VI.ReadMeasureSamples
            VI.ForceI
            VI.MeasureVAverage
            VI.MeasureIAverage
            VI.GetGateState
            VI.GetConnectPath
            VI.Force
            VI.Disconnect

HUT's
-----
3. vis72_viSysTrigSSiteHUT.ut 

   Purpose: Test all VI APIs on VIS72 with triggers
   Owner:   Alfred Doorn
   Created: 03/14/2013

   History:
   Date:    Name     Description of change
   ================================================
   03/14/13 AlfredD  Created
   03/09/15 NiekC    Ready for SQA Approval
   04/01/15 AlfredD  Reworked review comments from LTX. Non system includes <> changed to "".
   04/09/15 NiekC    Fixed fail. Set FV 0V to init both measure and source pins
                     Also restore FV 0V at the end of the FVMVCpuTrigger_FV_During_MV to prevent future problems
   04/13/15 AlfredD  VFVMRampWaveform extended and MeasureTriggerTest added to test ERT157491. 
   04/14/15 NiekC    Restored my fixes from 04/09 and made some small fixes to make the test stable.
   04/22/15 AlfredD  Change MeasureTriggerTest according Firmware version 4.10
   04/23/15 AlfredD  VFVMRampWaveform sampleAvgCount loop enabled again.
   04/24/15 AlfredD  MeasureTriggerTest extended with test for ERT157154. StartTrigger single shot.
   06/12/15 AlfredD  Added MeasureTriggerStepTest to test ERT158491. To less triggers to perform all samples.
   04/15/22 kwu      Added DxV support in LoadBoardCheck
   07/12/22 azunino  SPR187799 Updated so SYS.GenerateTrigger() is in context
                     of SYS.ConnectSyncRef() and SYS.DisconnectSyncRef()

   Supported Testers: DMDx, DxV
   Required Load Board: Osprey(979-1574) on DMDx and SQA DxV fixture #2(979-2014) on DxV using HAWK72 HUT Loopback finger board 974-1539-00F00_BA
   Associated Adapter Board(s): using "my_lb"

     HAWK          Unison        Resistor
     Channels      Channels      Values
     -------------------------------------
     40            41            8 Ohms (Meas1)
     41            42            8 Ohms (Source1)
     42            43            8 Ohms (Meas2)
     43            44            8 Ohms (Source2)
     16            17            4 Ohms (Meas3)
     18            19            4 Ohms (Source3)
     20            21            4 Ohms (Meas4)
     22            23            4 Ohms (Source4)
     56            57            2 Ohms (Meas5)
     60            61            2 Ohms (Source5)
     64            65            2 Ohms (Meas6)
     68            69            2 Ohms (Source6)
     00            01            1 Ohms (Meas7)
     08            09            1 Ohms (Source7)
     24            25            1 Ohms (Meas8)
     32            33            1 Ohms (Source8)

     Pins        Unison Channels
     -------------------------------
     PwrPinM1    41
     PwrPinS1    42
     PwrPinM2    43
     PwrPinS2    44
     PwrPinM3    17
     PwrPinS3    19
     PwrPinM4    21
     PwrPinS4    23
     PwrPinM5    57
     PwrPinS5    61
     PwrPinM6    65
     PwrPinS6    69
     PwrPinM7    1
     PwrPinS7    9
     PwrPinM8    25
     PwrPinS8    33

    API's Tested:
        VFVMRampWaveform
            VI.SetMeasureMethod
            VI.SetTimeout
            VI.SetAccuracy
            VI.Gate
            VI.SetInvalidMeasureValue
            VI.InitializeMeasure
            VI.Force
            VI.Connect
            VI.ConnectDZ
            VI.DefineRampWaveform
            VI.SetWaveformRange
            VI.LoadWaveform
            VI.SetWaveformSampleRate
            VI.ConnectSourceTrigger
            VI.ConnectMeasureTrigger
            VI.GetSourceTriggerConnectState
            VI.GetSourceTriggerSyncRef
            VI.GetMeasureTriggerConnectState
            VI.GetMeasureTriggerSyncRef
            VI.SelectWaveform
            VI.PrepareWaveform
            VI.StartWaveform
            VI.StartMeasure
            VI.Wait
            VI.ReadMeasureCount
            VI.ReadMeasureSamples
            VI.ReadMeasureAverage
            VI.ClearMeasurements
            VI.DisconnectSourceTrigger
            VI.DisconnectMeasureTrigger
            VI.StopWaveform
            VI.Disconnect
            VI.DeleteWaveform
            
        VFVMTriangleWaveform
            VI.SetAccuracy
            VI.SetMeasureMethod
            VI.SetTimeout
            VI.Gate
            VI.SetInvalidMeasureValue
            VI.InitializeMeasure
            VI.Force
            VI.Connect
            VI.DefineTriangleWaveform
            VI.SetWaveformRange
            VI.LoadWaveform
            VI.SetWaveformSampleRate
            VI.ConnectSourceTrigger
            VI.ConnectMeasureTrigger
            VI.GetSourceTriggerConnectState
            VI.GetSourceTriggerSyncRef
            VI.GetMeasureTriggerConnectState
            VI.GetMeasureTriggerSyncRef
            VI.SelectWaveform
            VI.PrepareWaveform
            VI.StartWaveform
            VI.StartMeasure
            VI.Wait
            VI.ReadMeasureCount
            VI.ReadMeasureSamples
            VI.ReadMeasureAverage
            VI.ClearMeasurements
            VI.DisconnectSourceTrigger
            VI.DisconnectMeasureTrigger
            VI.StopWaveform
            VI.Disconnect
            VI.DeleteWaveform

        VFVMSineWaveform
            VI.SetAccuracy
            VI.SetMeasureMethod
            VI.SetTimeout
            VI.Gate
            VI.SetInvalidMeasureValue
            VI.InitializeMeasure
            VI.Force
            VI.Connect
            VI.DefineSineWaveform
            VI.SetWaveformRange
            VI.LoadWaveform
            VI.SetWaveformSampleRate
            VI.ConnectSourceTrigger
            VI.ConnectMeasureTrigger
            VI.GetSourceTriggerConnectState
            VI.GetSourceTriggerSyncRef
            VI.GetMeasureTriggerConnectState
            VI.GetMeasureTriggerSyncRef
            VI.SelectWaveform
            VI.PrepareWaveform
            VI.StartWaveform
            VI.StartMeasure
            VI.Wait
            VI.ReadMeasureCount
            VI.ReadMeasureSamples
            VI.ReadMeasureAverage
            VI.ClearMeasurements
            VI.DisconnectSourceTrigger
            VI.DisconnectMeasureTrigger
            VI.StopWaveform
            VI.Disconnect
            VI.DeleteWaveform

        VFVMArbitraryWaveform
            VI.SetAccuracy
            VI.SetMeasureMethod
            VI.SetTimeout
            VI.Gate
            VI.SetInvalidMeasureValue
            VI.InitializeMeasure
            VI.Force
            VI.Connect
            VI.DefineWaveform 
            VI.SetWaveformRange
            VI.LoadWaveform
            VI.SetWaveformSampleRate
            VI.ConnectSourceTrigger
            VI.ConnectMeasureTrigger
            VI.GetSourceTriggerConnectState
            VI.GetSourceTriggerSyncRef
            VI.GetMeasureTriggerConnectState
            VI.GetMeasureTriggerSyncRef
            VI.SelectWaveform
            VI.PrepareWaveform
            VI.StartWaveform
            VI.StartMeasure
            VI.Wait
            VI.ReadMeasureCount
            VI.ReadMeasureSamples
            VI.ReadMeasureAverage
            VI.ClearMeasurements
            VI.DisconnectSourceTrigger
            VI.DisconnectMeasureTrigger
            VI.StopWaveform
            VI.Disconnect
            VI.DeleteWaveform
            
        VFVMIMStaticSyncEventTimer
            VI.SetAccuracy
            VI.Gate
            VI.SetInvalidMeasureValue
            VI.InitializeMeasure
            VI.Force
            VI.Connect
            VI.ConnectDZ
            VI.ConnectMeasureTrigger
            VI.GetMeasureTriggerConnectState
            VI.GetMeasureTriggerSyncRef
            VI.ClearMeasurements
            VI.SetMeasureDelay
            VI.StartMeasure
            VI.SetMeasureSamples
            VI.Wait
            VI.ReadMeasureCount
            VI.ReadMeasureAverage
            VI.DisconnectMeasureTrigger
            VI.Disconnect

        MeasureTriggerTest
            VI.ConnectMeasureTrigger
            VI.SetAccuracy
            VI.StartMeasure
            VI.DisconnectMeasureTrigger
            VI.ReadMeasureCount
            VI.ReadMeasureSamples
            VI.ReadMeasureAverage

        MeasureTriggerStepTest
            VI.ConnectMeasureTrigger
            VI.SetAccuracy
            VI.StartMeasure
            VI.DisconnectMeasureTrigger
            VI.ReadMeasureCount
            VI.ReadMeasureSamples
            VI.ReadMeasureAverage


AUT's
-----
None


