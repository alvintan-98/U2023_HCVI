HUT's
-----
1. VI16HUT.ut

   Purpose: Test the VI APIs supported by the VI16 and VI16B instruments 
   			with hardware.
   			Note that the test of the defaults, the negative test, and
 			all other applicable APIs not mentioned here is done in the EUT.
            
   Owner:   Todor Petrov
   Created: 12/22/2010

   History:
   Date:    Name     Description of change
   ================================================
   12/22/10 tpetrov  Created
   01/06/11 tpetrov  Removed DMM measurements when VI is disconnected.
   01/11/11 athongkh Fixed SPR132984 to correct the alarm tests, loosen up
                     the limits to avoid some marginal fails, and removed
                     some alarm tests that doesn't work well when voltage
                     near 0V on VI16B.
   06/15/11 tpetrov  Added support for pin type constraints in the driver
   					 and the HUT caught a couple of problems that this version
                     fixes.

   Supported Tester Models: X-series, simulator
   Required Load Board: A universal interconnect checker loadboard (UILB) -
   						956-0294, 974-0296
   Associated Adapter Board(s): using "my_lb"

   Channels, pins, and pin groups:

     Pins        Unison 	  
     			 Channels	  
     -----------------------------
     pin1        VI16_3,  VI16_4		 
     pin2        VI16_5,  VI16_6		 
     pin3        VI16_11, VI16_12		 
     pin4        VI16_13, VI16_14		 
     pin5        VI16B3,  VI16B4		 
     pin6        VI16B5,  VI16B6		 
     pin7        VI16B11, VI16B12		 
     pin8        VI16B13, VI16b14		 
     pin9        VI16_1,  VI16_2		 
     pin10       VI16B1,  VI16B2		 
     trigpin     SYSTRIGOUT1		 
     dvmpin 	 DMM34401A1

     PinGroups     Pins
     -------------------------------
     allvi16pins   pin1+pin2+pin3+pin4
     allvi16bpins  pin5+pin6+pin7+pin8
     lowvi16pins   pin1+pin2
     lowvi16bpins  pin5+pin6
     highvi16pins  pin3+pin4
     highvi16bpins pin7+pin8
     allpins	   allvi16pins+allvi16bpins

	Note that the channels are selected automatically based on the slots in 
    which the boards are installed. The HUT needs one VI16 and one VI16B boards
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
   	 Run VI16HUT.ut on tester or simulator. The EUT's user_config file can 
     be used for the simulator or any simulator or tester configuration with
     one VI16 (e.g. slot 8) and one VI16B (e.g. slot 7) board.
     If the HUT is run on tester from a view, the following shell command
     needs to be executed in the terminal prior to launching the tester software:
     	setenv LTX_GPIB_OPTIONS ignore_build_config
     All tests must pass.


