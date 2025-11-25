List each HUT in this directory separately in this file:

HUT's
-----
1. rfTriggerTest.ut

   Purpose: The checks triggering of WDSP by K/S AWG and SWG while selecting RF setups that alternate usage of K/S AWG and SWG.
   
   Owner:   Anatoly Yurtsev 
   Created: 02/25/2022

   History:

   Date:                  Name      Description of change
   ==========   ===============     =====================
   12/02/2019   Anatoly Yurtsev                   Created

   Supported Tester Models: PAX
   Required HW:             Red Dragon Brick (LTXC_RED_DRAGON, 979-1748), Trigger Board (LTX_MMW_SLOT , 974-1844) ,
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
	    RF.DisconnectTrigger
	    RF.DeleteWaveform
	    RF.StopAWG
	    RF.DeleteSetup
	    RF.Wait();
	    SYS.ConnectSyncRef
	    SYS.DisconnectSyncRef
	    SYS.GenerateTrigger
   


   Instructions: run awgksTest.ut on tester
     There should be no error messages. All tests must pass.

