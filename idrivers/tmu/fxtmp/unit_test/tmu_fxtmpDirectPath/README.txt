
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. tmu_fxtmpDirectPathHUT.ut 
   Purpose: Test Direct Path fxtmp TMU
   Owner:   Anatoly Yurtsev
   Created: 06/26/2011

   History:
   Date:      Name      Description of change
   =========  ========= ==============================
   12/01/2015 ayurtsev  Created

   Supported Tester Model: X-series, simulator
	Required HW: MX/EX tester with 2 cages; 
	             2 FX TMP boards, one per cage; 
                     digital pins [0..31, 128..163], 
                     HVVI [137..144]
   Load Board Name: SQA_UT_LOADBOARD
   Associated Adapter Board: Site2

   API's Tested:
     TMU.SetFrequencyMeasure
     TMU.SetDelayMeasure
     
     TMU.MeasureDelay
     TMU.MeasureFrequency

     TMU.Initialize
     TMU.ReadMeasureAverage
     TMU.ReadMeasureSamples
     TMU.SetTimeout
     TMU.SetTrigger
     TMU.Start
     TMU.Wait     

     TMU.Connect
     TMU.Disconnect

     TMU.SetFilter
     TMU.SetRange
     TMU.SetVoh
     TMU.SetVohVol
     TMU.SetVol
     TMU.SetVtrig

Instructions: Execute tmu_fxtmpDirectPathHUT.ut from command line.     
