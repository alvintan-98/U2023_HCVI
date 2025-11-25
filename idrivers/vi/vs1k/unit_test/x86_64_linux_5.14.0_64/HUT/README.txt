
HUT's
-----
1. VS1KHUT.ut

   Purpose: Test the VI APIs supported by the VS1K instruments 
   			with hardware.
   			Note that the test of the defaults, the negative test, and
 			all other applicable APIs not mentioned here is done in the EUT.
            
   Owner:   Henry Benson
   Created: 10/22/2012

   History:
   Date:    Name     Description of change
   ================================================
   10/22/12 hbenson  Created
   02/22/13 kjin     Added vs1k_vs1k, vs1k_ovi, oviV_vs1k and oviI_vs1k
   03/15/13 kjin     Added bandwidth and measure diff
                     Also added test for interconnect check; this test is ifdef'ed out for now
   09/03/14 dlam     Allow DMM34401A or DMM3458A as system DMM Slot208.DMM_1

   Supported Tester Models: X-series

   Required Load Board: VS1K AUT Loadboard (Part# TBD)

   Associated Adapter Board(s): using "my_lb"

   Channels, pins, and pin groups:

     Pins        Unison 	  
     			 Channels	  
     -----------------------------
     pin1        VS1K1,   VS1K5
     pin2        VS1K2,   VS1K6
     pin3        VS1K3,   VS1K7
     pin4        VS1K4,   VS1K8
     oviPin      OVI1,    OVI2
     dvmpin 	 Slot208.DMM_1

     PinGroups     Pins
     -------------------------------
     twopins     pin1+pin2
     allpins     pin1+pin2+pin3+pin4
     

	Note that the channels are selected automatically based on the slots in 
    which the boards are installed. The HUT needs one VS1K board in any
    supported slot. 
    
   APIs tested:
	 VI.Initialize
	 VI.Gate
	 VI.SetBandwidth
	 VI.ForceV
	 VI.Force
	 VI.SetMeasureSamples
	 VI.SetMeasureIRange
	 VI.SetMeasureVRange
	 VI.ClearMeasurements
	 VI.StartMeasure
	 VI.ReadMeasureAverage
	 VI.ReadMeasureSamples
	 VI.ReadMeasureCount
	 VI.MeasureVAverage
	 VI.MeasureVSamples
	 VI.MeasureIAverage
	 VI.MeasureISamples

	 VI.ReadAlarms

	 VI.SetChargeWaitThreshold
	 VI.WaitForCharge
	 VI.ReadDutyCycleCredit

	 VI.SetMeasureMethod 

	 VI.StartMeasureDiff       
	 VI.MeasureVdiffAverage    
	 VI.MeasureVdiffSamples    

	 VI.Connect                
	 VI.Disconnect             

	 VI.ConnectMS
	 VI.DisconnectMS           
  
	 VI.SetGuardDisconnectMode 

   Other APIs used and somewhat tested:  
	 RunTime.SetActiveSites
         SYS.Connect
	 SYS.Disconnect
     
   Limitations:
     None. 

   Instructions:
     All tests must pass.


