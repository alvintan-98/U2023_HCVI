----------------------------------------------------------------------
===== How To Run =====
1. Load the test program and run/verify the passing result.
2. Click the Operator Variable button and change "FULLTEST" to true.
3. Test and verify the passing result.
4. Change the adapter board to 2/4/8-site and run/verify the passing result.
----------------------------------------------------------------------
===== History =====
12/02/2007 : 1site adapterobard is added.
             PMOS.SJ20071130D s50016 o.k
07/11/2007 : 8site adapterboard is added.
04/23/2007 : PatRunningTest subflow on OnStart and CheckPatRunningOnPwrDn 
             node on powerdown flow are added to check spr113486 & 107067.

03/23/2007 : FX1 PMOS.SJ20070322 o.k

03/04/2007 : R14.3.2 o.k except CPM_KATest(Keep Alive Mode test).
             This test is updated as the software implement is 
             not done correctly.(SPR 111792). It passes from PMOS.SJ20070302.
12/03/2008 : R15.2.1.P1 pass full tests except KA mode
12/04/2008 : KA mode fails caused by spr120070. That is correct fix and this 
             SQA pgm was not updated to reflect that fix.
             PMOS.SJ20081203 build passes on KA test.
01/19/2009 : PMOS.SJ20090109 passes on ca-sqalx tester.             
03/16/2009 : Timing_test.eva pgm is fused into cadence dig_ck.
03/16/2009 : The result of EX simulator comes with broken pipe in other than single
             site adapter board.
----------------------------------------------------------------------
===== Test Description =====
1.  CPM_BurstTest
2.  CPM_BurstTestDVM
3.  CPM_FailFlagTest
4.  CPM_FailFlagTest_HW_MS
5.  CPM_FlagTest
6.  CPM_JmpTest
7.  CPM_KATest
8.  CPM_LastVectorTest
9.  CPM_LoopCounterTest
10. CPM_MatchLoopTest
11. CPM_MatchLoopTest_HW_MS
12. AppMatchLoopTest
13. CPM_OverlayTest
14. CPM_OverlayTest2  
15. CPM_PatchPatternTest 
16. CPM_RepeatTest
17. CPM_SwitchTest
18. CPM_SwitchTest1
19. CPM_SwitchTest2
20. CPM_DSPSend8BitSerial
21. CPM_DSPSendHigh
22. CPM_DSPSendInit2
23. CPM_DSPSendRamp
24. CPM_DSPSendRampAllPins
25. CPM_DSPSendRampPar
26. CPM_Capture1MParallel16Test
27. CPM_Capture1MSerial16Test
28. CPM_CaptureRampAllPins
29. CPM_CaptureRampPar
30. RegIOTest
31. WaitTest
