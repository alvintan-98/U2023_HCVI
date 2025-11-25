HUT's
1. digitalTmsHUT.ut

   Purpose: Test all TMU APIs on Diamond DPIN96_TMU for interval and frequency counters measurements
   Owner:   Seyran Mardiyan
   Created: 0/09/2010

   History:
   Date:    Name     Description of change
   ================================================
   05/09/17 tlamson  Added additonal tests to TEST(IntervalCounter)
                     Changed pattern frequency to expose more potential TMU issues.
   11/11/13 tlamson  Updated Supported Tester to include Phoenix and added Required HW (Phoenix).
                     Fixed typo in Instructions.
   06/21/13 tlamson  Translated to UDIG
   11/01/12 dbaghdas In the Delay measure routins refPin must serve as start pin. It was wrong
                     implemented in the driver (refPin served as stop pin). After fixing of this
                     problem I also corrected used pins in the HUT (SPR 145135).
   09/22/11 dbaghdas We used to have only three states and drivers returned TMU_STATUS_MEASURING 
                     state every time when TMU was not in BUSY or OVERFLOW state. But after 
                     adding of TMU_STATUS_IDLE state (SPR_134625) this state become default value,
                     therefore I changed status CHECK (SPR_136872).
   06/14/11 bwhite   Add this HUT to Phoenix HUT set.
   04/18/11 dbaghdas Added test for TMU_STATUS_IDLE enum (SPR_134625)
   03/21/11 dbaghdas Corrected Frequency measurement routine in the driver (SPR_133985), and 
                     updated HUT.
   08/19/10 smardiya Updated driver to support Interval Counter and Frequency Counter measurements, 
                     added HUT for testing IC and FCmeasurements.
   05/25/10 dbaghdas Created

   Supported Tester: Diamond, Phoenix
   Required HW (Diamond): DIBU board on slot 10, Dpin96_32 board on any slot, and Dpin96_16 on the next slot
   Required HW (Phoenix):  Dpin96_32 board on any slot, and another Dpin96_32 on the next slot
   Simulator Supported: Yes

   Supported Tester Models: D10, Phoenix
   Required Load Board: None
     Note: 
     Associated Adapter Board(s): using "Site2"

     Pins           Unison Channels
     -------------------------------
     P00-P31        0-31, 132 -163
        
     PinGroups      Pins
     -------------------------------
     pinGroup1      P00  P01  P02  P03
     pinGroup2      P28  P29  P30  P31
     pinGroup3      P08  P09  P10  P11
     pinGroup2      P20  P21  P22  P23
     pinGroupFC1    P30  P31
     pinGroupFC2    P28  P29

   API's Tested:
     TMU.SetPulseWidthMeasure
     TMU.SetDelayMeasure     
     TMU.SetFrequencyMeasure
     TMU.SetPeriodMeasure
     TMU.MeasurePulseWidth   
     TMU.MeasureDelay        
     TMU.MeasureFrequency
     TMU.MeasurePeriod
     TMU.GetMeasurementType
     TMU.GetStartEdge
     TMU.GetStopEdge
     TMU.GetMeasureRefPins
     TMU.Start
     TMU.MeasureFrequencyByCount
     TMU.ReadMeasureAverage
     TMU.ReadPulseCount
     TMU.ReadGateTime  
     TMU.ReadResolution
     TMU.ReadStatus

   Instructions: run digitalTmsHUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
