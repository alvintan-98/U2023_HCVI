HUT's
-----
1. tmuVi1HUT.ut

   Purpose: Test TMU APIs and SyncRef triggering for interval and frequency counter measurements on VI1_TMU

   Owner:   Tom Lamson
   Created: 10/18/2017

   History:
   Date:      Name     Description of change
   ========== ======== =========================================================
   10/18/2017 tlamson  Created
   11/27/2017 tlamson  Moved tmuVi1SyncHUT tests into tmuVi1HUT
                       Replaced triggers from digital pattern with SYSTRIGOUT.
                       Changed sync tests to 2 sites.
   05/15/18   aday     Updated for Data Sequencer and VI1x Matrix checks
   06/04/18   gschuman Updated for VI1x SQA Config (DxV)
   10/01/18   lli      Added nano, micro, high, low current tests
                       Determined expect values and tolerances based on the test result data on 3 vi1x boards 
   10/10/18   tlamson  Added API's Tested

   SQA Supported Tester: DxV
   Required HW: VI1x in slot 2
   Required Load Board: SQA Dxv Fixture; Part Number 979-1706
                        (containing 974-1717 Shark Fin VI1x SQA Jig)

   API's Tested:

       TMU.GetInvalidMeasureValue()
       TMU.GetIoh()
       TMU.GetMeasureMode()
       TMU.GetMeasurementType()
       TMU.GetRangeMax()
       TMU.GetRangeMin()
       TMU.GetTimeout()
       TMU.GetTriggerSyncRef()
       TMU.GetTriggerTimeDelay()
       TMU.GetTriggerType()
       TMU.GetVoh()
       TMU.GetVol()
       TMU.Initialize()
       TMU.MeasureFallTime()
       TMU.MeasureFrequency()
       TMU.MeasureFrequencyByCount()
       TMU.MeasurePeriod()
       TMU.MeasurePulseWidth()
       TMU.MeasureRiseTime()
       TMU.ReadCompareState()
       TMU.ReadGateTime()
       TMU.ReadMeasureAverage()
       TMU.ReadPulseCount()
       TMU.ReadResolution()
       TMU.ReadStatus()
       TMU.SetFallTimeMeasure()
       TMU.SetFrequencyMeasure()
       TMU.SetInvalidMeasureValue()
       TMU.SetIoh()
       TMU.SetIohIol()
       TMU.SetIol()
       TMU.SetMeasureMode()
       TMU.SetPeriodMeasure()
       TMU.SetPulseWidthMeasure()
       TMU.SetRange()
       TMU.SetRiseTimeMeasure()
       TMU.SetTimeout()
       TMU.SetTrigger()
       TMU.SetTriggerTimeDelay()
       TMU.SetVoh()
       TMU.SetVohVol()
       TMU.SetVol()
       TMU.Start()
       TMU.TestCompareState ()
       TMU.Wait()

   Instructions: run tmuVi1HUT.ut on tester
   There should be no error messages. All tests must pass.

   Additional Supported Tester: DMDx (for engineering, non-SQA configs)
   Required HW: VI1x in any supported slot
   Required Load Board: 974-1717 Shark Fin VI1x SQA Jig in correct location.
