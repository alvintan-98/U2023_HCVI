**** This is a modified copy of the original README.TXT file set up for SQA manual test instructions****

* Programs available for use require the WireDiag board.
  - VX250, VX500, VX4, VX5, and FX1 with the EX-to-HF Pogo Adapter use the Fusion-HF style WireDiag.
  - FX1 native EX connector uses the FVLB (Fusion-EX style native connector WireDiag).
  - FX2 native EX connector uses the FVLB2 (Fusion-EX style native connector WireDiag with TCH0-TCH8 connection).

* VX250, VX500, VX4, VX5, and FX1 test program.
        DIG_CCTEST.eva

* To execute this test program, follow these rules.

  - Go to the auto_sqa directory where the program source files, specifically the <name>.eva file.
        Example:
                ldorr@adema.vu> cd /vobs/auto_sqa/LTX/ConcurrentTest/DIG_CCTEST/PROG

  - enVision must be launched in the directory where the program <name>.eva file resides.
           - set_os and launch optool

  - Now, load the test program from OpTool and commence testing.

  - After testing with the default AdapterBoard selected during the program load process, the remaining
        AdapterBoard selections for a given configuration must also be tested.

  - This is accomplished by changing the active AdapterBoard object from the OpTool->Setup->ActiveObject
    pulldown and choosing a different AdapterBoard object and then executing the test program again. This
    should be done while the test program is still loaded, and executed for each of the respective AdapterBoard
    objects. ALL MUST BE CHECKED!!!
        Example:
                For DNT, VX500, VX4, and VX5 use {Single/Dual/Triple_HF_WireDiag:Single/Dual/Triple_HF_WireDiag_MTO_1:Single/Dual/Triple_HF_WireDiag_MTO_2}
                For FX1 with EX-to-HF Pogo Adapter use {Single/Dual/Triple_EX_to_HF_WireDiag:Single/Dual/Triple_EX_to_HF_WireDiag_MTO_1:Single/Dual/Triple_EX_to_HF_WireDiag_MTO_2}
                For FX1 with native EX use {Single/Dual/Triple_EX_WireDiag:Single/Dual/Triple_EX_WireDiag_MTO_1:Single/Dual/Triple_EX_WireDiag_MTO_2}
                For FX2 with native EX use { Single_EX_FX2_FVLB2 : Single_EX_FX2_FVLB2_MTO_1 : Single_EX_FX2_FVLB2_MTO_2 }
                                           { Dual_EX_FX2_FVLB2   : Dual_EX_FX2_FVLB2_MTO_1   : Dual_EX_FX2_FVLB2_MTO_2   }
                                           { Triple_EX_FX2_FVLB2 : Triple_EX_FX2_FVLB2_MTO_1 : Triple_EX_FX2_FVLB2_MTO_2 }
                                           { Hex_EX_FX2_FVLB2    : Hex_EX_FX2_FVLB2_MTO_1    : Hex_EX_FX2_FVLB2_MTO_2    }



	  notes: If your tester doesn't have the resources to test the Triple and Dual site .eva then only run the single.
	         If you are constrained by time only run the Triple site .eva (or Dual if constrained by tester resources)
	   
  -  Criteria for this test to be marked as a pass in the SQA spreadsheet for a given release:
         -- if resources are available in the tester all nine eva files must pass, any failure in any test pass fails the test, if the issue
	    is software an SPR is to be filed
	 -- if resources are available to run only the Single site programs, they must again all pass, and the box in the spreadsheet may be 
	    marked as such however comment in the spreadsheet that only single site was run	     
         -- if resources are available to run only the Single and Dual site programs, they must again all pass, and the box in the spreadsheet may be 
	    marked as such however comment in the spreadsheet that only single and Dual sites were run
	 -- If time constraints keep you from running all individual eva. the suite can be marked as pass as long as none failed, and once again just
	    comment in the spreadsheet what was run   
