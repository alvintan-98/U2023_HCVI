HUT's
-----
viPD3xHUT.ut

    Purpose: Test all VI APIs on Diamondx PD3x, including defaults
    Owner:   Anthony T
    Created: 03/23/2020

    History:
    Date:    Name     Description of change
    ================================================
    03/23/20 athongkh Created
    01/17/22 athongkh Updated on the board configuration and loadboard.
    06/01/22 athongkh Updated the list APIs used in HUT or EUT.

    Supported Tester Model: DiamondX

    Required HW: PD3x on slot 5 and GX1 (or DPIN96) on slot 14.

    Required Load Board:
        The DMDx 50 OHM Fixture Load Board (part # 650-6436) has the PD3x SQA Finger Board (part # 974-1841).
        This finger board has resistors connected to some channels and cable connections from
        the GX1 or DPIN96 channels to PD3x channels.

    Associated Adapter Boards:
        GX1_PD3x_4Sites_12p5V or DPIN96_PD3x_4Sites_12p5V for the 12.5V compliance mode (mode 1) and
        GX1_PD3x_4Sites_25V or DPIN96_PD3x_4Sites_25V for the 25V compliance mode (mode 2).

    Simulation Supported: Yes

    Notes: To optimize the SQA HUT testing time, some API's that are not
        required to test on hardware are tested in EUT (../pd3xViEUT/viPD3xLIB.cpp)
        in the following tests:
        - Defaults
        - NoOp
        - Constraints
        - NegativeTests

    API's Tested:

        Include File for API's listed below:
            /vobs/idrivers/vi/apps/VI.h

        Initialization
            VI.Initialize
        Config
            VI.SetConfig                     (EUT only)
            VI.SetConfigIndependent          (EUT only)
            VI.GetConfigV                    (EUT only)
            VI.GetConfigI                    (EUT only)
            VI.GetConfigMode                 (EUT only)
            VI.EnableDynamicGanging          (EUT only)
            VI.DisableDynamicGanging         (EUT only)
        Connect
            VI.Connect
            VI.Disconnect
            VI.GetConnectPath                (EUT only)
            VI.GetConnectMode                (EUT only)
            VI.GetGateState                  (EUT only)
            VI.ConnectDZ                     (EUT only)
            VI.ConnectMS                     (EUT only)
            VI.DisconnectMS                  (EUT only)
            VI.SetGuardDisconnectMode        (EUT only)
            VI.SetSwitchMode                 (EUT only)
            VI.Gate                          (EUT only)
            VI.SetGateMode                   (EUT only)
            VI.SetGateTime                   (EUT only)
            VI.GetConnectDZMode              (EUT only)
            VI.GetMSState                    (EUT only)
            VI.GetConnectMSMode              (EUT only)
            VI.GetGuardDisconnectMode        (EUT only)
            VI.GetSwitchMode                 (EUT only)
            VI.GetGateMode                   (EUT only)
            VI.GetGateTime                   (EUT only)
        Trigger
            VI.ConnectMeasureTrigger
            VI.DisconnectMeasureTrigger
            VI.GetMeasureTriggerConnectState (EUT only)
            VI.GetMeasureTriggerSyncRef      (EUT only)
            VI.SetMeasureTriggerDelay
            VI.GetMeasureTriggerDelay        (EUT only)
            VI.ConnectSourceTrigger          (EUT only)
            VI.DisconnectSourceTrigger       (EUT only)
            VI.GetSourceTriggerConnectState  (EUT only)
            VI.GetSourceTriggerSyncRef       (EUT only)
        Clamps
            VI.SetClampsI
            VI.SetClampsV
            VI.GetClampImax                  (EUT only)
            VI.GetClampImin                  (EUT only)
            VI.GetClampVmax                  (EUT only)
            VI.GetClampVmin                  (EUT only)
        Force
            VI.ForceI
            VI.ForceV
            VI.Force
            VI.GetForceI                     (EUT only)
            VI.GetForceV                     (EUT only)
            VI.GetForceIRange                (EUT only)
            VI.GetForceVRange                (EUT only)
            VI.GetForceType
        Measure
            VI.SetInvalidMeasureValue
            VI.GetInvalidMeasureValue        (EUT only)
            VI.SetMeasureIRange
            VI.GetMeasureIRange
            VI.SetMeasureVRange
            VI.GetMeasureVRange
            VI.SetMeasureSamples
            VI.GetMeasureSamples
            VI.SetSamplesAverageCount
            VI.GetSamplesAverageCount        (EUT only)
            VI.SetMeasureDelay
            VI.GetMeasureDelay
            VI.SetMeasureFilter              (EUT only)
            VI.GetMeasureFilterType          (EUT only)
            VI.SetMeasureMethod
            VI.GetMeasureMethod              (EUT only)
            VI.InitializeMeasure
            VI.MeasureVAverage
            VI.MeasureVSamples
            VI.MeasureIAverage
            VI.MeasureISamples
            VI.ClearMeasurements
            VI.StartMeasure
            VI.StartMeasureDiff              (EUT only)
            VI.GetMeasureType
            VI.GetMeasureMode
            VI.ReadMeasureAverage
            VI.ReadMeasureSamples
            VI.ReadMeasureCount
            VI.GetMeasureFilterFrequency     (EUT only)
            VI.GetMeasureRefPins             (EUT only)
            VI.MeasureVdiffAverage           (EUT only)
            VI.MeasureVdiffSamples           (EUT only)
            VI.ReadMeasureGanged             (EUT only)
        Waveform:
            VI.DefineWaveform                (EUT only) 
            VI.DefineSineWaveform            (EUT only)
            VI.DefineRampWaveform            (EUT only)
            VI.DefineTriangleWaveform        (EUT only)
            VI.GetWaveformType               (EUT only)
            VI.GetWaveformForceType          (EUT only)
            VI.GetWaveformSamples            (EUT only)
            VI.SetWaveformSampleRate         (EUT only)
            VI.GetWaveformSampleRate         (EUT only)
            VI.SetWaveformRange              (EUT only)
            VI.GetWaveformRange              (EUT only)
            VI.SetWaveformLoopCount          (EUT only)
            VI.GetWaveformLoopCount          (EUT only)
            VI.GetSineWaveformAmplitude      (EUT only)
            VI.GetSineWaveformOffset         (EUT only)
            VI.GetSineWaveformPhase          (EUT only)
            VI.GetSineWaveformFrequency      (EUT only)
            VI.GetRampWaveformStartLevel     (EUT only)
            VI.GetRampWaveformStopLevel      (EUT only)
            VI.GetTriangleWaveformStartLevel (EUT only)
            VI.GetTriangleWaveformPeakLevel  (EUT only)
            VI.LoadWaveform                  (EUT only)
            VI.SelectWaveform                (EUT only)
            VI.PrepareWaveform               (EUT only)
            VI.StartWaveform                 (EUT only)
            VI.StopWaveform                  (EUT only)
            VI.DeleteWaveform                (EUT only)
            VI.DeleteAllWaveforms            (EUT only)
            VI.GetWaveformNames              (EUT only)
        Miscellaneous
            VI.SetTimeout
            VI.GetTimeout                    (EUT only)
            VI.Wait
            VI.SetRailsV
            VI.WaitForCharge                 (EUT only)
            VI.ReadAlarms                    (EUT only)
            VI.ReadDutyCycleCredit           (EUT only)
            VI.GetRailVmax                   (EUT only)
            VI.GetRailVmin                   (EUT only)
            VI.GetRailsMode                  (EUT only)
            VI.GetAutoRailsState             (EUT only)
            VI.SetSource                     (EUT only)
            VI.GetSource                     (EUT only) 
            VI.SetAccuracy
            VI.GetAccuracy                   (EUT only)
            VI.GetConstraints                (EUT only)
            VI.ConnectRipple                 (EUT only)
            VI.DisconnectRipple              (EUT only)
            VI.SetRippleGain                 (EUT only)
            VI.GetRippleConnectPath          (EUT only)
            VI.GetRippleMode                 (EUT only)
            VI.GetRippleGain                 (EUT only)
            VI.SetDefaultBandwidth           (EUT only)
            VI.SetBandwidthV                 (EUT only)
            VI.GetAmmeterCompensationState   (EUT only)
            VI.SetAmmeterCompensation        (EUT only)
            VI.SetBandwidth                  (EUT only)
            VI.SetBandwidthFactors           (EUT only)
            VI.GetBandwidthFactors           (EUT only)
            VI.GetBandwidth                  (EUT only)
            VI.EnableAutomaticRails          (EUT only)
            VI.SetChargeWaitThreshold        (EUT only)
            VI.GetChargeWaitThreshold        (EUT only)
            VI.ReadOutputResistance          (EUT only)
     
    Instructions: Execute viPD3xHUT.ut from command line.
        There should be no error message. All tests must pass.

    Connectivity Issue Check:
        As this HUT is relying on PD3x finger board installed on the PD3x and GX1 (or DPIN96) instruments,
        it is exposed to random connectivity issue. In order to make it easy to detect the connectivity issue when
        new load board is installed, this HUT has been updated with connection resistance test as first system level test.
        If the connection test passes, it will continue to run rest of the HUT tests as normal.
        If the connection test fails, it will report the failing pins and skip rest of the HUT
        tests (as they more than likely will fail).
        The user running this HUT should reseat the load board, clean the load board connection (if required) and
        if connectivity problem persist, ask for hardware engineering support to resolve it.
        Always report connection issue to hardware engineering and steps taken to resolve them.
