List each HUT in this directory separately in this file:

HUT's
-----
1. awgksTest.ut

   Purpose: The test checks functionality of PXI Keysight AWG in the RF environment.
   
   Owner:   Anatoly Yurtsev 
   Created: 12/02/2019

   History:

   Date:                  Name      Description of change
   ==========   ===============     =====================
   12/02/2019   Anatoly Yurtsev     Created
   07/25/2022   Anthond Zunino      Updated Supported Tester Models to include DMDx

   Supported Tester Models: PAX, DMDx
   Required HW:             Red Dragon Brick (LTXC_RED_DRAGON, 979-1748), Trigger Board (PAX: LTXC_MMW_SLOT, 974-1844; DMDx: LTXC_PHX_MMW_SLOT, 982-1844),
                            Keysight PXI box with Keysight AWG (KS_PXI_M9336A, 118-8431) and Pickering Multiplexer (PI_PXI_X40872, 118-8427)
   Required Load Board: N/A


   API's Used in testing:

	RF API's:       
	    RF.DefineSetup
	    RF.ResolveSetup
	    RF.SelectSetup
	    RF.DefineWaveform
	    RF.LoadWaveform
	    RF.LoadMarkers
	    RF.EnableAWGMarker
	    RF.DisableAWGMarker
	    RF.SetWaveformSampleRate
	    RF.SelectWaveform
	    RF.EnableModulation
	    RF.SetSource
	    RF.SetDigitizer
	    RF.SetMeasureUser
	    RF.ConnectAWG
	    RF.ConnectTrigger
	    RF.Prepare
	    RF.StartAWG
	    RF.SetAWGGain
	    RF.StartMeasure
	    RF.ReadTimeDomain
	    RF.ReadFrequencyDomain
	    RF.DisconnectTrigger
	    RF.DeleteWaveform
	    RF.StopAWG
	    RF.DeleteSetup
	    SYS.ConnectSyncRef
	    SYS.DisconnectSyncRef
	    SYS.GenerateTrigger
   


   Instructions: run awgksTest.ut on tester
     There should be no error messages. All tests must pass.

   Debug support:
   		Using Operator variables allows to change some parameters of the test.
   		
   		Operator Variable            Recommended Range
   		=====================        ===================     	
   		RadioFrequency 			     600MHz - 4GHz
		IntermediateFreqency 	     100MHz - 288Mhz
		IchannelFrequency		     50KHz  - 1MHz
		QchannelFrequency		     50KHz  - 1MHz
		IchannelGain			     0.22   - 0.66
		QchannelGain			     0.22   - 0.66
		GeneratorLevel			     -10dBM - -40dBM
		Verbose					     1      - 5   		-	
		
		Operator variable "Verbose" and/or environment variable 'setenv VERBOSE level' enables output of basic debug messages
			 
		The expected values, against which the checks in the test done, would be automatically adjusted for matching changed parameters, 
		however it is not necessary that test will pass with all combinations of OpVar parameters.
		
		The plots in the test tool are shown for I waveform, Q waveform, samples (IF) captured by digitizer and IF spectrum.   
		
		  
   		  
   
			

			
	    
