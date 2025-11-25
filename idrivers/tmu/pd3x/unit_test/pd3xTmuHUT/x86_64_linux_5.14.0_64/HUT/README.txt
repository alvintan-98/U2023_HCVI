HUT's
-----
pd3xTmuHUT.ut

    Purpose: Test functionality of the PD3x tmu driver on DMDx testers

    History:
    Date:      Name     Description of change
    ================================================
    02/24/2020 kkaruppa  Created
    06/01/2022 athongkh Updated the loadboard information and the API list.

    Supported Tester Model: DiamondX

    Required HW: PD3x on slot 5 and GX1 (or DPIN86) on slot 14.

    Required Load Board:
        The DMDx 50 OHM Fixture Load Board (part # 650-6436) has the PD3x SQA Finger Board (part # 974-1841).
        This finger board has resistors connected to some channels and cable connections from
        the GX1 or DPIN96 channels to PD3x channels.

    Associated Adapter Boards:
        GX1x_PD3x_3Sites_AdapterBoard or DPIN96_PD3x_3Sites_AdapterBoard

    Simulation Supported: no (not all tests pass in simulation)

    Notes: To optimize the SQA HUT testing time, some API's that are not
        required to test on hardware are tested in EUT (../pd3xTmuEUT/pd3xTmuEUTLIB.cpp)


    APIs Tested:

        Include File for API's listed below:
            /vobs/idrivers/tmu/apps/TMU.h

        Connection
            TMU.Connect
            TMU.Disconnect
            TMU.GetConnectPath
            TMU.SetRange                 (EUT only)
            TMU.GetRangeMax              (EUT only)
            TMU.GetRangeMin              (EUT only)
            TMU.SetFilter                (EUT only)
            TMU.GetFilterType            (EUT only)
            TMU.GetFilterFrequency       (EUT only)
        Levels
            TMU.SetVoh                   (EUT only)
            TMU.SetVol                   (EUT only)
            TMU.SetVohVol                (EUT only)
            TMU.SetVtrig                 (EUT only)
            TMU.SetIoh                   (EUT only)
            TMU.SetIol                   (EUT only)
            TMU.SetIohIol                (EUT only)
            TMU.GetVoh                   (EUT only)
            TMU.GetVol                   (EUT only)
            TMU.GetVohHysteresis         (EUT only)
            TMU.GetVolHysteresis         (EUT only)
            TMU.GetVtrig                 (EUT only)
            TMU.GetVtrigHysteresis       (EUT only)
            TMU.GetIoh                   (EUT only)
            TMU.GetIol                   (EUT only)
            TMU.ReadCompareState         (EUT only)
            TMU.TestCompareState         (EUT only)
            TMU.GetConstraints           (EUT only)
       Trigger Management
            TMU.SetTrigger
            TMU.GetTriggerType           (EUT only)
            TMU.GetTriggerEdge           (EUT only)
            TMU.GetTriggerSyncRef        (EUT only)
            TMU.SetTriggerTimeDelay      (EUT only)
            TMU.SetTriggerEventDelay     (EUT only)
            TMU.GetTriggerTimeDelay      (EUT only)
            TMU.GetTriggerEventDelay     (EUT only)
        Measure Setup
            TMU.SetMeasureMode           (EUT only)
            TMU.SetInvalidMeasureValue   (EUT only)
            TMU.GetInvalidMeasureValue   (EUT only)
            TMU.GetMeasureSamples        (EUT only)
            TMU.GetMeasureMode           (EUT only)
            TMU.SetRiseTimeMeasure
            TMU.SetFallTimeMeasure
            TMU.SetPulseWidthMeasure
            TMU.SetDelayMeasure
            TMU.SetFrequencyMeasure
            TMU.SetPeriodMeasure
            TMU.SetDutyCycleMeasure
            TMU.SetDigitizeMeasure
            TMU.Initialize
            TMU.GetStartComparator       (EUT only)
            TMU.GetStopComparator        (EUT only)
            TMU.GetMeasureRefPin         (EUT only)
            TMU.GetMeasureRefPins        (EUT only)
            TMU.GetMeasureTriggerPin     (EUT only)
            TMU.GetMeasureTriggerPins    (EUT only)
            TMU.GetStartEdge             (EUT only)
            TMU.GetStopEdge              (EUT only)
            TMU.GetDigitizeMode          (EUT only)
            TMU.SetTimeout
            TMU.GetTimeout               (EUT only)
            TMU.GetMuxMode               (EUT only)
        Measure Statements
            TMU.MeasureRiseTime
            TMU.MeasureFallTime
            TMU.MeasurePulseWidth
            TMU.MeasureDelay
            TMU.MeasureFrequency
            TMU.MeasurePeriod
            TMU.MeasureDutyCycle
            TMU.MeasureDigitize          (EUT only)
            TMU.GetMeasurementType       (EUT only)
            TMU.Start
            TMU.Wait
            TMU.ReadStatus
            TMU.ReadMeasureSamples
            TMU.ReadMeasureAverage
        Frequency Counter
            TMU.MeasureFrequencyByCount
            TMU.ReadPulseCount
            TMU.ReadGateTime
            TMU.ReadResolution
            TMU.SetPrescaler             (EUT only)
            TMU.GetPrescaler             (EUT only)

    Instructions: Execute pd3xTmuHUT.ut from command line.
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
