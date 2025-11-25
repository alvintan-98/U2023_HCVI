List each HUT and AUT in this directory separately in this file:

EUT's
-----
1. viAT1xApiTestEUT.ut

   Purpose: Test all supported AT1x VI APIs on DMDx testers, including defaults
   Owner:   Anatoly Yurtsev, Denise Nguyen, Niraj Rangwala
   Created: 04/01/2017

   History:
   Date:    Name       Description of change
   ================================================
   04/25/2017 dnguyen  Created

   Supported Tester Model: provided unison_config file with DMDx-AT1x simulator
        Required HW: None
        Required Load Board Name: None
        Associated Adapter Board: lb2
        Simulation Supported: Yes.

   API's Positive Tests:
     Initialization
       VI.Initialize

     Connect
       VI.Connect
       VI.Disconnect
       VI.GetConnectPath
       VI.GetConnectMode
       VI.GetConnectDZMode
       VI.GetGateState
       VI.GetSwitchMode
     Trigger
       VI.ConnectMeasureTrigger
       VI.DisconnectMeasureTrigger
       VI.GetMeasureTriggerConnectState
       VI.GetMeasureTriggerSyncRef
     Clamps
       VI.SetClampsI
       VI.SetClampsV
     Force
       VI.Force
       VI.ForceV
       VI.GetForceV
       VI.GetForceVRange
       VI.GetForceType
     Measure
       VI.ClearMeasurements
       VI.GetInvalidMeasureValue
       VI.GetMeasureDelay
       VI.GetMeasureFilterType
       VI.GetMeasureIRange
       VI.GetMeasureMethod
       VI.GetMeasureMode
       VI.GetMeasureSamples
       VI.GetMeasureType
       VI.GetSamplesAverageCount
       VI.InitializeMeasure
       VI.MeasureIAverage
       VI.MeasureISamples
       VI.ReadMeasureAverage
       VI.ReadMeasureCount
       VI.ReadMeasureSamples
       VI.ReadMeasureWaveform
       VI.ReadMeasureWaveformCount
       VI.ReadLeakageResults
       VI.SetInvalidMeasureValue
       VI.SetMeasureDelay
       VI.SetMeasureSamples
       VI.StartMeasure
     Transient Detect
       VI.DisableTransientDetect
       VI.EnableTransientDetect
       VI.GetTransientEnable
       VI.GetTransientHighLimit
       VI.GetTransientLowLimit
       VI.GetTransientMode
       VI.GetTransientType
       VI.SetTransientLimits           
     Miscellaneous
       VI.EnableAutomaticRails
       VI.GetAccuracy
       VI.GetConstraints
       VI.GetRailsMode
       VI.GetRailVmax
       VI.GetRailVmin
       VI.GetTimeout
       VI.ReadAlarms
       VI.ReadOutputResistance
       VI.SetAccuracy
       VI.SetRailsV
       VI.SetTimeout
       VI.Wait
     Sequence Definition
       VI.AddWavelet
       VI.DefineSequence
       VI.DeleteAllSequences
       VI.DeleteSequence
       VI.EndSequence
       VI.GetSequenceNames
       VI.GetWaveletCount
       VI.GetWaveletSettings
     Sequence Control
       VI.StartSequence
       VI.stopSequence    
     Notes: there are also tests for API that AT1x do not support but will not fault, and also there are tests for not supported APIs
     to make sure it produces the corrected error messages   
   Negative Tests:
     Include all negative tests that will be created errors in viAT1xApiTestEUT.err
   Limitations: None

   Instructions: run viAT1xApiTestEUT.ut on simulator
     There should be no error messages. All tests must pass including the negative tests


