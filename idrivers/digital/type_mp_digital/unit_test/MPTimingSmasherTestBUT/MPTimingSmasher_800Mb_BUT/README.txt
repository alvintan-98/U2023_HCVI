MPTimingSmasher_1066Mb_BUT.ut

   Purpose: Validate the timing integrity of the MP1 instrument
            in 800Mb mode. Loop back between pins used where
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
        Simulation Supported:       Yes.

   Test items :
        TimingSmasher800M_Ports_135 : Drive ports 0, 2, 4, and 6. Compare ports 1, 3, and 5.
        TimingSmasher800M_Ports_024 : Drive ports 1, 3, 5, and 6. Compare ports 0, 2, and 4.
        TimingSmasher800M_Ports_026 : Drive ports 1, 3, 4, and 5. Compare ports 0, 2, and 6.

   Test channels : 0246 - 135 
        Port 0 : P0D0 + P0D1 + P0D2 + P0D3 + P0D4 + P0D5 + P0D6 + P0D7 + P0D8 + P0CP
        Port 1 : P1D0 + P1D1 + P1D2 + P1D3 + P1D4 + P1D5 + P1D6 + P1D7 + P1D8 + P1CP
        Port 2 : P2D0 + P2D1 + P2D2 + P2D3 + P2D4 + P2D5 + P2D6 + P2D7 + P2D8 + P2CP
        Port 3 : P3D0 + P3D1 + P3D2 + P3D3 + P3D4 + P3D5 + P3D6 + P3D7 + P3D8 + P3CP
        Port 4 : P4CP + P4D8 + P4D6 + P4D7 + P6D6 + P6D7
        Port 5 : P5D0 + P5D1 + P5D2 + P5D3 + P5D4 + P5D5 + P5D6 + P5D7 + P5CP
        Port 6 : P6D6 + P6D7 + P6CP

   Test channels : 1356 - 024 
        Port 0 : P0D0 + P0D1 + P0D2 + P0D3 + P0D4 + P0D5 + P0D6 + P0D7 + P0D8 + P0CP
        Port 1 : P1D0 + P1D1 + P1D2 + P1D3 + P1D4 + P1D5 + P1D6 + P1D7 + P1D8 + P1CP
        Port 2 : P2D0 + P2D1 + P2D2 + P2D3 + P2D4 + P2D5 + P2D6 + P2D7 + P2D8 + P2CP
        Port 3 : P3D0 + P3D1 + P3D2 + P3D3 + P3D4 + P3D5 + P3D6 + P3D7 + P3D8 + P3CP
        Port 4 : P4D0 + P4D1 + P4D2 + P4D3 + P4D4 + P4D5 + P4D6 + P4D7 + P4D8 + P4CP
        Port 5 : P5D4 + P5D5 + P5D2 + P5D0
        Port 6 : P6D0 + P6D1 + P6D2 + P6D3 + P6D4 + P6D5 

   Test channels : 1346 - 026 
        Port 0 : P0D0 + P0D1 + P0D2 + P0D3 + P0D4 + P0D5 + P0D6 + P0D7 + P0D8 + P0CP
        Port 1 : P1D0 + P1D1 + P1D2 + P1D3 + P1D4 + P1D5 + P1D6 + P1D7 + P1D8 + P1CP
        Port 2 : P2D0 + P2D1 + P2D2 + P2D3 + P2D4 + P2D5 + P2D6 + P2D7 + P2D8 + P2CP
        Port 3 : P3D0 + P3D1 + P3D2 + P3D3 + P3D4 + P3D5 + P3D6 + P3D7 + P3D8 + P3CP
        Port 4 : P4D0 + P4D1 + P4D2 + P4D3 + P4D4 + P4D5
        Port 5 : P5D6 + P5D7 + P5CP
        Port 6 : P6D0 + P6D1 + P6D2 + P6D3 + P6D4 + P6D5 + P6D6 + P6D7 + P6CP

   Test Condition : 
        Levels : Vih/Vil=3.0/0.0V, Vref=Vtt=1.5V
        Pattern : PRBS15. Slip 1 bit by a channel.
        Pattern length : 4096(vectors) * 8(data ratio) = 32768 (cycles)
                         32768(cycles) * 20(loops) = 655360 (cycles) 

   Operator Variable
       En_TimingSmasher800M_Ports_153	   TRUE
       En_TimingSmasher800M_Ports_024      TRUE 
       En_TimingSmasher800M_Ports_026      TRUE 
       PeriodWalkStartStep                   -1   min to max
       PeriodWalkStopStep                    -1   min to max
       StrobeMarkerStartStep                 -1   min to max
       StrobeMarkerStopStep                  -1   min to max
       DriveMarkerStartStep                  -1   min to max
       DriveMarkerStopStep                   -1   min to max
       EnableStrobeSweep_135               TRUE
       EnableDriveSweep_135                TRUE
       EnableDataCaptureSweep_135          TRUE
       EnableStrobeSweep_024               TRUE
       EnableDriveSweep_024                TRUE
       EnableDataCaptureSweep_024          TRUE
       EnableStrobeSweep_026               TRUE
       EnableDriveSweep_026                TRUE
       EnableDataCaptureSweep_026          TRUE
       CombinePorts                       FALSE
       DataLogAll                         FALSE
       DataCaptureLogLimit                  512 
   
   Test procedure :
        Each test sweeps frequency from 796.887M to 800M by 2 steps.
            Each frequency sweeps strobe from 300pS to 300pS + 1/frequency by 100 steps.
            - Check 50% eye and holes.
            Each frequency sweeps drive from 300pS to 300pS + 1/frequency by 100 steps.
              - Set strobe at 300pS + 1/frequency.
              - Check 50% eye and holes.
            Each frequency capture data between XPAT and MPAT
              - Set strobe at (300pS + 1/frequency)/2
              - Snooper test

  Test time : about 100 ~ 102 seconds.
----------------------------------------------------------------------------------
