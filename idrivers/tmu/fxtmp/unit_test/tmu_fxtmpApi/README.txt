
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. tmu_fxtmp_MeasureFrequencyByCountHUT.ut

   Purpose: Test the MeasureFrequencyByCount API for FX1 hardware
   Owner: Peter Reiter
   Created: 6/14/2011

   History:
   Date:	Name		Description of change			
   ================================================
   6/14/2011	preiter     Created
   4/11/2012    smardiya    Changed Supported Tester Model and Required HW fields in README.txt (SPR 136131)
   9/13/2012	tcanup      Added TriggerLocation API, test for attempt to use <TR> microInst for trigger
  11/06/2012	tcanup      Added additional test using different style pattern labels reworked pattern
  09/19/2013    hhovakim    Updated due to a change default value of "Invalid measure value" to UTL_FAIL_VALUE (SPR145651).                                
  03/03/2015    vkurkchi    Replace SetupEntryObject with UnitTestSetupObjects
   

   Supported Tester Model: X-series, simulator
	Required HW: MX/EX tester with 2 cages; 
	             2 FX TMP boards, one per cage; 
				 digital pins [0..31, 132..163], 
	Load Board Name: Don't Care
	Associated Adapter Board: Site2
	Simulation Supported: Yes

   API's Tested:
     	/vobs/idrivers/tmu/tmu.h
		- TMU.MeasureFrequencyByCount (Pins, PulseCount, Expected, Result, SimulatedValue);
		- TMU.MeasureFrequencyByCount (Pins, Name, ExecMode, PulseCount, Expected, 
			TriggerMode, Result, SimulatedValue);
		- TMU.MeasureFrequencyByCount (Pins, Pattern, StartLabel, ExecMode, PulseCount, 
			Expected, TriggerMode, Result, SimulatedValue);	
		- TMU.MeasureFrequencyByCount (Pins, Pattern, StartLabel, ExecMode, PulseCount, 
			Expected, TriggerLocation, Result, SimulatedValue);	

2. fxtmpHUT.ut / fxtmpEUT.ut
   Purpose: Test TMU APIs
   Owner:   Seyran Mardiyan
   Created: 06/26/2011

   History:
   Date:    Name     Description of change
   ================================================
   06/26/2011 smardiya Created
   08/10/2011 kbasque  Added other APIs tested
   4/11/2012    smardiya    Changed Supported Tester Model and Required HW fields in README.txt (SPR 136131)
   08/10/2011 kbasque  1) Added support for direct connections
                       2) Corrected the duty cycle and digitize measurements.
                       3) Added required load board and instruments to test direct.
   06-14-2013 dgoddard 1) Modified the adapter board to support the new SQA_UT_LOADBOARD. (SPR 148216)
                       2) Linked the ecbit_support library in order to use the functions that control the ECBIT module on the SQA_UT_LOADBOARD.
		       3) Modified fxtmpLIB.cpp for ECBIT module control.

   Supported Tester Model: X-series, simulator
	Required HW: MX/EX tester with 2 cages; 
	             2 FX TMP boards, one per cage; 
                     digital pins [0..31, 128..163], 
                     HVVI [137..144]
   Load Board Name: SQA_UT_LOADBOARD
   Associated Adapter Board: Site2

   API's Tested:
     TMU.SetRiseTimeMeasure
     TMU.SetFallTimeMeasure
     TMU.SetPulseWidthTimeMeasure
     TMU.MeasureRiseTime
     TMU.MeasureFallTime
     TMU.MeasurePulseWidth
     TMU.ReadMeasureStats

     TMU.SetDigitizeMeasure
     TMU.SetDutyCycleMeasure
     TMU.SetFrequencyMeasure
     TMU.SetPeriodMeasure
     TMU.SetDelayMeasure
     
     TMU.MeasureDelay
     TMU.MeasureDigitize
     TMU.MeasureDutyCycle
     TMU.MeasureFrequency
     TMU.MeasurePeriod
     
     TMU.GetConstraints
     TMU.GetDigitizeMode
     TMU.GetInvalidMeasureValue 
     TMU.GetMeasurementType
     TMU.GetMeasureSamples
     TMU.GetMuxMode
     TMU.GetPrescaler
     TMU.GetStartComparator
     TMU.GetStartEdge
     TMU.GetStopComparator
     TMU.GetStopEdge
     TMU.GetTimeout
     TMU.GetTriggerEdge
     TMU.GetTriggerEventDelay
     TMU.GetTriggerTimeDelay
     TMU.GetTriggerType

     TMU.Initialize
     TMU.ReadMeasureAverage
     TMU.ReadMeasureSamples
     TMU.ReadMeasureStats
     TMU.SetInvalidMeasureValue 
     TMU.SetTimeout
     TMU.SetTrigger
     TMU.SetTriggerEventDelay
     TMU.SetTriggerTimeDelay
     TMU.Start
     TMU.Wait     

     TMU.Connect
     TMU.Disconnect
     TMU.GetConnectPath
     TMU.GetFilterFrequency
     TMU.GetFilterType
     TMU.GetRangeMax
     TMU.GetRangeMin
     TMU.GetVoh
     TMU.GetVohHysteresis
     TMU.GetVol
     TMU.GetVolHysteresis
     TMU.GetVtrig
     TMU.GetVtrigHysteresis
     TMU.SetFilter
     TMU.SetRange
     TMU.SetVoh
     TMU.SetVohVol
     TMU.SetVol
     TMU.SetVtrig









