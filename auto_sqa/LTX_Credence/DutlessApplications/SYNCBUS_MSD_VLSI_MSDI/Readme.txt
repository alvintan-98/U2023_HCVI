This test case came from Archie Kim and Henk Zantman and was originally tittled 0_V0_MSD_VLSI_MSDI.
This test verifies the VLSI Sync Bus, The MSD Sync Bus, The MSDI Sync Bus the Sync Bus to OVI and 
TMBD3 digital pin to SynBus models are all operational.

Hardware required to run:
Tester with FX1 or FX2 Digital (minimum pin count 32)
Tester with TMBD3
FVLB loadboard

--------------------------------------------------------------------------------
===== How To Run =====
1. Load the test program "Check_syncbus.eva" under the target build.
2. Turn on datalog and run/verify the passing result.
3. Change the adapter board to "ADB1S_0016_0031" and verify the passing result.
4. If on a tester with FX2 digital Change adapterboard to "ADB2S_0528_0575" and verify passing result
5. Unload program and load the program "Check_syncbus_ovi.eva" Turn on data log and verify the passing result.
6. Unload program and load the program "Check_syncbus_tmbd3.eva" Turn on data log and verify the passing result.
--------------------------------------------------------------------------------

Passing criteria for this test:
--------------------------------------------------------------------------------
This test can only be marked a pass in the sqa spreadsheet if the following criteria are met:
1) all 3 programs where loaded and run successfully including switching the adaptor board object in
step 3 and 4 (if FX2 present) of how to run
Any other result requires failing the test and submitting an SPR.

--------------------------------------------------------------------------------
===== History =====
04/06/2009 : updated readme to SQA needs  --- orignal Readme left intact  -- JEP
01/19/2009 : PMOS.SJ20090109 passes on ca-sqalx tester.
