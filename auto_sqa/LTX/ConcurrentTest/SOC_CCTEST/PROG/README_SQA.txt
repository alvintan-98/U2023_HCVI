**** This is a modified copy of the original README.TXT file set up for SQA manual test instructions****

* Programs available for use require the WireDiag board.
  - VX250, VX500, VX4, VX5, and FX1 with the EX-to-HF Pogo Adapter use the Fusion-HF style WireDiag.
  - FX1 native EX connector uses the FVLB (Fusion-EX style native connector WireDiag).
  - FX2 native EX connector uses the FVLB2 (Fusion-EX style native connector WireDiag with TCH0-TCH8 connection).

* VX250, VX500, VX4, VX5, and FX1 test program.
        SOC_CCTEST.eva
	   
* To execute this test program, follow these rules.

  - Go to the auto_sqa directory where the program source files, specifically the <name>.eva file.
        Example:
                ldorr@adema.vu> cd /vobs/auto_sqa/LTX/ConcurrentTest/SOC_CCTEST/PROG

  - enVision must be launched in the directory where the program <name>.eva file resides.
         -set_os and launch optool

  - Now, load the test program from OpTool and commence testing.

  - After testing with the default AdapterBoard selected during the program load process, the remaining
        AdapterBoard selections for a given configuration must also be tested.

  - This is accomplished by changing the active AdapterBoard object from the OpTool->Setup->ActiveObject
    pulldown and choosing a different AdapterBoard object and then executing the test program again. This
    should be done while the test program is still loaded, and executed for each of the respective AdapterBoard
    objects. ALL MUST BE CHECKED!!!
        Example:
                For DNT, VX500, VX4, and VX5 use {Single_HF_WireDiag:Dual_HF_WireDiag:Single_HF_WireDiag_MTO_1:Dual_HF_WireDiag_MTO_1
		                                 :Single_HF_WireDiag_MTO_2:Dual_HF_WireDiag_MTO_2}
                For FX1 with EX-to-HF Pogo Adapter use{Singel_EX_to_HF_WireDiag:Dual_EX_to_HF_Wirediag:Single_EX_to_HF_WireDiag_MTO_1
		                                      :Dual_EX_to_HF_WireDiag_MTO_1:Single_EX_to_HF_WireDiag_MTO_2:Dual_EX_to_HF_WireDiag_MTO_2}
                For FX1 with native EX use {Singel_EX_WireDiag:Dual_EX_Wirediag:Single_EX_WireDiag_MTO_1:Dual_EX_WireDiag_MTO_1:
		                            Single_EX_WireDiag_MTO_2:Dual_EX_WireDiag_MTO_2}
                For FX2 with native EX use { Single_EX_FX2_FVLB2 , Single_EX_FX2_FVLB2_MTO_1 , Single_EX_FX2_FVLB2_MTO_2, 
                                             Dual_EX_FX2_FVLB2 , Dual_EX_FX2_FVLB2_MTO_1 , Dual_EX_FX2_FVLB2_MTO_2   }

          
	  note: If your tester doesn't have the resource to test the dual site .eva then only run the singles 
	   
  -  Criteria for this test to be marked as a pass in the SQA spreadsheet for a given release:
         -- if resources are available in the tester all six eva files must pass, any failure in any test pass fails the tests, if the issue
	    is software an SPR is to be filed
	 -- if resources are available to run only the Single site programs, they must again all pass, and the box in the spreadsheet may be 
	    marked as such however comment in the spreadsheet that only single site was run	     
