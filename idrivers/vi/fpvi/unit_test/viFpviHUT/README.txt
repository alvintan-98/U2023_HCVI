
HUT's
--------------
viFpviHUT.ut

    Purpose: Test the VI APIs on FPVI.
             Note that the test of the defaults, the negative test, and
             all other applicable APIs not mentioned here is done in the EUT.
             
    Owner:   Abby Cheng 
    Created: 03/24/2023
 
    History:
    Date:        Name     Description of change
    ================================================
    03/20/23     abcheng  Created
    10/04/23     azunino  Added Transient Detect + ReadAlarms (for transient) benchmark
    02/22/24     dlam     Update APIs list

    Supported Tester: Diamondx (can also be run on simulator)
    Required HW:      One FPVI instrument in slot 4, one SWGHSB
    Supported Tester Models: DMDx
    Required Load Board: Osprey SA_SQA LoadBoard (979-1574-00)
    Associated Adapter Board(s): using "adapterBoardFpvi"
 
    Channels, pins, and pin groups:
 
      Pins        Unison Channels      
      -----------------------------
 
      PinGroups       Pins
      -------------------------------
 
    Note that the channels are selected automatically based on the slots in 
    which the boards are installed.
     
    APIs tested :
 
      VI.Initialize
      VI.SetConfig
      VI.SetConfigIndependent
      VI.ConnectSourceTrigger
      VI.ConnectMeasureTrigger
      VI.DisconnectSourceTrigger
      VI.DisconnectMeasureTrigger
      VI.Connect
      VI.ConnectDZ
      VI.Disconnect
      VI.Gate
      VI.SetGateMode
      VI.SetGateTime
      VI.SetClampsI
      VI.SetClampsV
      VI.Force
      VI.ForceI
      VI.ForceV
      VI.InitializeMeasure
      VI.ClearMeasurements
      VI.MeasureVAverage
      VI.MeasureVSamples
      VI.MeasureIAverage
      VI.MeasureISamples
      VI.SetInvalidMeasureValue
      VI.SetMeasureDelay
      VI.SetMeasureSamples
      VI.SetMeasureVRange
      VI.SetMeasureIRange
      VI.StartMeasure
      VI.ReadMeasureSamples
      VI.ReadMeasureCount
      VI.ReadMeasureSamples
      VI.ReadMeasureAverage
      VI.Wait
      VI.DefineRampWaveform
      VI.DefineTriangleWaveform
      VI.DefineSineWaveform
      VI.DefineWaveform
      VI.LoadWaveform
      VI.SetWaveformRange
      VI.SetWaveformSampleRate
      VI.SetWaveformLoopCount
      VI.SelectWaveform
      VI.PrepareWaveform
      VI.StartWaveform
      VI.StopWaveform
      VI.DeleteWaveform
      VI.ConnectRipple
      VI.SetAmmeterCompensation
      VI.SetBandwidth
      VI.SetBandwidthV
      VI.SetBandwidthFactors
      VI.SetDefaultBandwidth
      VI.EnableTransientLimits
      VI.DisableTransientLimits
      VI.SetTransientLimits
      VI.ReadAlarms
      VI.EnableAutomaticRails
      VI.SetRailsV
      VI.SetTimeout
      VI.WaitForCharge
      VI.ReadDutyCycleCredit

--------------
viFpviGang2HUT.ut
viFpviGang3HUT.ut
viFpviGang4HUT.ut
viFpviStack2HUT.ut
viFpviStack3HUT.ut
viFpviStack4HUT.ut

    Purpose: Test the static ganging/stacking on FPVI.
    Owner:   Kevin Wu
    Created: 08/18/2023

    History:
    Date:        Name     Description of change
    ================================================
    08/18/23     kwu      Created
    02/22/24     dlam     Update APIs list

    Supported Tester: Diamondx (can also be run on simulator)
    Required HW:      One FPVI instrument in slot 4
    Supported Tester Models: DMDx
    Required Load Board: Osprey SA_SQA LoadBoard (979-1574-00)
    Associated Adapter Board(s): using "my_lb"

    APIs tested :
 
      VI.Connect
      VI.Disconnect
      VI.Gate
      VI.SetClampsI
      VI.SetClampsV
      VI.Force
      VI.ForceV
      VI.ClearMeasurements
      VI.MeasureVAverage
      VI.MeasureVSamples
      VI.MeasureIAverage
      VI.MeasureISamples
      VI.SetMeasureDelay
      VI.SetMeasureSamples
      VI.SetMeasureVRange
      VI.SetMeasureIRange
      VI.Wait
      VI.SetRailsV
      VI.DisableTransientLimits
      VI.SetTransientLimits
      VI.ReadAlarms
