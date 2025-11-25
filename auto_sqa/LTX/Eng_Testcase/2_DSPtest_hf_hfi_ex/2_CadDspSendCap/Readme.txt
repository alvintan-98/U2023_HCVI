--------------------------------------------------------------------------------
===== How To Run =====
1. Load the test program.
2. Run and verify the passing result.
3. Change the adapter board from Single_site_ADB1 to Dual_site_ADB1.
4. Bring up the flowtool and run the "on_load" flow. And verify it's passing.
5. From the optool, Run and verify the passing result of dual site program.
===== Only if running on FX2 ====
6. Change the adapter board from Dual_site_ADB1 to Single_site_ADB1_FX232TCH.
7. Bring up the flowtool and run the "on_load" flow. And verify it's passing.
8. From the optool, Run and verify the passing result of single site program.
9. Change the adapter board from Single_site_ADB1_FX232TCH to Dual_site_ADB1_FX232TCH.
10. Bring up the flowtool and run the "on_load" flow. And verify it's passing.
11. From the optool, Run and verify the passing result of dual site program.

--------------------------------------------------------------------------------
===== Test Description =====
1. DSP send & dpro capture for  8-bit (both SVM and DVM)
2. DSP send & dpro capture for 10-bit (both SVM and DVM)
3. DSP send & dpro capture for 12-bit (both SVM and DVM)
4. DSP send & dpro capture for 18-bit (both SVM and DVM)
--------------------------------------------------------------------------------
History

04/29/2009 : Added new AdapaterBoard Single_site_ADB1_FX232TCH for FX2-32TCH testing.
             Modified number of patterns for working under both SVM and DVM mode.
             Updated test program to have both SVM and DVM checking.
01/19/2009 : If the pin card is FX2 card, needs to run DIGTL branch.
01/19/2009 : site2 fails on Dual_site_ADB under PMOS.SJ20090109 on ca-sqalx tester.
04/12/2008 : Serial capture > 16-bit fixed under PMOS.SJ20080411 build. PMOS.SJ20080411 : o.k
04/10/2008 : Serial capture > 16-bit retargetted to R15.3.0.
03/23/2007 : PMOS.SJ20070322 o.k on FX Alpha1 tester under Linux
02/01/2007 : Period sweep feature is added. Change the value on opvar. 
             StartPer, StopPer and StepSize are used to select values.
