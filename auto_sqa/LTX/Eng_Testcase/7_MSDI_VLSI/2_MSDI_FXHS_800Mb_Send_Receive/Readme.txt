1) Test outline

This program checks the 800Mbps functionality for FXHS. It verifies:

 * 100Mbps Non mux, SVM
 * 200Mbps Non mux, evX2
 * 200Mbps Two channel mux, SVM
 * 400Mbps Two channel mux, evX2
 * 400Mbps Quad channel mux, SVM
 * 800Mbps Quad channel mux, evX2

Each of the aforementioned speeds are run with: 

 * functional test patterns
 * dsp_send drive against dsp_send expect (compare)
 * dsp_send drive against capture

The DVM test case is repeated for both single and differential setups (both drive and compare)

Each of the tests use the MSDI usage model

2) Hardware Requirement

 * Supported infrastructures: EX, MX, or LX
 * Per site the program requires: 64 pins of FXHS and 7 channels of FX1 (or FX2)
 * Adapterboard: FVLB2
 * Adapterboard Name: FVLB2_Site1_HS0064_Site2_HS0192_Site3_HS0320_Site4_HS0448

Different adapterboards are available in the application. Addition adapterboards can be added to match certain hardware configs.

3) How to run

 * load the program
 * depress start
 * program should yield a "Pass" bin, any other result is considered a regression
 * selecting any individual site, or any combintation of multiple sites, should all yield a "Pass" bin

4) Program history

07/01/2008  HZ     Original
11/03/2008  HZ     Cleaned up redundent Cadence code
01/24/2009  HZ     Created a 4 site adapterboard (previously only 2 sites were available)
03/17/2009  HZ/AK  Updated test case with enhanced coverage for ERT 124823, by using unique
                   DSP data per site for the register send tests.
09/21/2009  GT     Removed test for MFunc4xMuxDVM pattern which is an evX2 DPM pattern with QUAD mux pins.
                   Because of the PatGen bug evX2 DPM patterns can not use strobes for quad mux pins,
                   therefore we are removing this test (tc_rev2).
11/16/2009  Niraj  Added coverage for the SPR 127128 to use multiple waveform reference (tc_rev3).
                   Verified the changes fails in R15.4.X.SJ20091113D and passes in R15.4.X.SJ20091116.
