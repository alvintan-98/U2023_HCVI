Test Case: HFM_3seq_Checkout (moved from Eng_Testcase: 8_VLSI_HFM_FB_3Seq_Checkout)

Valid Releases: => R15.6.0

Hardware needed: 
                - Test Case is abliable on Hardware (validated on s50016 in milpitas)
                - Supported infrastructures: EX, MX, or LX
 		- Per site the program requires: 32 pins of FX digital(FX1, FX2-16 or FX2-32 and minimum of 32 pins of FXHS)
 		- Adapterboard: FVLB2 only as it uses the FXHS pogo interconnect
 		- FXHS in first cage is a must (as only they can run HFM mode patterns)

Responsible Engineer: Niraj Rangwala

Purpose:
This program is used in part to qualify the HFM modes and Fractioan Bus using the
VLSI programming model. The program needs HS64 to HS127 installed in first cage
along with remaining digital boards installed in first cage and second cage.
This program does not support FXHV.

Instructions:
This test should be run durring every pass of SQA. 

1) load program HFM_FB_3Seg_Checkout.eva 	
2) run program with default adapter board and ensure passing results "Pass" in the bin 
   tool after calibration passes ("CalPass").
3) switch to another adaptor board object to repeat step2 (for the rest of 3 adaptor boards)
       note: switch adaptor without unload/reload will get failed result in this test case.

Loadboard                                                               Digital Types          Notes
----------------------------------------------------------------------  ---------------------  ----------------------
FVLB2_S1_HS64_91_FX1_128_143_S2_HS68_HS95_FX1_144_159_S3_HS96_123_FX1
_160_175_S4_HS100_127_FX1_176_191
                                                                        FXHS, FX1 or FX2-16    One crate   LX, MX, EX
FVLB2_S1_HS64_91_FX2_0_15_S2_HS68_HS95_FX2_16_31_S3_HS96_123_FX1
_160_175_S4_HS100_127_FX1_176_191
                                                                        FXHS, FX1 or FX2-16    Two crate       MX, EX
FVLB2_S1_HS64_91_FX2_0_15_S2_HS68_HS95_FX2_16_31_S3_HS96_123_FX2
_32_47_S4_HS100_127_FX2_48_63
                                                                        FXHS, FX1 or FX2-16    Two crate       MX, EX
FVLB2_S1_HS64_91_FX2_0_11_32_43_S2_HS68_95_FXn_16_31_S3_HS96_123_FX2
_512_523_FXn_36_47_S4_HS100_127_FXn_128_143
(default setup for s50016 mix configuration of FX1, FX2-16 and FX2-32)
                                                                        FXHS, FX1 or FX2-16    Two crate       MX, EX


* Adapterboard object name format:

      <FVLB2>_Site<n>_<XSeries>_<FirstChan>_<LastChan>[_<FirstChan>_<LastChan>]* ...

         Where: FVLB2     =  FVLB2
                Site<n>   =  Site number
                XSeries   =  The XSeries required for the site; choices are
                               FXn  (can either be FX1 or FX2)
                               FX2
                               HS
                FirstChan =  The first channel of the site for corresponding XSeries board
                LastChan  =  The last  channel of the site for corresponding XSeries board

      The "Site<n>_<XSeries>_<FirstChan>_<LastChan>[_<FirstChan>_<LastChan>]*" clause is repeated for supported site.
---------------------------------------------------------------------------------------------------------------------

The data viewer should be examined to ensure no driver or error messages where loged
durring the loading or running of the program. There should also be no errors logged
to the error tool.

Upon running the program on a tester,recieving the good Passing bins, and noting that no
error messages where logged to the dataviewer or error tool, this program is considered
to be a Pass and should be logged as such in the SQA spreedsheet for a given release. 
