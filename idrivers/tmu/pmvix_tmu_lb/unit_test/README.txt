
List each HUT and AUT in this directory separately in this file:

EUT's
-----
1. vis72_tmu_lbEUT.ut

   Purpose: Test all TMU APIs on VIS72, including defaults
   Owner:   Niek Colijn
   Created: 11/17/2014

   History:
   Date:    Name     Description of change
   ================================================
   11/17/14 NiekC    Created
   03/09/15 NiekC    Ready for SQA Approval
   04/09/15 NiekC    Moved previous comment to HUT
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   04/08/15 NiekC    Removed required loadboard from EUT.
   04/28/15 NiekC    Added checks on Direction argument of delay measure in Negative Test
                     Added missing APIs to Negative test readme section

   Supported Testers: Phoenix
   Required Load Board: NA
   Associated Adapter Board(s): using "my_lb"

    tested APIs:

        Defaults
            TMU.GetConnectPath
            TMU.GetRangeMax
            TMU.GetRangeMin
            TMU.GetVoh
            TMU.GetVohHysteresis
            TMU.GetVol
            TMU.GetVolHysteresis
            TMU.GetIoh
            TMU.GetIol
            TMU.GetTriggerType
            TMU.GetTriggerEdge
            TMU.GetTriggerTimeDelay
            TMU.GetTriggerSyncRef
            TMU.GetTriggerEventDelay
            TMU.GetInvalidMeasureValue
            TMU.GetDigitizeMode
            TMU.GetMeasurementType
            TMU.GetMeasureMode
            TMU.GetStartComparator
            TMU.GetStopComparator
            TMU.GetStartEdge
            TMU.GetStopEdge
            TMU.GetTriggerMode
            TMU.GetTimeout
            TMU.GetMuxMode
            
        Negatives
            TMU.Connect
            TMU.SetVoh
            TMU.SetVol
            TMU.SetVtrig
            TMU.GetVtrig
            TMU.GetVtrigHysteresis
            TMU.SetRange
            TMU.SetFilter
            TMU.GetFilterType
            TMU.GetFilterFrequency
            TMU.SetPrescaler
            TMU.GetPrescaler
            TMU.ReadMeasureStats
            TMU.SetMeasureMode
            TMU.Start
            TMU.SetRiseTimeMeasure
            TMU.SetFallTimeMeasure
            TMU.SetFrequencyMeasure
            TMU.SetPeriodMeasure
            TMU.SetPulseWidthMeasure
            TMU.SetDigitizeMeasure
            TMU.SetDutyCycleMeasure
            TMU.SetDelayMeasure
            TMU.SetRiseTimeMeasure
            TMU.SetTriggerEventDelay
            TMU.SetTrigger

        Constraints
            TMU.GetConstraints
            
        Connections
            TMU.Disconnect
            TMU.GetConnectPath
            
        Levels
            TMU.SetVoh
            TMU.GetVoh
            TMU.SetVol
            TMU.GetVol
            TMU.SetVohVol
            TMU.SetIoh
            TMU.GetIoh
            TMU.SetIol
            TMU.GetIol
            TMU.SetIohIol
            TMU.SetMeasureMode
            TMU.ReadCompareState
            TMU.TestCompareState 

        Trigger
            TMU.SetTrigger
            TMU.GetTriggerType
            TMU.GetTriggerEdge
            TMU.SetTriggerTimeDelay
            TMU.GetTriggerTimeDelay
            TMU.SetTriggerEventDelay
            TMU.GetTriggerEventDelay

        VoltageComparators
            TMU.Initialize
            TMU.SetMeasureMode
            TMU.GetMeasureMode
            TMU.SetVoh
            TMU.SetVol
            TMU.SetRiseTimeMeasure
            TMU.GetVoh
            TMU.GetVol
            TMU.ReadCompareState
            TMU.TestCompareState 
            TMU.Start
            TMU.Wait

        CurrentComparators
            TMU.SetMeasureMode
            TMU.GetMeasureMode
            TMU.SetIoh
            TMU.SetIol
            TMU.SetRiseTimeMeasure
            TMU.GetIoh
            TMU.GetIol
            TMU.ReadCompareState
            TMU.TestCompareState 

        SetupMeasurement
            TMU.SetMeasureMode
            TMU.GetMeasureMode
            TMU.SetTimeout
            TMU.GetTimeout
            TMU.SetInvalidMeasureValue
            TMU.GetInvalidMeasureValue
            TMU.SetRiseTimeMeasure
            TMU.GetMeasurementType
            TMU.SetFallTimeMeasure
            TMU.SetFrequencyMeasure
            TMU.SetDutyCycleMeasure
            TMU.SetPeriodMeasure
            TMU.GetStartEdge
            TMU.GetMeasureSamples
            TMU.SetPulseWidthMeasure
            TMU.GetStartComparator
            TMU.GetStopComparator
            TMU.SetDigitizeMeasure
            TMU.GetDigitizeMode
            
        MeasureVoltageICAtomic
            TMU.SetInvalidMeasureValue
            TMU.GetInvalidMeasureValue
            TMU.SetMeasureMode
            TMU.GetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetTriggerTimeDelay
            TMU.SetTrigger
            TMU.ReadStatus
            TMU.SetFrequencyMeasure
            TMU.Start
            TMU.ReadMeasureAverage
            TMU.GetMeasurementType
            TMU.SetPeriodMeasure
            TMU.SetPulseWidthMeasure
            
        MeasureCurrentICAtomic
            TMU.SetInvalidMeasureValue
            TMU.SetMeasureMode
            TMU.GetMeasureMode
            TMU.SetIohIol
            TMU.SetTimeout
            TMU.SetTriggerTimeDelay
            TMU.SetTrigger
            TMU.SetRiseTimeMeasure
            TMU.Start
            TMU.ReadMeasureAverage
            TMU.ReadStatus
            TMU.GetMeasurementType
            TMU.SetFrequencyMeasure
            TMU.SetPeriodMeasure
            TMU.SetPulseWidthMeasure
            
        MeasureSineFrequencyByCount
            TMU.SetInvalidMeasureValue
            TMU.GetInvalidMeasureValue
            TMU.SetMeasureMode
            TMU.GetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetTriggerTimeDelay
            TMU.SetTrigger
            TMU.MeasureFrequencyByCount
            TMU.ReadStatus
            TMU.GetMeasurementType

        MeasureRampFrequencyByCount
            TMU.SetInvalidMeasureValue
            TMU.GetInvalidMeasureValue
            TMU.SetMeasureMode
            TMU.GetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetTriggerTimeDelay
            TMU.SetTrigger
            TMU.SetRiseTimeMeasure
            TMU.MeasureFrequencyByCount
            TMU.ReadStatus
            TMU.GetMeasurementType

        MeasureArbitraryFrequencyByCount
            TMU.SetInvalidMeasureValue
            TMU.GetInvalidMeasureValue
            TMU.SetMeasureMode
            TMU.GetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetTriggerTimeDelay
            TMU.SetTrigger
            TMU.MeasureFrequencyByCount
            TMU.ReadStatus
            TMU.GetMeasurementType
            TMU.ReadResolution
            TMU.ReadPulseCount
            TMU.ReadGateTime

        MeasureVoltageIC
            TMU.SetInvalidMeasureValue
            TMU.GetInvalidMeasureValue
            TMU.SetMeasureMode
            TMU.GetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetTriggerTimeDelay
            TMU.SetTrigger
            TMU.MeasurePulseWidth
            TMU.GetMeasurementType
            TMU.MeasureRiseTime
            TMU.MeasurePeriod
            TMU.MeasureFrequency
            TMU.MeasureFallTime
            TMU.ReadStatus
            
        TestGcovImproving
            TMU.MeasureFrequencyByCount
            TMU.ReadMeasureSamples
            TMU.SetDutyCycleMeasure
            TMU.SetFrequencyMeasure
            TMU.SetTriggerEventDelay
            TMU.SetTrigger
            TMU.SetPeriodMeasure
            TMU.SetPulseWidthMeasure
            TMU.SetDelayMeasure
            TMU.SetIoh
            TMU.SetIol
            TMU.SetIohIol
            TMU.MeasureDigitize
            TMU.MeasureDutyCycle
            TMU.MeasureDelay
                    
        
