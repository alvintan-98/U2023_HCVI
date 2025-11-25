
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. viDPS1xHUT.ut

   Purpose: Test all VI APIs on Diamondx DPS1x, including defaults
   Owner:   David Lam & Glenn Schuman
   Created: 11/09/2015

   History:
   Date:    Name     Description of change
   ================================================
   11/09/15 dlam     Created
   09/14/22 azunino  SPR188365 moved SYS.ConnectSyncRef() statements inside for loop so that
                     it is reconnected after SYS.DisconnectSyncRef() is called to stay in context.
                     This fixed SQA failures in the viDPS1xHUT, viDPS1xGang2SeqHUT, viDPS1xGang2HUT,
                     viDPS1x2Gang2SeqHUT, and viDPS1x2Gang2HUT.

   Supported Tester: Phoenix
   Required HW: 1 DPS1x on any slot

   Supported Tester Models: DMDx
   Required Load Board: none

   Notes: To optimize the SQA HUT testing time, some API's that are not
     required to test on hardware are tested in EUT (viDPS1xLIB.cpp)
     in the following tests:
     - Defaults
     - NoOp
     - Constraints
     - NegativeTests
     - GDT_Support_Properties

   API's Tested:
     Initialization
       VI.Initialize
     Config
       VI.GetConfigV
       VI.GetConfigI
       VI.GetConfigMode
       VI.SetConfig
       VI.SetConfigIndependent
     Connect
       VI.Connect
       VI.Disconnect
       VI.SetSwitchMode
       VI.Gate
       VI.GetConnectPath
       VI.GetConnectMode
       VI.GetConnectDZMode
       VI.GetSwitchMode
       VI.GetGateState
     Trigger
       VI.ConnectMeasureTrigger
       VI.DisconnectMeasureTrigger
       VI.GetMeasureTriggerConnectState
       VI.GetMeasureTriggerSyncRef
     Clamps
       VI.SetClampI
       VI.GetClampImax
       VI.GetClampImin
     Force
       VI.ForceV
       VI.Force
       VI.GetForceV
       VI.GetForceVRange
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
       VI.MeasureIAverage
       VI.MeasureISamples
       VI.ClearMeasurements
       VI.StartMeasure
       VI.GetMeasureType
       VI.GetMeasureMode
       VI.ReadMeasureAverage
       VI.ReadMeasureSamples
       VI.ReadMeasureGanged
       VI.ReadMeasureCount
       VI.SetSamplesAverageCount
       VI.GetSamplesAverageCount
     Ammeter and Load Compensation
       VI.GetCompensationVType
       VI.GetCompensationVCload
     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       VI.ReadAlarms
       VI.GetRailVmax
       VI.GetRailVmin
       VI.GetAccuracy
       VI.GetConstraints
       VI.SetKelvinAlarmThreshold
       VI.GetKelvinAlarmThreshold

   Other APIs used and somewhat tested:  
     DCTEST.Setup
     DCTEST.Measure
     DCTEST.GetInfo
     DCTEST.GetHighLimits
     DCTEST.GetLowLimits
     IO.Print

   Limitations:
     Does not test power consumption (special properties used by DPS1x GDT support).
     Testing power consumption would require a known loadboard so that DPS1x DUT connections could be safely made.

   N.B. The HUT negative testing, OnlineNegTest_MeasureAndTriggerSetup,
        [a] can not be enabled to run by default until SPR 166459 is resolved.
        [b] can not be configuration independent until SPR 166460 is resolved.

   Instructions: run viDPS1xHUT.ut on tester
     There should be no error messages. All tests must pass.

   Debug support:
   'setenv DPS1_DEBUG' enables output of basic debug messages
   'setenv DPS1_DEBUG level' enables output of more detailed debug messages.
      When level is greater than the value 1, the contents of captured/measured sample buffers is displayed.
   
2. viDPS1xGangCpuTriggerHUT.ut

   Purpose: Test Measurements using Cpu Triggering for Gang of 2 channels without using SEQ recording
   Owner:   Glenn Schuman
   Created: 07/19/2016

   History:
   Date:    Name     Description of change
   ================================================
   07/19/16 gschuman Created
   02/02/17 gschuman Split out from viDPS1xHUT to avoid errors on executions 2-n when run from the command line

   Supported Tester: Phoenix
   Required HW: 1 DPS1x on any slot

   Supported Tester Models: DMDx
   Required Load Board: none

   Instructions: run viDPS1xGangCpuTriggerHUT.ut on tester
     There should be no error messages. All tests must pass.

3. viDPS1xGang2HUT.ut

   Purpose: Test Ganging of 2 channels without using SEQ recording
   Owner:   Glenn Schuman
   Created: 07/19/2016

   History:
   Date:    Name     Description of change
   ================================================
   07/19/16 gschuman Created

   Supported Tester: Phoenix
   Required HW: 1 DPS1x on any slot

   Supported Tester Models: DMDx
   Required Load Board: none

   Instructions: run viDPS1xGang2HUT.ut on tester
     There should be no error messages. All tests must pass.

4. viDPS1xGang2SeqHUT.ut

   Purpose: Test Ganging of 2 channels using SEQ recording
   Owner:   Glenn Schuman
   Created: 07/19/2016

   History:
   Date:    Name     Description of change
   ================================================
   07/19/16 gschuman Created

   Supported Tester: Phoenix
   Required HW: 1 DPS1x on any slot

   Supported Tester Models: DMDx
   Required Load Board: none

   Instructions: run viDPS1xGang2SeqHUT.ut on tester
     There should be no error messages. All tests must pass.

5. viDPS1x2Gang2HUT.ut

   Purpose: Test Ganging of 2 channels on multiple boards (Measurement Readback Threading) without using SEQ recording
   Owner:   Glenn Schuman
   Created: 07/19/2016

   History:
   Date:    Name     Description of change
   ================================================
   07/19/16 gschuman Created

   Supported Tester: Phoenix
   Required HW: 2 DPS1x on any slot

   Supported Tester Models: DMDx
   Required Load Board: none

   Instructions: run viDPS1x2Gang2HUT.ut on tester
     There should be no error messages. All tests must pass.

6. viDPS1x2Gang2SeqHUT.ut

   Purpose: Test Ganging of 2 channels on multiple boards (Measurement Readback Threading) using SEQ recording
   Owner:   Glenn Schuman
   Created: 07/19/2016

   History:
   Date:    Name     Description of change
   ================================================
   07/19/16 gschuman Created

   Supported Tester: Phoenix
   Required HW: 2 DPS1x on any slot

   Supported Tester Models: DMDx
   Required Load Board: none

   Instructions: run viDPS1x2Gang2SeqHUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
