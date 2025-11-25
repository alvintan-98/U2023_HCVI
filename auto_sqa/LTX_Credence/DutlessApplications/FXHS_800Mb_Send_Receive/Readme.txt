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
 * LoadBoard: FVLB2
 * Adapterboard Name: FVLB2_Site1_HS0064_Site2_HS0192_Site3_HS0320_Site4_HS0448

Different adapterboards are available in the application. Addition adapterboards can be added to match certain hardware configs.
If you feel a tester has the correct pin combination to run this testsuite and a suitable adapter board configuration is not avaiable
please contact Jason Pridham or Henk Zantman, and File an SPR to have an adaptor board object added to accomadate.

3) How to run

 * load the program
 * depress start
 * program should yield a "Pass" bin, any other result is considered a regression
 * selecting any individual site, or any combintation of multiple sites, should all yield a "Pass" bin

4) SQA Passing criteria For this test:
      1) Program loads with out errors
      2) Program runs with out errors
      3) You are able to select multiple combinations of site variations with all selected sites binning pass
      
4) Program history

07/01/2008  HZ  Original
11/03/2008  HZ  Cleaned up redundent Cadence code
01/24/2009  HZ  Created a 4 site adapterboard (previously only 2 sites were available)
04/09/2009  JEP upodated readme for SQA installation
04/08/2011  ST  Add a 3 sites adapter board due to FXHS replaced by HSIO in cage 2. 
		Adapterboard Name: FVLB2_Site1_HS0064_Site2_HS0192_Site3_HS0448



