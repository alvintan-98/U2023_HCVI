HUT's
-----
1. OVIHUT.ut

   Purpose: Test the VI APIs supported by the OVI instruments 
   			with hardware.
   			Note that the test of the defaults, the negative test, and
 			all other applicable APIs not mentioned here is done in the EUT.
            
   Owner:   Katie Levis
   Created: 3/3/2011

   History:
   Date:    Name     Description of change
   ================================================
   08/08/11 tpetrov Corrected pin types in the UNA file.
   03/03/11 klevis  Created
   06/22/11 aday    Modified some timings and limits (SPR135337)
					Trigger tests are failing due to sync line resolution across
					card cages. SPR submitted for Sync Resolution (SPR136009)
   09/17/13 hhovakim SPR145651: Updated due to a change default value of 
                    "Invalid measure value" to UTL_FAIL_VALUE                                
   09/03/14 dlam    Allow DMM34401A or DMM3458A as system DMM Slot208.DMM_1
   03/03/15 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects


   Supported Tester Models: X-series, simulator
   Required Load Board: UILB (974-0296) or UILB2 (974-1164)
   Associated Adapter Board(s): using "my_lb"

   Channels, pins, and pin groups:

     Pins        Unison 	  
     			 Channels	  
     -----------------------------
     pin1        OVI_3,  OVI_4		 
     pin2        OVI_5,  OVI_6		 
     pin3        OVI_7,  OVI_8		 
     pin4        OVI_9,  OVI_10		  
     pin9        OVI_1,  OVI_2		 
	 
     trigpin     SYSTRIGOUT1		 
     dvmpin 	   Slot208.DMM_1

     PinGroups     Pins
     -------------------------------
     allvipins   pin1+pin2+pin3+pin4
     allvibpins  pin5+pin6+pin7+pin8
     lowvipins   pin1+pin2
     lowvibpins  pin5+pin6
     highvipins  pin3+pin4
     highvibpins pin7+pin8
     allpins	     allovipins

	Note that the channels are selected automatically based on the slots in 
    which the boards are installed. The HUT needs one OVI 
    in any of the slots supported by these instruments. The UILB needs to have 
    the corresponding chicklets for those slots. 
    
   APIs tested:
   VI.SetRailsV
	 VI.Connect
	 VI.Disconnect
	 VI.ConnectDZ
	 VI.Gate
	 VI.ForceV
	 VI.Force
	 VI.SetClampsI
	 VI.SetClampsV
	 VI.SetBandwidthV
	 VI.SetMeasureMethod
	 VI.SetMeasureDelay
	 VI.SetMeasureSamples
	 VI.SetMeasureIRange
	 VI.SetMeasureVRange
	 VI.ClearMeasurements
	 VI.StartMeasure
	 VI.StartMeasureDiff
	 VI.ReadMeasureAverage
	 VI.ReadMeasureSamples
	 VI.ReadMeasureCount
	 VI.MeasureVAverage
	 VI.MeasureVSamples
	 VI.MeasureVdiffAverage
	 VI.MeasureVdiffSamples
	 VI.MeasureIAverage
	 VI.MeasureISamples
	 VI.ReadAlarms
	 VI.ConnectMeasureTrigger
	 VI.DisconnectMeasureTrigger
	 VI.SetTimeout
   VI.GetConnectMode
   VI.GetConnectPath
     
   Other APIs used and somewhat tested:  
	 RunTime.SetActiveSites
	 IO.Print
	 TIME.Wait
	 TIME.StartTimer
	 TIME.StopTimer
	 DMM.SetMeasureMode
   DMM.Initialize
   DMM.SetMeasureSamples
   DMM.Measure
	 SYS.GenerateTrigger
   SYS.ConnectSyncRef
   SYS.Connect
   SYS.Disconnect
   SEQ.BeginRecording
   SEQ.EndRecording
   SEQ.Start
   SEQ.Wait
   DCTEST.Setup
   DCTEST.Measure
   DCTEST.GetInfo
   DCTEST.GetHighLimits
   DCTEST.GetLowLimits
     
   Limitations:
     None.

   Instructions:
   	 Run OviHUT.ut on tester or simulator. The EUT's user_config file can 
     be used for the simulator or any simulator or tester configuration with
     two OVI (e.g. slot 2 and 34) boards.
     If the HUT is run on tester from a view, the following shell command
     needs to be executed in the terminal prior to launching the tester software:
     	setenv LTX_GPIB_OPTIONS ignore_build_config
     All tests must pass.


