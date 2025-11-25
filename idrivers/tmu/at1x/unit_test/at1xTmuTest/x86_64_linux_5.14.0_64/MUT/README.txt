MUT's
-----
1. at1xTmuTestMUT.ut

   Purpose: Test functionality of the AT1x tmu driver on DMDx testers
   Owner:   Anatoly Yurtsev
   Created: 06/01/2017

   History:
   Date:      Name     Description of change
   ================================================
   06/01/2017 dnguyen  Created
   09/14/2022 azunino  SPR188365 added SYS.DisconnectSyncRef() and SYS.ConnectSyncRef() statements
                       around SYS.GenerateTrigger() so it is in context.

   Supported Tester Model: DMDx testers
       Required HW: DMDx tester with one AT1x, one DPIN, and one VIS16 instruments in one of the following configurations:
                    AT1x in slot 16, DPIN in slot 13, and VIS16 in slot 11 
       
       Required Load Board Name: AT1X Jig on Osprey Fixture
       Associated adapter board: AT1x_DIGITAL_VI
       Simulation Supported: Yes.
   
   Test plan: pdeng.ltx.com/projects/Chopin_/3-Design/Software/AT1x_tmu_mut_test_plan.docx
   
   Tests:
   
     ReadMeasureTest:
       This test does not require digital instrument or adapter board installed, or other than WFMS components to be functional.
       It main purpose is to verify whether or not AT1x tmu driver, firmware WFMS post processing, firmware WFMS capture engine, 
       and WFMS  memory access is working.
       The test is fully functional in simulation mode.  
   
     ReadWaveformTest
       This test does not require digital instrument or adapter board installed, or other than WFMS components to be functional.
       It main purpose is to verify whether or not AT1x tmu driver, firmware WFMS post processing, firmware WFMS capture engine, 
       and WFMS  memory access is working.  
   
     MiscellaneousTest:
       This test is use to verify the functionality of all AT1x TMU miscellaneous API's including Initialize, Wait, Timeout and
       ReadStatus.  
   
     ConnectivityTest: 
       This test requires one DPIN or GX1 instrument and appropriate adapter board installed.  It will check whether or not
       AT1x TMU driver will detect the signal from digital instrument.  If it does not, then the test program will stop here
   
     ComplexPropDelayTest Test:
       Perform all combination of AT1x TMU Prop Delay Measurement tests using various periods and resolution setting with trigger on syscref methodology.
   
     SimpleLINTest:
       Perform simple TMU measurement on Lin pins where all sites start at the same time
   
     SerializeLINTest:
       Perform TMU measurement on LIN pins for one site at a time
   
     ComplexSingleEndedLINTest:
       Perform complex TMU measurement test for LIN pins using various resolution and periods setting using single ended mode method.
       After the measure is done, verify average waveform count, waveform measure, rise time, fall time, duty cycle and pulse width results
   
     SimpleCANTest:
       Perform simple TMU measurement on CAN pins where all sites start at the same time
   
     SerializeCANTest:
       Perform TMU measurement on CAN pins for one site at a time
   
     ComplexSingleEndedLINTest:
       Perform complex TMU measurement test for CAN pins using various resolution and periods setting using single ended mode method.
       After the measure is done, verify average waveform count, waveform measure, rise time, fall time, duty cycle and pulse width results
   
     ComplexDifferentialCANTest:
       Perform complex TMU measurement test for CAN pins using various resolution and periods setting using differential mode method.
       After the measure is done, verify average waveform count, waveform measure, rise time, fall time, duty cycle and pulse width results

   API's Tested:
        TMU.SetTrigger
        TMU.SetTimeout
        TMU.Wait
        TMU.Start
        TMU.SetInvalidMeasureValue
        TMU.SetupWaveformMeasure 
        TMU.ReadMeasureWaveformCount     
        TMU.ReadMeasureWaveform
        TMU.ReadReferenceWaveform 
        TMU.ReadMeasureRiseTimeSamples
        TMU.ReadMeasureFallTimeSamples   
        TMU.ReadMeasureDutyCycleSamples        
        TMU.ReadMeasurePulseWidthSamples 
	    TMU.ReadMeasureDelaySamples
	    TMU.ReadMeasureDelayAverage
        TMU.ReadMeasureRiseTimeAverage
        TMU.ReadMeasureFallTimeAverage   
        TMU.ReadMeasureDutyCycleAverage        
        TMU.ReadMeasurePulseWidthAverage    
 
   Instructions: run at1xTmuTestMUT.ut on tester
     There should be no error messages. All tests must pass.