HUT's
-----
1. vis72_tmu_lbHUT.ut

   Purpose: Test all TMU APIs on VIS72, including defaults
   Owner:   Peter van Os
   Created: 03/14/2013

   History:
   Date:    Name     Description of change
   ================================================
   03/14/13 pvo      Created
   03/09/15 NiekC    Ready for SQA Approval
   03/25/15 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects
   03/27/15 NiekC    Fixed the Delay test and made it stable
   01/04/15 AlfredD  Reworked review comments from LTX. Non system includes <> changed to "".
   04/09/15 NiekC    Moved comment above from EUT to HUT
   04/09/15 NiekC    Fixed the Risetime_I and Falltime_I test and made it stable
   05/21/15 NiekC    Fixed intermediate fail in TriggerOnPin test
   05/20/22 kwu      Added DxV support in LoadBoardCheck

   Supported Testers: DMDx, DxV
   Required Load Board: Osprey(979-1574) on DMDx and SQA DxV fixture #2(979-2014) on DxV using HAWK72 HUT Loopback finger board 974-1539-00F00_BA
   Associated Adapter Board(s): using "my_lb"


     HAWK          Unison        Resistor
     Channels      Channels      Values
     -------------------------------------
     45, 51        46, 52        200K Ohms
     46, 52        47, 53        20k Ohms
     47, 53        48, 54        2000 Ohms
     48            49, 49        200 Ohms
     44, 50        45, 51        1 M Ohms, 0.1 uF
     45, 51        46, 52        200K Ohms
     46, 52        47, 53        20k Ohms
     47, 53        48, 54        2000 Ohms
     48, 54        49, 55        200 Ohms
     49, 55        50, 56        16 Ohms (ganged by 1)
     40, 42        41, 43        8 Ohms (ganged by 2)

     Pins        Unison Channels
     -------------------------------
     pin1        46, 52
     pin2        47, 53
     pin3        48, 54
     pin_trigger 49, 49
     pin_IR5uA   45, 51
     pin_IR25uA  46, 52
     pin_IR250uA 47, 53
     pin_IR2m5A  48, 54
     pin_IR25mA  49, 55
     pin_IR500mA 50, 56
     pin_IR1A    41, 43

     PinGroups   Pins
     -------------------------------
     pinGroup1   pin1+pin2
     pinGroup2   pin3
     allPins     pin1+pin2+pin3

    tested APIs:

        Defaults
            TMU.GetConnectPath
            TMU.GetRangeMax
            TMU.GetRangeMin
            TMU.GetVoh
            TMU.GetVohHysteresis
            TMU.GetVol
            TMU.GetVolHysteresis
            TMU.GetIoh
            TMU.GetIol
            TMU.GetTriggerType
            TMU.GetTriggerEdge
            TMU.GetTriggerTimeDelay
            TMU.GetTriggerSyncRef
            TMU.GetTriggerEventDelay
            TMU.GetInvalidMeasureValue
            TMU.GetDigitizeMode
            TMU.GetMeasurementType
            TMU.GetMeasureMode
            TMU.GetStartComparator
            TMU.GetStopComparator
            TMU.GetStartEdge
            TMU.GetStopEdge
            TMU.GetTriggerMode
            TMU.GetTimeout
            TMU.GetMuxMode
            
        Constraints
            TMU.GetConstraints
            
        Connections
            TMU.Disconnect
            TMU.GetConnectPath
            
        Levels
            TMU.SetVoh
            TMU.GetVoh
            TMU.SetVol
            TMU.GetVol
            TMU.SetVohVol
            TMU.SetIoh
            TMU.GetIoh
            TMU.SetIol
            TMU.GetIol
            TMU.SetIohIol
            TMU.SetMeasureMode
            TMU.ReadCompareState
            TMU.TestCompareState 

        Trigger
            TMU.SetTrigger
            TMU.GetTriggerType
            TMU.GetTriggerEdge
            TMU.SetTriggerTimeDelay
            TMU.GetTriggerTimeDelay
            TMU.SetTriggerEventDelay
            TMU.GetTriggerEventDelay

        VoltageComparators
            TMU.Initialize
            TMU.SetMeasureMode
            TMU.GetMeasureMode
            TMU.SetVoh
            TMU.SetVol
            TMU.SetRiseTimeMeasure
            TMU.GetVoh
            TMU.GetVol
            TMU.ReadCompareState
            TMU.TestCompareState 

        CurrentComparators
            TMU.SetIohIol
            TMU.SetMeasureMode
            TMU.SetIoh
            TMU.SetIol
            TMU.GetIoh
            TMU.GetIol
            TMU.ReadCompareState
            TMU.TestCompareState

        Risetime
            TMU.SetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetTrigger
            TMU.ReadStatus
            TMU.SetRiseTimeMeasure
            TMU.MeasureRiseTime
            TMU.GetMeasurementType
            TMU.GetMeasureSamples
            TMU.Start
            TMU.Wait
            TMU.ReadMeasureSamples
            TMU.ReadMeasureAverage
            TMU.SetInvalidMeasureValue

        Falltime
            TMU.SetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetTrigger
            TMU.ReadStatus
            TMU.SetFallTimeMeasure
            TMU.MeasureFallTime
            TMU.GetMeasurementType
            TMU.GetMeasureSamples
            TMU.Start
            TMU.Wait
            TMU.ReadMeasureSamples
            TMU.ReadMeasureAverage
            
        PulseWidth
            TMU.SetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetTrigger
            TMU.ReadStatus
            TMU.SetPulseWidthMeasure
            TMU.MeasurePulseWidth
            TMU.GetMeasurementType
            TMU.GetStartEdge
            TMU.GetStartComparator
            TMU.GetStopComparator
            TMU.GetMeasureSamples
            TMU.Start
            TMU.Wait
            TMU.ReadMeasureSamples
            TMU.ReadMeasureAverage            
        
        DutyCycle
            TMU.SetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetTrigger
            TMU.ReadStatus
            TMU.SetDutyCycleMeasure
            TMU.MeasureDutyCycle
            TMU.GetMeasurementType
            TMU.GetStartEdge
            TMU.GetMeasureSamples
            TMU.Start
            TMU.Wait
            TMU.ReadMeasureSamples
            TMU.ReadMeasureAverage
            
        Digitize
            TMU.SetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetTrigger
            TMU.ReadStatus
            TMU.SetDigitizeMeasure
            TMU.MeasureDigitize
            TMU.GetMeasurementType
            TMU.GetDigitizeMode
            TMU.GetStartEdge
            TMU.GetMeasureSamples
            TMU.Start
            TMU.Wait
            TMU.ReadMeasureSamples
            TMU.ReadMeasureAverage
        
        Delay
            TMU.SetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetTrigger
            TMU.ReadStatus
            TMU.SetDelayMeasure
            TMU.MeasureDelay
            TMU.Wait
            TMU.GetMeasurementType
            TMU.GetMeasureSamples
            TMU.GetStartEdge
            TMU.GetStopEdge
            TMU.GetStartComparator
            TMU.GetStopComparator
            TMU.Start
            TMU.ReadMeasureSamples
            TMU.ReadMeasureAverage
            
        Frequency
            TMU.SetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetTrigger
            TMU.ReadStatus
            TMU.SetFrequencyMeasure
            TMU.MeasureFrequency
            TMU.GetMeasurementType
            TMU.GetStartEdge
            TMU.GetMeasureSamples
            TMU.Start
            TMU.Wait
            TMU.ReadMeasureSamples
            TMU.ReadMeasureAverage
            
        Period
            TMU.SetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetTrigger
            TMU.ReadStatus
            TMU.SetPeriodMeasure
            TMU.MeasurePeriod
            TMU.GetMeasurementType
            TMU.GetStartEdge
            TMU.GetMeasureSamples
            TMU.Start
            TMU.Wait
            TMU.ReadMeasureSamples
            TMU.ReadMeasureAverage        
            
        FrequencyByCount
            TMU.SetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetTrigger
            TMU.ReadStatus
            TMU.MeasureFrequencyByCount
            TMU.ReadResolution
            TMU.GetMeasurementType
            TMU.ReadGateTime
            TMU.ReadPulseCount
            TMU.Start
            TMU.Wait
            TMU.ReadMeasureAverage        
            
        TriggerOnPin
            TMU.SetMeasureMode
            TMU.SetVohVol
            TMU.ReadStatus
            TMU.SetTimeout
            TMU.SetRiseTimeMeasure
            TMU.SetTrigger
            TMU.Start
            TMU.Wait
            TMU.ReadMeasureAverage

        TriggerOnSyncRef
            TMU.SetMeasureMode
            TMU.SetVohVol
            TMU.SetTimeout
            TMU.SetRiseTimeMeasure
            TMU.SetTrigger
            TMU.Start
            TMU.Wait
            
AUT's
-----
None


