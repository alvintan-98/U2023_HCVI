
MUT's
-----
1. viAT1xTestMUT.ut
   Purpose: Test all AT1x VI supported features on DMDx testers, including defaults
   Owner:   Anatoly Yurtsev/Denise Nguyen
   Created: 04/01/2017

   History:
   Date:    Name       Description of change
   ================================================
   04/25/2017 dnguyen  Created
   11/15/2017 dnguyen  Update to include missing tests

   Supported Tester Model: DMDx testers
        Required HW: DMDx tester with one AT1x, and one DPIN instruments in one of the following configurations:
                     AT1x in slot 16 and DPIN in slot 13 
        
        Required Load Board Name: AT1X Jig on Osprey Fixture
        Assotiated adapter board: AT1x_DPIN
        Simulation Supported: Yes.

   Test plan: pdeng.ltx.com/projects/Chopin_/3-Design/Software/AT1x_vi_mut_test_plan.docx

   Performed Tests:
     Init Test:
       This test will check to make sure that corrected loadboard is installed
     StartSequence Test:
       - Start the sequence using both CPU and trigger 
       - Start the sequence for all pins or subset of pins
       - Test sequence by auto switching rail from +ve to -ve and via versa
       - Start the sequence one site at a time
     StopSequence Test:
       - Testing is perform on running a long sequence and perform StopSequence() call to make
         sure it is stopped
       - Also perform test on calling StopSequence() on pin(s) that already stopped to make sure that 
         no action will be performed from driver
     SlmsMeasureTest Test:
       - Perform measurement test for different sequence's size and verify the read back results.
       - Perform the test on one pin at a time, one site at a time and validate the results accorss them
     ReadLeakageResults Test:
       - Perform test for sequence with no leakage breakdown, no peak current
       - Perform test for sequence with single pin per site leakage breakdown
       - Perform test for sequence with all pins leakage breakdown
       - Perform test for sequence wth either early or late peak-current apperance
     Wait Test:
       - Calling VI.Wait() on short sequence or sequence that already finish running and expect no time out
         happen
       - Perform VI.Wait() on a long sequence execution and expect time out to happen
     Timeout Test:
       - Perform VI.SetTimeout() and then call VI.Wait() on a sequence to make sure that it waits that much timeout prior to abort
     ForceVMeasureI Test:
       - Perform single shot forceV and measureI for one pin or group of pins
     TransientDetect Test:
       - Perform +ve or -ve forceV on a pin and changing the transient limit setup so that it can trip hi or low alarm based on the force
       - Also, keep the transient limit the same, but just changing the force value so that trip hi or low condition will be happening
     DischargeTest :
       - Perform the discharge path connection test
     SingleShotThenSequence Test:
       - Perform a series of single shot measurement prior to calling slms sequence measurement to make sure that no regression happen.
     SequenceThenSingleShot Test:
       - Perform a slms sequence measurement follow by a series of single shot measurement to make sure that the test ok and no regression happen
     BusSequence Test:
       - Test all API that supported data sequencer and verify that they are functioning as expected before and after sequence execution.
   API's Use for Testings:
     Initialization
       VI.Initialize   
     Connect
       VI.Connect
       VI.Disconnect
     Trigger
       VI.ConnectMeasureTrigger
       VI.DisconnectMeasureTrigger
     Force
       VI.Force
       VI.ForceV
     Measure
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
     Sequence Definition
       VI.AddWavelet
       VI.DefineSequence
       VI.DeleteAllSequences
       VI.EndSequence
     Sequence Control
       VI.StartSequence
       VI.stopSequence
     Transient Detect
       VI.DisableTransientDetect
       VI.EnableTransientDetect
       VI.SetTransientLimits           
     Miscellaneous
       VI.ReadAlarms
       VI.SetTimeout
       VI.Wait
       
   Notes: To optimize the SQA MUT testing time, some API's that are not
     required to test on hardware are tested in EUT (viAT1xApiTestEUT.ut)
   
   Limitations: None

   Instructions: run viAT1xTestMUT.ut on DMDx testers
     There should be no error messages. All tests must pass.
   
