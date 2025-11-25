--------------------------------------------------------------------------------
===== How To Run =====
1. Load the test program under the target OS.
2. Run and verify the passing result.
3. Repeat step 1. and 2. for all AdapterBoards
--------------------------------------------------------------------------------
===== Test Description =====
1. Regsend test.
2. Regcap test.
3. Regsend/cap test.
4. Spr119778 test.
5. Spr121853 test.
6. Spr124027 test.
7. Spr134152 test.(require regcap FPGA rev 86p2 or later)
--------------------------------------------------------------------------------
===== History =====
06/22/2011 : added an AdapterBoard RegSendCapS1ADB_spr134140.
             added a test block Capture_test_lw in Test RegCap_test. This is to 
             test the long word capture read interface.
04/27/2011 : added spr134152 test. For this test to pass, regcap FPGA rev 86p2
             or later is needed.
01/30/2009 : R15.3.X.SJ20090129 expands the revrev80 support to all pec types.
             The PECFX/PECHV/PECHD passing. PECHS failing.
01/19/2009 : PMOS.SJ20090109 fails on MSB/LSB mixup mode test on FX alpha1 tester.
