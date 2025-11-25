Test Case: HFM_2seq_Checkout (moved from Eng_Testcase: 7_VLSI_HFM_FB_2Seq_Checkout)

Valid Releases: => R15.6.0

Hardware needed: 
                - Test Case is abliable on Hardware (validated on s50016 in milpitas)
                - Supported infrastructures: EX, MX, or LX
 		- Per site the program requires: 32 pins of FXHS digital
 		- Adapterboard: FVLB2 only as it uses the FXHS pogo interconnect
 		- FXHS in first cage is a must (as only they can run HFM mode patterns)

Responsible Engineer: Niraj Rangwala

Purpose:
This program is used in part to qualify the HFM modes and Fractioan Bus using the
VLSI programming model. The program only uses FXHS boards. File : TestInformation.xls
contains fractional bus period and pattern ratio information.

Note: Number of VxTrigger tests (VXTrig_right_xxxx, VXTrig_Count_OVI_ser_evXxTevXx, ...)
      should be re-enabled when SPR 127164 is fixed.

Instructions:
This test should be run durring every pass of SQA. 

1) load program HFM_FB_2Seg_Checkout.eva 
	note: resource allocation error will be given if tester dose not have 
	the designed resource mapping and test setup as sesinged for this test case.
2) run program with default adapter board and ensure passing results "Done" in the bin 
   tool after calibration passes ("CalPass").
3) Unload program and reload program, then switch to another adaptor board object 
   to repeat step2.
       note: switch adaptor without unload/reload will get failed result in this test case.

Loadboard                                                       Digital Types  Notes
--------------------------------------------------------------  -------------  ----------------------
MainAdapt_FVLB2_Site1_HS64_Site2_HS96_Site3_HS192_Site4_HS224   FXHS	       Two crate   MX, EX
(default setup for s50016)
MainAdapt_FVLB2_Site1_HS320_Site2_HS352_Site3_HS448_Site4_HS480 FXHS	       Four crate  EX
MainAdapt_SpecialInterconnect_Site1_HS64		        FXHS	       NOT FOR SQA USE, ENGR USE ONLY
MainAdapt_SpecialInterconnect_Site1_HS64_Site2_HS72	        FXHS	       NOT FOR SQA USE, ENGR USE ONLY

***Mod on 12/10/2010***
add the following Adapter board to run on s50016 due to the tester configuraion changes with 4 FXHS boards replaced by 2 HSIO
***********************
MainAdapt_FVLB2_Site1_HS64_Site2_HS96_Site3_HS448_Site4_HS480   FXHS          Two crate   MX, EX
boards.
 * Adapterboard object name format:

      <FVLB2>_Site<n>_<XSeries>_<FirstChan> ...

         Where: FVLB2     =  FVLB2
                Site<n>   =  Site number
                XSeries   =  The XSeries required for the site; choices are
                               FXn  (can either be FX1 or FX2)
                               FX2
                               HS
                FirstChan =  The first channel of the site for corresponding XSeries board

      The "Site<n>_<XSeries>_<FirstChan>" clause is repeated for supported site.
------------------------------------------------------------------------------------------------------

The data viewer should be examined to ensure no driver or error messages where loged
durring the loading or running of the program. There should also be no errors logged
to the error tool.

Upon running the program on a tester,recieving the good Passing bins, and noting that no
error messages where logged to the dataviewer or error tool, this program is considered
to be a Pass and should be logged as such in the SQA spreedsheet for a given release. 
