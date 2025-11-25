HUT: MP_WFCompilerHUT.ut
------------------------

   Purpose:   1) The purpose of this test suite is to use a functional burst to verify the static pin 
                 modes operations on hardware.  The test will be set up with multiple sub-component 
                 functional checks, walking through each of the supported modes for MP instrument in
                 the following table:

                 Drive        Compare         Termination        Differential
                 -----        ------          -----------        ------------
                 DriveOn      Mask            Off                None
                 DriveOff     Pattern         Vtt                Input
                 Pattern                                         Output
                 DriveHigh                                       Bidirect
                 DriveLow
 
                 Tests:  RunFocusCal
                         BasicFunctionalBurst
                         PinMode_DriverOn
                         PinMode_DriverHigh
                         PinMode_DriverLow
                         PinMode_DriverOff
                         PinMode_DriverPattern
                         PinMode_ComparatorMask
                         PinMode_ComparatorPattern
                         PinMode_DriverDifferential
                         PinMode_ComparatorDifferential
                         PinMode_DriverComparatorDifferential
                         PinMode_TermOff
                         PinMode_TermVTT

              2) To exersize all valid period settings of the MP1 instrument between 533.33Mb and 800.00Mb
                 across the various ports.

                 Tests:  PeriodCheck_Ports_135
                         PeriodCheck_Ports_024
                         PeriodCheck_Ports_026
 
              3) To exersize the UI correction code.

                 Test:   CorrectUI

      
   Instructions on hardware:  - Diamondx config:             One or two MP1 (Tornado) instruments in any slot of a Diamondx (slot 0-19, slot 32-51)
                              - Loadboard:                   Tornado Instrument Loopback Adapter 912-1575-00
                              - Adapterboard:                AdapterBoard_MP1 
                              - Execute from command line:   MP_WFCompilerHUT.ut from a command line.
                              - Expected result:             All test pass (test count = 18)


   Instructions in simulation mode: 
                              - Same as above, except the program (MP_WFCompilerHUT.una) needs to be loaded from Optool


   History:

      Date:         Name    Description of change
      ============  ======  ================================
      Dec 04, 2013  FDN     Initial creation
      May 07, 2013  HFZ     Integrated all tests on HW
      Jul 25, 2014  HFZ     Fixed the Pat_DrvCmpDiff.uno pattern by allowing sufficient RTD upon direction change
      Apr 22, 2015  HFZ     Enabled the 128 period functional tests by default
                            Added DSP-Capture as part of the 128 period tests
      Jul 08, 2015  HFZ     Added a "CorrectUI" test. It excersizes the TxCorrect4UISlip and RxCorrect2UISlip
                            code of the ResourceAllocator. The first version of this test was introduced on 6/29.
      Feb 16, 2016  HFZ     Added operator variables to control the frequency shmoo range.
