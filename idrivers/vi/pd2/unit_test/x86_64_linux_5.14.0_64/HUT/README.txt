
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. viPD2HUT.ut

   Purpose: Test all VI APIs on Diamondx PD2, including defaults
   Owner:   Anthony T
   Created: 02/04/2016

   History:
   Date:    Name     Description of change
   ================================================
   02/04/16 athongkh Created
   08/17/16 tlamson Updated .una file to use Standard cal
   07/12/22 azunino  SPR187799 Updated so SYS.GenerateTrigger() is in context
                     of SYS.ConnectSyncRef() and SYS.DisconnectSyncRef()

   Supported Tester: Phoenix
   Required HW: PD2 on any slot but the una must be updated accordingly

   Supported Tester Models: DMDx
   Required Load Board: none

   Notes: To optimize the SQA HUT testing time, some API's that are not
     required to test on hardware are tested in EUT (viPD2LIB.cpp)
     in the following tests:
     - Defaults
     - NoOp
     - Constraints
     - NegativeTests

   API's Tested:
     Initialization
       VI.SetConfig
     Config
       VI.SetConfig
       VI.GetConfigV
       VI.GetConfigMode
     Connect
       VI.Connect
       VI.Disconnect
       VI.GetConnectPath
       VI.GetConnectMode
       VI.GetGateState
     Trigger
       VI.ConnectMeasureTrigger
       VI.DisconnectMeasureTrigger
       VI.GetMeasureTriggerConnectState
       VI.GetMeasureTriggerSyncRef
       VI.SetMeasureTriggerDelay
       VI.GetMeasureTriggerDelay
     Clamps
       VI.GetClampVmax
       VI.GetClampVmin
     Force
       VI.ForceV
       VI.GetForceV
       VI.GetForceVRange
       VI.GetForceType
     Measure
       VI.SetInvalidMeasureValue
       VI.GetInvalidMeasureValue
      -- VI.SetMeasureVRange //currently it's not supported
       VI.GetMeasureVRange
       VI.SetMeasureSamples
       VI.GetMeasureSamples
       VI.SetMeasureDelay
       VI.GetMeasureDelay
       VI.GetMeasureFilterType
       VI.InitializeMeasure
       VI.MeasureVAverage
       VI.MeasureVSamples
       VI.ClearMeasurements
       VI.StartMeasure
       VI.GetMeasureType
       VI.GetMeasureMode
       VI.ReadMeasureAverage
       VI.ReadMeasureSamples
       VI.ReadMeasureCount
     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       VI.WaitForCharge
       VI.ReadAlarms
       VI.ReadDutyCycleCredit
       VI.GetRailVmax
       VI.GetRailVmin
       VI.SetSource
       VI.GetSource
       VI.GetAccuracy
       VI.GetConstraints

   Limitations:

   Instructions: run viPD2HUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
