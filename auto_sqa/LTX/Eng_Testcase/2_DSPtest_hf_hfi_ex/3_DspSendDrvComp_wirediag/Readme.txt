--------------------------------------------------------------------------------
===== How To Run =====
1. Mount the wirediag(HF/HFi) or FVLB1(Ex tester) loadboard.
2. Load the test program and verify the passing result.
3. Change the adapter board to the individual ones and verify the passing result.
--------------------------------------------------------------------------------
===== Test Description =====
DSPSend and DSP compare functional test.
--------------------------------------------------------------------------------
===== History =====
04/08/2008 This feature is supported from R14.5.2.
12/20/2008 PMOS.SJ20081218 FX alpha1 FVBL : x
12/20/2008 - When the pgm is saved, it asks to save the epf even if nothing is changed.
           - When the adapterboard is changed, it never passes.
           - After the pattern source/epf files save and recompiled, then capture tool says
             pattern is not loaded at all.
03/30/2009 - Added additional adapterboard objects for FX2 coverage (> 512)
05/20/2009 Added 16/32 channel mixed config adapterboard, added svm mux and dvm mux tests

