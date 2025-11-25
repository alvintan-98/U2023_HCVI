HUT's
-----
1. tmuVis16HUT.ut

   Purpose: Test all TMU APIs on Diamond VIS16_TMU and SyncRef triggering for interval and frequency counters measurements
   Owner:   Tom Lamson
   Created: 03/09/2010

   History:
   Date:    Name     Description of change
   ================================================
   03/09/10 dbaghdas Created
   04/02/10 jabbate  Updated Readme to reflect the actual tests in the LIB.cpp file
   04/05/10 jabbate  I went to accept this HUT today and I notice that Davit commented out the negative tests.
                     I nave to accept these changes to accept the HUT, so I'm noting this in the API Dashboard.
   05/04/10 dbaghdas Updated Readme to reflect the actual tests in the LIB.cpp file. Added LB information
   11/26/10 athongkh SPR130822 updated HUT to add VI.SelectWaveform
                     and VI.PrepareWaveform calls before VI.StartWaveform.
   01/22/11 dbaghdas Added missed APIs (SPRs 132266, 132580, 132892, 132986, 133143. 133226). 
                     Corrected measurements routines (SPR 132740).
   04/29/11 smardiya SPR133526 updated tmuVis16HUT and tmuVis16SyncHUT. 
   05/02/11 smardiya For measurements in current mode required Load Board: VIS16/DPS16 Measure I,V,R Load Board
   05/10/11 dbaghdas Added test for TMU_STATUS_IDLE enum (SPR_134625)
   06/28/11 smardiya The syntax of TMU.ReadMeasureStats was changed, files tmuVis16LIB.cpp and tmuVis16EUT.err
                     are modified accordingly
   09/22/11 dbaghdas We used to have only three states and drivers returned TMU_STATUS_MEASURING 
                     state every time when TMU was not in BUSY or OVERFLOW state. But after 
                     adding of TMU_STATUS_IDLE state (SPR_134625) this state become default value,
                     therefore I changed status CHECK and updated tmuVis16LIB.err file.
                     (SPR_136872).
   10/11/11 dbaghdas SPR137332: corrected usage of SyncTables and Patterns in the *LIB.cpp file
   11/09/11 stang    Added support for running on Phoenix testers
   02/14/12 smardiya SPR140623: updated tmuVis16LIB.cpp: added delays after VI.Startwaveform (before 
                     measure) to avoid potential spikes at the starting of waveforms.
   02/29/12 smardiya SPR140623: fixed bug in MeasureArbitraryFrequencyByCount test
   09/15/13 hhovakim SPR145651: Updated due to a change default value of "Invalid measure value" to UTL_FAIL_VALUE
   03/03/15 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects
   04/14/15 KG       Updated .una file to use Standard cal
   08/17/16 tlamson  Updated .una file to use Standard cal
   12/12/17 tlamson  Deleted tmuVis16SyncHUT and combined into this HUT
                     Replaced triggers from digital pattern with SYSTRIGOUT.
                     Changed sync tests to 2 sites.
                     Reordered this history into chronological order
   10/01/16 lli      Expanded testing to cover voltage and current comparators
                     Expanded testing to cover each measure current range
                     Expanded testing to cover ganged pins
                     Expanded testing to cover SEQ Recordings
                     Expanded testing to cover MeasureFrequencyByCount using different waveform types
   10/05/18 tlamson  SPR172729 TEST(SyncRefMeasureVoltage) Measure Period atomic and Measure Frequency atomic:
                     Revise the TriggerTimeDelay from 1ms to 0.5ms. This starts the measurement to be
                     before, rather than at, the time when the waveform reaches the VOH level.
                     This solved intermittant failures on tx-sqa-dmd1.
                     TEST(SyncRefMeasureCurrent), TEST(SyncRefMeasureLowCurrent), TEST(SyncRefMeasureNanoCurrent)
                     Measure Rise Time atomic: Increase VIS16 tolerances based on repeatability tests.
   10/10/18 tlamson  Added API's Tested

   Supported Tester: Diamond
   Required HW: DIBU board on slot 10, VIS16 on any other slot
   Required Load Board: VIS16/DPS16 Measure I,V,R Load Board

   Supported Tester: DMDx
   Required HW: Vis16 in slot 11
   Required Load Board: CCTest_Loadboard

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

   Instructions: run tmuVis16HUT.ut on tester
     There should be no error messages. All tests must pass.
