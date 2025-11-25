Readme File

TEST NAME: DC_GTOM_testcase

Program Name : DC_GTOM_testcase.eva

LTX Apps engineer: Layne Orr
Location: /vobs/auto_sqa/LTX/DC_GTOM_testcase
Size of Program:    54 Bytes
Tester types:       VX5 
Number of Sites:    4 

NOTE:

1. Can be run on R12.2.0 and further releases.
2. Program has been modified to run on the simulator by Layne Orr.
3. Program can only be run on a VX5 tester / simulator .

Runs on Simulator:       Yes
Runs on Tester:          Yes (With a special loadboard)
Needs Special simulator: No 
Needs tpfusion:          NO  (Can be run using launcher also)
Are Directories clean:   Yes
Are Patterns Compiled:   Yes
Has Read me file:        Yes
Are test methods GCC compliant ? There are NO test methods in this application

TEST TYPE: DC_GTOM_testcase Application

TEST EXECUTION METHOD: Manual

RELEASE: R12.2.0

PERSON: Layne Orr
 
TEST APPLICATION: DC_GTOM_testcase.eva

TEST DESCRIPTION:
Testing DC_GTOM_testcase application.

Note:  When taking TTM data, clear out the STDFV4 datalog entry in the datalog setup.


----------  enVision run-time Executive program  - Testhead 1  ----------
            R12.2.0.SJ0301:VX4 Library: 600.0
            Licensed VX5: SCAN, MTO, CHFM, VX1250


--------------------------------------------------------------------------------
                         enVision_AsciiDL,  Version 2.0
--------------------------------------------------------------------------------

Program Name:              Shell_Program
Start Time:                Wed Mar  2 15:09:56 2005
Device Name:               
Lot Retest:                N
Lot ID:                    
Sublot ID:                 
Tester Node Name:          ultrachip
Test Head:                 1
Tester Type:               Fusion_HFi
Serial Number:             
Operator ID:               
enVision Version:          R12.2.0.SJ0301
FAB ID:                    
Active Flow:               Basic_Flow

