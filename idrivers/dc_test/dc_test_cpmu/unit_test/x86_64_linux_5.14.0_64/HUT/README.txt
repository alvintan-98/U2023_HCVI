HUT's
-----
1. DCTestCPMUHUT.ut

   Purpose: Test the DCTEST APIs for the dc_test_cpmu driver on tester.
   			Note that the test of the defaults, the negative test, and
            the support for all underlying VI drivers are performed in the EUT.
            An application program runnable in simulator mode exists for
            testing of the pin type and levels object support as well as all
            permutations of compulsory and mandatory arguments.
            
   Owner:   Todor Petrov
   Created: 04/13/2011

   History:
   Date:    Name     Description of change
   ================================================
   04/13/11 tpetrov  Created
   06/07/11 stang    DSP.SetStaticDCOutput API is tested not DSP.SetCommonModeOffset API
   06/05/13 dgoddard Modified the adapter board to support the new SQA_UT_LOADBOARD, opened limits to +/-2%.
   10/29/14 aday	 Opened limits to +/-30%. Previously +/-20%.

   
   Supported Tester Models: X series
   Required Load Board: X-Series_SQA_xUT_LB
   Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups:

     Pins        Unison 	  
     			 Channels	  
     ------------------------
     pinDIG1A    DIGHSB25AP, DIGHSB25AN		 
     pinDIG2A    DIGHSB26AP, DIGHSB26AN		 
     pinDIG1B    DIGHSB25BP, DIGHSB25BN		 
     pinDIG2B    DIGHSB26BP, DIGHSB26BN		 
     pinAWG3A    AWGHSB27AP, AWGHSB27AN		 
     pinAWG4A    AWGHSB28AP, AWGHSB28AN		 
     pinAWG3B    AWGHSB27BP, AWGHSB27BN		 
     pinAWG4B    AWGHSB28BP, AWGHSB28BN		 

     PinGroups   Pins
     -------------------------------
     srca_pins 	 pinAWG3A+pinAWG4A
     srcb_pins 	 pinAWG3B+pinAWG4B
     msra_pins 	 pinDIG1A+pinDIG2A
     msrb_pins 	 pinDIG1B+pinDIG2B

   APIs tested:
     DCTEST.Setup
     DCTEST.Measure
     DCTEST.GetInfo
     DCTEST.GetLowLimits
     DCTEST.GetHighLimits
     
   Other APIs used and somewhat tested:  
     DSP.Connect
     DSP.Disconnect
     DSP.SetOffsetMode
     DSP.SetCommonModeOffset (not tested)
     DSP.SetStaticDCOutput (tested)
     
   Limitations:
     None.

   Instructions:
   	 This HUT requires a DIGHSB board in slot 76 and an AWGHSB or SWGHSB board
     in slot 74.
   	 Run DCTestCPMUHUT.ut on tester or simulator. All tests must pass.


