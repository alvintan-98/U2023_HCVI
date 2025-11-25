--------------------------------------------------------------------------------
===== How To Run =====
1. Load the test program under the target OS.
2. Run and verify the passing result.
3. Change the adapter board from "MBistADB_2s" to "MBistADB_1s" and verify passing result.

--------------------------------------------------------------------------------
===== Test Description =====
1. TIMBSerial test.
2. TIMBMatch test.
3. TIMBInfiniteMatch test.
4. TIMB KAPmode test.
--------------------------------------------------------------------------------
===== History =====

03/23/2007 : PMOS.SJ20070322 o.k on FX Alpha1 tester under Linux
10/08/2008 : R15.2.1.SJ20081008 o.k on s50006 MX tester.
12/21/2008 : PMOS.SJ20081218 ok on FX alpha1 tester
----------------------------------------------------------------------------
===== MemBist Check program =====

1. shmem +C31 bits -h tr_apg_select 0x1000
-> shmem bit wring is done by "OnLoad" flow.

The above shmem command will increment the LDA DPMAddr on each execution
by the amount of fail bit word size. This testcase has 8 for that.

The dpm addr will start from 64 and on each run it will be increased
to 72, 80, ...

2. MBist pass condition

MBDone = FAIL
MBFAIL = x
MBLog  = x

done:  fail: | status:
----------------------
Pass   Pass  | No fail was found on the previous execution.  mBIST is still running.
Pass   Fail  | A fail word(s) collected on data_pin during previous pattern execution.
Fail   Pass  | mBIST engine has run to completeion, no fail captured during the 
             | previous pattern execution.
Fail   Fail  | mBIST engine has run to completeion, fail word(s) collected on 
               data_pin during last pattern execution.

3. In order to see the debug info, change the "DebugInfoPrint" OpVar to TRUE.

================================================================================
===== The passing dataviewer display =====
Debug info for Frame[0] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 80
  Result_data[000001] for site 1 = 0x12000000
Debug info for Frame[1] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 77
  Result_data[000002] for site 1 = 0x34000000
Debug info for Frame[2] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 77
  Result_data[000003] for site 1 = 0x56000000
Debug info for Frame[3] for site 1: BistFail Pin => PASS, BistDone Pin = FAIL, 
    NumSlogs = 8, TestCount last exec = 77

  TIMemoryBist Result Summary
  ===========================
  Site [1] - BitMap Creation Microflow: ((Null))
              boolean_result (TRUE), frames_collected (3), return_status (EVMB_Status_Complete)
Debug info for Frame[0] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 994
  Result_data[000001] for site 1 = 0x12000000
Debug info for Frame[1] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 1655
  Result_data[000002] for site 1 = 0x34000000
Debug info for Frame[2] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 2441
  Result_data[000003] for site 1 = 0x56000000
Debug info for Frame[3] for site 1: BistFail Pin => PASS, BistDone Pin = FAIL, 
    NumSlogs = 8, TestCount last exec = 28379

  TIMemoryBist Result Summary
  ===========================
  Site [1] - BitMap Creation Microflow: ((Null))
              boolean_result (TRUE), frames_collected (3), return_status (EVMB_Status_Complete)
Debug info for Frame[0] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 985
  Result_data[000001] for site 1 = 0x12000000
Debug info for Frame[1] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 1640
  Result_data[000002] for site 1 = 0x34000000
Debug info for Frame[2] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 2420
  Result_data[000003] for site 1 = 0x56000000
Debug info for Frame[3] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 3200
  Result_data[000004] for site 1 = 0x12000000
Debug info for Frame[4] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 3980
  Result_data[000005] for site 1 = 0x34000000
Debug info for Frame[5] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 1900
  Result_data[000006] for site 1 = 0x34000000
Debug info for Frame[6] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 2680
  Result_data[000007] for site 1 = 0x56000000
Debug info for Frame[7] for site 1: BistFail Pin => PASS, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 5000

  TIMemoryBist Result Summary
  ===========================
  Site [1] - BitMap Creation Microflow: ((Null))
              boolean_result (TRUE), frames_collected (7), return_status (EVMB_Status_Complete)

  Test No.  P/F  Site    Minimum         Measured          Maximum        Pin Name        Test Description
  --------  ---  ----    -------         --------          -------        --------        ----------------
   5015001          1       5000             5000             5000                        Mbist_cycle_timeout/TIMBInfiniteMatchTest/Check_Mbist_cycle_timeout
Debug info for Frame[0] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 79
  Result_data[000001] for site 1 = 0x12000000
Debug info for Frame[1] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 76
  Result_data[000002] for site 1 = 0x34000000
Debug info for Frame[2] for site 1: BistFail Pin => FAIL, BistDone Pin => PASS, 
    NumSlogs = 8, TestCount last exec = 76
  Result_data[000003] for site 1 = 0x56000000
Debug info for Frame[3] for site 1: BistFail Pin => PASS, BistDone Pin = FAIL, 
    NumSlogs = 8, TestCount last exec = 76

  Test No.  P/F  Site    Minimum         Measured          Maximum        Pin Name        Test Description
  --------  ---  ----    -------         --------          -------        --------        ----------------
   2005001          1   33554432         33554432         33554432                        Keep Alive Pattern has to be running/TIMBKAPModeTest/CheckKAPmode

  TIMemoryBist Result Summary
  ===========================
  Site [1] - BitMap Creation Microflow: (Test_Register_UF)
              boolean_result (TRUE), frames_collected (3), return_status (EVMB_Status_Complete)


Device Results:
  Site  Device ID       X Coord  Y Coord   P/F  SW Bin No.    HW Bin No.  Test Count  Status
  ----  ---------       -------  -------   ---  ----------    ----------  ----------  ------
     1  2                                                1             1           2        