Site Description:
  Site Count:              4
  Site Numbers:            1 2 3 4
  Prober/Handler ID:       
  Active Adapter Board:    Simple_Board

  Test No.  P/F  Site    Minimum         Measured          Maximum        Pin Name        Test Description
  --------  ---  ----    -------         --------          -------        --------        ----------------
   1000001          1    -50.030 mV        30.000 uV        50.030 mV     Pin000          PPMU/FI_PPMU_Zero_DCtest/DCtest_0A
                                           30.000 uV                      Pin001         
                                           30.000 uV                      Pin002         
                                           30.000 uV                      Pin003         
   1000001          2    -50.030 mV        30.000 uV        50.030 mV     Pin000          PPMU/FI_PPMU_Zero_DCtest/DCtest_0A
                                           30.000 uV                      Pin001         
                                           30.000 uV                      Pin002         
                                           30.000 uV                      Pin003         
   1000001          3    -50.030 mV        30.000 uV        50.030 mV     Pin000          PPMU/FI_PPMU_Zero_DCtest/DCtest_0A
                                           30.000 uV                      Pin001         
                                           30.000 uV                      Pin002         
                                           30.000 uV                      Pin003         
   1000001          4    -50.030 mV        30.000 uV        50.030 mV     Pin000          PPMU/FI_PPMU_Zero_DCtest/DCtest_0A
                                           30.000 uV                      Pin001         
                                           30.000 uV                      Pin002         
                                           30.000 uV                      Pin003         

  Test No.  P/F  Site    Minimum         Measured          Maximum        Pin Name        Test Description
  --------  ---  ----    -------         --------          -------        --------        ----------------
   4000001          1    950.000 uA         1.000 mA         1.050 mA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_1V
                                            1.000 mA                      Pin001         
                                            1.000 mA                      Pin002         
                                            1.000 mA                      Pin003         
   4000001          2    950.000 uA         1.000 mA         1.050 mA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_1V
                                            1.000 mA                      Pin001         
                                            1.000 mA                      Pin002         
                                            1.000 mA                      Pin003         
   4000001          3    950.000 uA         1.000 mA         1.050 mA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_1V
                                            1.000 mA                      Pin001         
                                            1.000 mA                      Pin002         
                                            1.000 mA                      Pin003         
   4000001          4    950.000 uA         1.000 mA         1.050 mA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_1V
                                            1.000 mA                      Pin001         
                                            1.000 mA                      Pin002         
                                            1.000 mA                      Pin003         
   4010001          1     -1.050 mA        -1.000 mA      -950.000 uA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_neg_1V
                                           -1.000 mA                      Pin001         
                                           -1.000 mA                      Pin002         
                                           -1.000 mA                      Pin003         
   4010001          2     -1.050 mA        -1.000 mA      -950.000 uA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_neg_1V
                                           -1.000 mA                      Pin001         
                                           -1.000 mA                      Pin002         
                                           -1.000 mA                      Pin003         
   4010001          3     -1.050 mA        -1.000 mA      -950.000 uA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_neg_1V
                                           -1.000 mA                      Pin001         
                                           -1.000 mA                      Pin002         
                                           -1.000 mA                      Pin003         
   4010001          4     -1.050 mA        -1.000 mA      -950.000 uA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_neg_1V
                                           -1.000 mA                      Pin001         
                                           -1.000 mA                      Pin002         
                                           -1.000 mA                      Pin003         

  Test No.  P/F  Site    Minimum         Measured          Maximum        Pin Name        Test Description
  --------  ---  ----    -------         --------          -------        --------        ----------------
  14000001          1    950.000 mV         1.000 V          1.050 V      Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_1mA
                                            1.000 V                       Pin001         
                                            1.000 V                       Pin002         
                                            1.000 V                       Pin003         
  14000001          2    950.000 mV         1.000 V          1.050 V      Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_1mA
                                            1.000 V                       Pin001         
                                            1.000 V                       Pin002         
                                            1.000 V                       Pin003         
  14000001          3    950.000 mV         1.000 V          1.050 V      Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_1mA
                                            1.000 V                       Pin001         
                                            1.000 V                       Pin002         
                                            1.000 V                       Pin003         
  14000001          4    950.000 mV         1.000 V          1.050 V      Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_1mA
                                            1.000 V                       Pin001         
                                            1.000 V                       Pin002         
                                            1.000 V                       Pin003         
  14010001          1     -1.050 V         -1.000 V       -950.000 mV     Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_neg_1mA
                                           -1.000 V                       Pin001         
                                           -1.000 V                       Pin002         
                                           -1.000 V                       Pin003         
  14010001          2     -1.050 V         -1.000 V       -950.000 mV     Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_neg_1mA
                                           -1.000 V                       Pin001         
                                           -1.000 V                       Pin002         
                                           -1.000 V                       Pin003         
  14010001          3     -1.050 V         -1.000 V       -950.000 mV     Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_neg_1mA
                                           -1.000 V                       Pin001         
                                           -1.000 V                       Pin002         
                                           -1.000 V                       Pin003         
  14010001          4     -1.050 V         -1.000 V       -950.000 mV     Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_neg_1mA
                                           -1.000 V                       Pin001         
                                           -1.000 V                       Pin002         
                                           -1.000 V                       Pin003         


