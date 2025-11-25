Test Case: DspSendDrvComp_wirediag 

Valid Releases: => R14.5.2 and later versions

Hardware needed: 
                - X series Tester with FX1 Digital or FX2 hardwar
	        - Loadboard: wirediag(HF/HFi) or FVLB1/FVLB2(Ex tester) 
		
Responsible Engineer: unknown

Purpose
this testing is to verify DSPSend and DSP compare functionalities

Instructions:
This test should be run during every pass of SQA.  

1. Mount the wirediag(HF/HFi) or FVLB1/FVLB2 (Ex tester) loadboard.
2. Load the test program and verify the passing result.
3. Change the adapter board to the individual ones and verify the passing result.
Note:
The extra step may be required when switching the adapter board from FVLB2 type to FVLB1 type:
4. click onload and hit Test on flow tool (clear up memory and restore the initial test status). 

   	FVLB2 type adpater boards
		FVLB2_ADB_1s_wd_ch00_ch16
		FVLB2_ADB_1s_wd_ch512_ch16_mixed
		FVLB2_ADB_1s_wd_ch512_ch528
	FVLB1 type adpater boards
		FVLB1_1s_wd_ch00_ch16
		FVLB1_1s_wd_ch32_ch48
		FVLB1_2s_wd_ch00_ch16
		FVLB1_2s_wd_ch00_ch48

===== History =====
04/08/2008 This feature is supported from R14.5.2.
12/20/2008 PMOS.SJ20081218 FX alpha1 FVBL : x
12/20/2008 - When the pgm is saved, it asks to save the epf even if nothing is changed.
           - When the adapterboard is changed, it never passes.
           - After the pattern source/epf files save and recompiled, then capture tool says
             pattern is not loaded at all.
03/30/2009 - Added additional adapterboard objects for FX2 coverage (> 512)
05/20/2009 - Added 16/32 channel mixed config adapterboard, added svm mux and dvm mux tests
03/21/2011 - Add "connecton to HIGH_SPEED" in program
	   - make FVLB2_ADB_1s_wd_ch00_ch16 as default when loading program



