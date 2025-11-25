HUT's
-----
1. ViHvviHUT.ut

   Purpose: Test the HVVI APIs supported by the HVVI instrument with hardware.
            Note that the test of the defaults, the negative test, and
            all other applicable APIs not mentioned here is done in the EUT.
            
   Owner:   Anthony Thongkham
   Created: 02/01/2012

   History:
   Date:      Name      Description of change
   ================================================
   02/01/12   athongkh  created
   07/10/12   aday      modified
   09/17/13   hhovakim  SPR145651: Updated due to a change default value of 
                        "Invalid measure value" to UTL_FAIL_VALUE                                
   10/03/13   athongkh  SPR149629: added a manual test on VI.WaitForCharge
                        using scope on the first or third channel of the first 
                        HVVI slot. Select the ViHvviWaitForCharge.una from
                        OpTool and execute the Start button.
   09/03/14   dlam      Allow DMM34401A or DMM3458A as system DMM Slot208.DMM_1
   11/13/14   hhovakim  SPR155208: The Test is reworked for the HVVIx instrument (DMDx Tester).
   01/19/15   hhovakim  SPR156339: The Ripple Test is reworked, added a ripple test via DUT.
   03/03/15   vkurkchi  Replace SetupEntryObject with UnitTestSetupObjects
   03/23/15   hhovakim  SPR157101: The WaitForCharge test added in the HUT and 
                        the DMDxViHvviWaitForCharge separate test removed.
   05/14/15   hhovakim  SPR157069: Made changes and additions in the HUT and EUT.
   10/05/15   lbabayan  SPR159325: The "TransientDetect" HUT test was modified to check changes
                        made in the HVVI driver related to Transient detect limits settings
                        in accordance with Current range.
   10/25/15   hhovakim  SPR158973: Added the test SwitchMode.

   Supported Tester Models: DMDx, X-series, simulator
   
   For DMDx testers:
      Required Load Board: OSPREY SA_SQA Loadboard - 979-1574-00
      Associated Adapter Board(s): using "my_lb_phx"
      
   For X-series testers:
      Required Load Board: UILB (974-0296) or UILB2 (974-1164)
      Associated Adapter Board(s): using "my_lb_xs"

   Channels, pins, and pin groups:

     Pins        Unison Channels
     -----------------------------
     pin1        HVVI1, HVVI3
     pin2        HVVI2, HVVI4
     pin3        HVVI5, HVVI6
     pin4        HVVI7, HVVI8
     trigpin     SYSTRIGOUT1
     dvmpin      Slot208.DMM_1

     PinGroups                  Pins
     -------------------------------
     allhvvipins                pin1+pin2+pin3+pin4
     lowhvvipins                pin1+pin2
     highhvvipins               pin3+pin4

    Note that the channels are selected automatically based on the slots in 
    which the boards are installed.
    
    For DMDx testers:
        The HUT (SA_SQA Loadboard) needs one HVVI 
        board in the slot 6 and one AWGHSB board in the slot 2.
    
    For X-series testers:
        The HUT needs one HVVI board
        in any of the slots supported by these instruments. The UILB needs to have 
        the corresponding chicklets for that slot. 
    
    
   APIs tested:

    VI.Initialize
    VI.GetConstraints
    
    VI.Connect
    VI.Disconnect
    VI.ConnectDZ

    VI.GetConnectPath
    VI.GetConnectMode
    VI.GetConnectDZMode

    VI.Gate
    VI.GetGateState
    VI.GetGateMode

    VI.Force
    VI.ForceV
    VI.ForceI
    VI.GetForceType
    VI.GetForceV
    VI.GetForceI
    VI.GetForceVRange
    VI.GetForceIRange

    VI.SetClampsV
    VI.GetClampVmax
    VI.GetClampVmin
    VI.SetClampsI
    VI.GetClampImax
    VI.GetClampImin
    VI.ReadAlarms

    VI.SetRailsV

    VI.SetMeasureMethod
    VI.SetMeasureSamples
    VI.SetMeasureVRange
    VI.SetMeasureIRange
    VI.SetMeasureDelay
    VI.SetBandwidth
    VI.SetAmmeterCompensation
    VI.GetMeasureMethod
    VI.GetMeasureType
    VI.GetMeasureMode
    VI.GetMeasureSamples
    VI.GetMeasureDelay
    VI.GetBandwidth
    VI.GetAmmeterCompensation
    VI.ClearMeasurements
    VI.StartMeasure
    VI.StartMeasureDiff

    VI.SetTimeout
    VI.Wait
    VI.WaitForCharge (manual test using scope on ViHvviWaitForCharge.una)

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

    VI.ConnectRipple
    VI.DisconnectRipple
    VI.SetRippleGain
    VI.GetRippleConnectPath
    VI.GetRippleGain
    VI.GetRippleMode
    
    VI.SetTransientLimits
    VI.DisableTransientDetect

   Other APIs used and somewhat tested:

    ev_RunTime.RegisterFlowNode 
    ev_RunTime.RegisterPSeq 
    ev_RunTime.RegisterPatSetup 
    ev_RunTime.SetLastPatSetup 
    ev_RunTime.GetLastSpecCxt 
    ev_RunTime.SetActiveSites 

    SYS.Connect
    SYS.Disconnect
    SYS.ConnectSyncRef
    SYS.DisconnectSyncRef
    SYS.GenerateTrigger

    TIME.Wait

   Limitations:
     None.

   Instructions:

     Run ViHvviHUT.ut on tester or simulator. The EUT's user_config file can 
     be used for the simulator or any simulator or tester configuration with one HVVI (e.g. slot 3)

     If the HUT is run on tester from a view, the following shell command
     MIGHT need to be executed in the terminal prior to launching the tester software :

      setenv LTX_GPIB_OPTIONS ignore_build_config

     All tests must pass.


EUT's
-----
  In general EUT's automatically run during cgmake process.
  