Device Results:
  Site  Device ID       X Coord  Y Coord   P/F  SW Bin No.    HW Bin No.  Test Count  Status
  ----  ---------       -------  -------   ---  ----------    ----------  ----------  ------
     1  25                                               1             1           5        
     2  26                                               1             1           5        
     3  27                                               1             1           5        
     4  28                                               1             1           5        

  Test No.  P/F  Site    Minimum         Measured          Maximum        Pin Name        Test Description
  --------  ---  ----    -------         --------          -------        --------        ----------------
   1000001          1    -50.030 mV        30.000 uV        50.030 mV     Pin000          PPMU/FI_PPMU_Zero_DCtest/DCtest_0A
                                           30.000 uV                      Pin001         
                                           30.000 uV                      Pin002         
                                           30.000 uV                      Pin003         
   1000001          2    -50.030 mV        30.000 uV        50.030 mV     Pin000          PPMU/FI_PPMU_Zero_DCtest/DCtest_0A
                                           30.000 uV                      Pin001         
                                           30.000 uV                      Pin002         
                                           30.000 uV                      Pin003         
   1000001          3    -50.030 mV        30.000 uV        50.030 mV     Pin000          PPMU/FI_PPMU_Zero_DCtest/DCtest_0A
                                           30.000 uV                      Pin001         
                                           30.000 uV                      Pin002         
                                           30.000 uV                      Pin003         
   1000001          4    -50.030 mV        30.000 uV        50.030 mV     Pin000          PPMU/FI_PPMU_Zero_DCtest/DCtest_0A
                                           30.000 uV                      Pin001         
                                           30.000 uV                      Pin002         
                                           30.000 uV                      Pin003         

  Test No.  P/F  Site    Minimum         Measured          Maximum        Pin Name        Test Description
  --------  ---  ----    -------         --------          -------        --------        ----------------
   4000001          1    950.000 uA         1.000 mA         1.050 mA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_1V
                                            1.000 mA                      Pin001         
                                            1.000 mA                      Pin002         
                                            1.000 mA                      Pin003         
   4000001          2    950.000 uA         1.000 mA         1.050 mA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_1V
                                            1.000 mA                      Pin001         
                                            1.000 mA                      Pin002         
                                            1.000 mA                      Pin003         
   4000001          3    950.000 uA         1.000 mA         1.050 mA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_1V
                                            1.000 mA                      Pin001         
                                            1.000 mA                      Pin002         
                                            1.000 mA                      Pin003         
   4000001          4    950.000 uA         1.000 mA         1.050 mA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_1V
                                            1.000 mA                      Pin001         
                                            1.000 mA                      Pin002         
                                            1.000 mA                      Pin003         
   4010001          1     -1.050 mA        -1.000 mA      -950.000 uA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_neg_1V
                                           -1.000 mA                      Pin001         
                                           -1.000 mA                      Pin002         
                                           -1.000 mA                      Pin003         
   4010001          2     -1.050 mA        -1.000 mA      -950.000 uA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_neg_1V
                                           -1.000 mA                      Pin001         
                                           -1.000 mA                      Pin002         
                                           -1.000 mA                      Pin003         
   4010001          3     -1.050 mA        -1.000 mA      -950.000 uA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_neg_1V
                                           -1.000 mA                      Pin001         
                                           -1.000 mA                      Pin002         
                                           -1.000 mA                      Pin003         
   4010001          4     -1.050 mA        -1.000 mA      -950.000 uA     Pin000          PPMU/FV_PPMU_DCtest/DCtest_neg_1V
                                           -1.000 mA                      Pin001         
                                           -1.000 mA                      Pin002         
                                           -1.000 mA                      Pin003         

  Test No.  P/F  Site    Minimum         Measured          Maximum        Pin Name        Test Description
  --------  ---  ----    -------         --------          -------        --------        ----------------
  14000001          1    950.000 mV         1.000 V          1.050 V      Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_1mA
                                            1.000 V                       Pin001         
                                            1.000 V                       Pin002         
                                            1.000 V                       Pin003         
  14000001          2    950.000 mV         1.000 V          1.050 V      Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_1mA
                                            1.000 V                       Pin001         
                                            1.000 V                       Pin002         
                                            1.000 V                       Pin003         
  14000001          3    950.000 mV         1.000 V          1.050 V      Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_1mA
                                            1.000 V                       Pin001         
                                            1.000 V                       Pin002         
                                            1.000 V                       Pin003         
  14000001          4    950.000 mV         1.000 V          1.050 V      Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_1mA
                                            1.000 V                       Pin001         
                                            1.000 V                       Pin002         
                                            1.000 V                       Pin003         
  14010001          1     -1.050 V         -1.000 V       -950.000 mV     Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_neg_1mA
                                           -1.000 V                       Pin001         
                                           -1.000 V                       Pin002         
                                           -1.000 V                       Pin003         
  14010001          2     -1.050 V         -1.000 V       -950.000 mV     Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_neg_1mA
                                           -1.000 V                       Pin001         
                                           -1.000 V                       Pin002         
                                           -1.000 V                       Pin003         
  14010001          3     -1.050 V         -1.000 V       -950.000 mV     Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_neg_1mA
                                           -1.000 V                       Pin001         
                                           -1.000 V                       Pin002         
                                           -1.000 V                       Pin003         
  14010001          4     -1.050 V         -1.000 V       -950.000 mV     Pin000          PPMU/FI_PPMU_NonZero_DCtest/DCtest_neg_1mA
                                           -1.000 V                       Pin001         
                                           -1.000 V                       Pin002         
                                           -1.000 V                       Pin003         


Device Results:
  Site  Device ID       X Coord  Y Coord   P/F  SW Bin No.    HW Bin No.  Test Count  Status
  ----  ---------       -------  -------   ---  ----------    ----------  ----------  ------
     1  29                                               1             1           5        
     2  30                                               1             1           5        
     3  31                                               1             1           5        
     4  32                                               1             1           5        

