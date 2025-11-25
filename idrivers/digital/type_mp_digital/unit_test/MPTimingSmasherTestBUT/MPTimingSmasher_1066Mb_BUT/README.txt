MPTimingSmasher_1066Mb_BUT.ut

   Purpose: Validate the timing integrity of the MP1 instrument
            in 1066Mb mode. Loop back between pins used where
            one pin drives and another pin compares. For each
            test done in one direction the same is implemented in 
            the opposite direction where applicable. The tests execute
            functional pattern and capture data. The tests also enable 
            data integrity snoopers built into the firmware itself.

   Owner:   
   Created: 2-23-2016

   History:
   Date:        Name    Description of change                   
   ================================================
   02-23-2016   JSL     Created Timing Smasher tests, SPR161306.
                        Disabled Snooper function(checkData()) because of pin failures.

   Supported Tester Model: DMDx

        Required HW: Any MP1 instrument in any slot
                                                 
        Required Load Board Name:   Tornado Loopback Adapter 912-1575-00
        Associated Adapter Board:   AdapterBoard_MP1_slot0_slot1
        Simulation Supported:       Yes

   Test items :
        TimingSmasher1066M_Ports_13 : Ports 0 and 2 drive, ports 1 and 3 compare
        TimingSmasher1066M_Ports_02 : Ports 1 and 3 drive, ports 0 and 2 compare
        LongPattern_63320Mb_02_13 : Ports 0 and 2 drive, ports 1 and 3 compare
        LongPattern_63320Mb_13_02 : Ports 1 and 3 drive, ports 0 and 2 compare

   Test channels :  _13 and _02
        Port 0 : P0D0 + P0D1 + P0D2 + P0D3 + P0D4 + P0D5 + P0D6 + P0D7 + P0D8 + P0CP
        Port 1 : P1D0 + P1D1 + P1D2 + P1D3 + P1D4 + P1D5 + P1D6 + P1D7 + P1D8 + P1CP
        Port 2 : P2D0 + P2D1 + P2D2 + P2D3 + P2D4 + P2D5 + P2D6 + P2D7 + P2D8 + P2CP
        Port 3 : P3D0 + P3D1 + P3D2 + P3D3 + P3D4 + P3D5 + P3D6 + P3D7 + P3D8 + P3CP

   Test Condition : Smasher tests
        Levels : Vih/Vil=3.0/0.0V, Vref=Vtt=1.5V
        Pattern : PRBS15. Slip 1 bit by a channel.
        Pattern length : 4096(vectors) * 8(data ratio) = 32768 (cycles)
                         32768(cycles) * 20(loops) = 655360 (cycles) 

   Test Condition : Long Pattern tests
        Levels : Vih/Vil=3.0/0.0V, Vref=Vtt=1.5V
        Pattern : PRBS15. Slip 1bit by a channel.
        Pattern length : 4096(vectors) * 8(bits) = 32768 ( cycles )
                         32768 (cycles) * 20(loops) = 655360 (cycles) Normal pattern length 
                         32768(Cycles)*2000000(loop count) = 65,536,000,000(Cycles).  long pattern cycle count
                         65,536,000,000(Cycles) * 0.947266ns(Period) = 62.080024576 sec.

   Test procedure : Smasher tests
        Each test sweeps frequency from 533M to 1066M by 192 steps.
            Each frequency sweeps strobe from 300pS to 300pS + 1/frequency by 100 steps.
            - Check 50% eye and holes.
            Each frequency sweeps drive from 300pS to 300pS + 1/frequency by 100 steps.
              - Set strobe at 300pS + 1/frequency.
              - Check 50% eye and holes.
            Each frequency capture data between XPAT and MPAT
              - Set strobe at (300pS + 1/frequency)/2
              - Snooper test

   Operator Variable
       En_TimingSmasher1066M_Ports_13	   TRUE
       En_TimingSmasher1066M_Ports_02      TRUE 
       En_LongPattern_65536Mb_Ports_02_13  TRUE
       En_LongPattern_65536Mb_Ports_13_02  TRUE
       PeriodWalkStartStep                   -1  min to max
       PeriodWalkStopStep                    -1  min to max
       StrobeMarkerStartStep                 -1  min to max
       StrobeMarkerStopStep                  -1  min to max
       DriveMarkerStartStep                  -1  min to max
       DriveMarkerStopStep                   -1  min to max
       EnableStrobeSweep_13                TRUE
       EnableDriveSweep_13                 TRUE
       EnableDataCaptureSweep_13           TRUE
       EnableStrobeSweep_02                TRUE
       EnableDriveSweep_02                 TRUE
       EnableDataCaptureSweep_02           TRUE
       CombinePorts                       FALSE
       DataLogAll                         FALSE
       LongPatternFrequencyIndex            190 Long pattern frequency 1055Mb
       DataCaptureLogLimit                  512 


   Test procedure : Long pattern tests
        Test normal pattern
            - Set Frequency at 533M.
        Test long pattern
            - Set Frequency at 1055M.
      
   Test time : about 45 ~ 46 minutes.
               _13 and _02 : 43 minutes
               _13 and _02 long pattern : 124.9 seconds
  
----------------------------------------------------------------------------------


