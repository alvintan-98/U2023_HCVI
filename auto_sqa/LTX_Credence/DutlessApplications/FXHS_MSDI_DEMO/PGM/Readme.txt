FXHS_MSDI_DEMO

Introduction: This is a Demo test recieved from applications which tests the FXHS hardware using the MSDI
model in Mux mode. 

Developer: Chris Hughes

Hardware Requirements:
            -- MX or EX Tester with Creates 0 and 1 fully populated with FXHS and Pins 0-64 of FX1 of FX2
	       Digital
	    -- FVLB2 Loadboard

Procedure:
            1) with the FXHS Pogo blocks in the Up position Mount the FVLB2 LB
	    2) set_os to the targeted releases
	    3) launch optool
	    4) load the FXHS_MSDI_DEMO.eva program, and ensure a successful load
	    5) press start and ensure a successful focus calibration
	    6) select datalog on
	    7) press start and ensure a success bin 1 Pass
	    8) save results
	    
Criteria for successful Pass:
            -- The program should load, and pass successfully
	    -- there should be no errors from the error tool
	    -- there should be no misc. errors witnessed in the dataviewer
	    -- if any of these criteria are not meet or if any other unusual event is witnessed
	       an spr should be filed.	    	    
	       
