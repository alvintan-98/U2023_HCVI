HUT's
-----
1. TestHcoviHut.ut

   Purpose: Test the HCOI APIs supported by the VI16 and VI16B instruments 
   			with hardware.
   			Note that the test of the defaults, the negative test, and
 			all other applicable APIs not mentioned here is done in the EUT.
            
   Owner:   Todor Petrov
   Created: 12/22/2010

   History:
   Date:    	Name	Description of change
   ================================================
   03/04/11 	aday	created
   05/18/11 	aday	Modified - adjusted several limits and delays for some
                                   failing tests. (SPR135308)
   06/14/11 	tpetrov	Added coverage for VI_MODE_REMOTE_HIZ.
   06/20/11     aday    Modified - adjusted limits and delays for failing tests. (SPR135337)
   09/14/11 	tpetrov	Updated settling times because of changes to queued 
   						delays in the driver.
   09/17/13 	hhovakim SPR145651: Updated due to a change default value of 
                         "Invalid measure value" to UTL_FAIL_VALUE                                
   09/03/14   dlam  Allow DMM34401A or DMM3458A as system DMM Slot208.DMM_1
   03/03/15   vkurkchi  Replace SetupEntryObject with UnitTestSetupObjects
   08/17/16   tlamson   Updated .una file to use Standard cal

   Supported Tester Models: X-series, simulator
   Required Load Board: UILB (974-0296) or UILB2 (974-1164)
   Associated Adapter Board(s): using "my_lb"

   Channels, pins, and pin groups:

     Pins        Unison Channels	  
     -----------------------------
     pin1        HCOVI9,  HCOVI10		 
     pin2        HCOVI11, HCOVI12		 
     pin3        HCOVI13, HCOVI14		 
     pin4        HCOVI15, HCOVI16		 
     pin9        HCOVI15, HCOVI16		 
     cbit1       HCOVICBIT9,  HCOVICBIT10		 
     cbit2       HCOVICBIT11, HCOVICBIT12		 
     cbit3       HCOVICBIT13, HCOVICBIT14		 
     cbit4       HCOVICBIT15, HCOVICBIT16		 
     trigpin     SYSTRIGOUT1		 
     dvmpin 	 Slot208.DMM_1

     	PinGroups     		Pins
     -------------------------------
     allhcovipins		pin1+pin2+pin3+pin4
     lowhcovipins		pin1+pin2
     highhcovipins		pin3+pin4
     allhcovicbitpins   cbit1+cbit2+cbit3+cbit4
     lowhcovicbitpins   cbit1+cbit2
     highhcovicbitpins  cbit3+cbit4

	Note that the channels are selected automatically based on the slots in 
    which the boards are installed. The HUT needs one VI16 and one VI16B boards
    in any of the slots supported by these instruments. The UILB needs to have 
    the corresponding chicklets for those slots. 
    
   APIs tested	:

   	 VI.SetRailsV

	 VI.Connect
	 VI.Disconnect
	 VI.ConnectDZ
	 VI.Gate
     VI.GetConnectMode
     VI.GetConnectPath

	 VI.Force
	 VI.ForceV
	 VI.ForceI
	 VI.SetClampsI
	 VI.SetClampsV

	 VI.SetBandwidthV
	 VI.SetMeasureMethod
	 VI.SetMeasureSamples
	 VI.SetMeasureIRange
	 VI.SetMeasureVRange
	 VI.SetMeasureDelay

	 VI.ClearMeasurements
	 VI.StartMeasure
	 VI.StartMeasureDiff
	 VI.Wait

	 VI.ReadMeasureAverage
	 VI.ReadMeasureSamples
	 VI.ReadMeasureCount

	 VI.MeasureVAverage
	 VI.MeasureVSamples
	 VI.MeasureVdiffAverage
	 VI.MeasureVdiffSamples
	 VI.MeasureIAverage
	 VI.MeasureISamples

	 VI.ConnectMeasureTrigger
	 VI.DisconnectMeasureTrigger

	 VI.SetTimeout
	 VI.ReadAlarms

     
   Other APIs used and somewhat tested	:  

   	 CBIT.Close
   	 CBIT.Open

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
     
   Limitations	:
     None.

   Instructions	:

   	 Run TestHcoviHut.ut on tester or simulator. The EUT's user_config file can 
     be used for the simulator or any simulator or tester configuration with one HCOVI (e.g. slot 3)

     If the HUT is run on tester from a view, the following shell command
     needs to be executed in the terminal prior to launching the tester software :

     	setenv LTX_GPIB_OPTIONS ignore_build_config

     All tests must pass.


