--------------------------------------------------------------------------------
===== How To Run =====
1. Load the program under the target build.
2. From the optool, turn on datalog and run/verify the passing result.

--------------------------------------------------------------------------------
===== Test items =====
1. MSD_basic_func_test
-> Basic msd function test.
-> Checks passing condition and failing condition.

2. Spr119498_test
-> The DPACM memory was not loaded correctly in DVM mode.
-> DSPSend & RegCap are used to check DPACM loading problem in SVM/DVM mode.
-> "CPM call DPM" is also checked to cover LDA loading function in SVM/DVM.

--------------------------------------------------------------------------------
===== History =====
03/05/2009 : R15.3.X.SJ20090304 ok on all test.
03/03/2009 : Spr124424 fix is in R15.4.X 
02/24/2009 : If the adapter board is changed, the on_load flow has to be executed
             as the msd pattern load happens for the different adapterboard.
02/05/2009 : R15.3.X.SJ20090204D/R15.4.X.SJ20090204D ok
02/05/2009 : If the adapterboard is changed to different one after the first run, it fails.
