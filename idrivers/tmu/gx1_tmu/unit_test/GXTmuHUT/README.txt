HUT's
-----
1. tmuGX1HUT.ut

   Purpose: Test all TMU APIs on Diamond DPIN96_TMU, including defaults
   Owner:   Anatoly Yurtsev
   Created: 04/01/2015

   History:
   Date:    Name     Description of change
   ================================================
   04/01/2015 ayurtsev Created
   04/01/2015 ayurtsev Added tests for reduced master clock frequency
   10/05/2015 ayurtsev Test added. SPR 159716
   10/22/2015 ayurtsev Test added. SPR 159760   

      Supported Tester Model: DMDx with GX1 instruments
        Required HW: One GX1 instrument in any slot
        Required Load Board Name: OddEven LoadBoard for installed GX1
        Associated Adapter Board:
        Simulation Supported: Yes.

   API's Tested:
     Trigger
        TMU.SetTrigger
 
     Measure
        TMU.SetInvalidMeasureValue
        TMU.SetPulseWidthMeasure 
        TMU.SetDelayMeasure      
        TMU.SetFrequencyMeasure  
        TMU.SetPeriodMeasure     
        TMU.MeasurePulseWidth    
        TMU.MeasureDelay         
        TMU.MeasureFrequency     
        TMU.MeasurePeriod        
        TMU.MeasureFrequencyByCount 
        TMU.ReadMeasureAverage  
        TMU.ReadPulseCount      
        TMU.ReadGateTime        

     Miscellaneous
        TMU.SetPrescaler
        TMU.SetTimeout
        TMU.Initialize
        TMU.Wait
 
   Instructions: run tmuGX1HUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
