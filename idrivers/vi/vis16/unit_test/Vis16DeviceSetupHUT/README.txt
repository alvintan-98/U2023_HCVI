HUT's
-----
viVis16DeviceSetupHUT.ut

    Purpose: Test SureTest DeviceSetup tasks on DMDx VIS16.
    Owner:   YT Huang
    Created: 17/11/2022

    History:
    Date:    Name     Description of change
    ================================================
    17/11/22 yhuang   Created

    Supported Tester Model: DMDx

    Required HW: VIS16 in Slot 11.

    Required Load Board: CCTEST SQA loadboard
                         974-1648 "VIS16/DPS16 MEASURE JIG L" in correct location

    Associated Adapter Board(s): using "my_lb"

    Channels, pins, pin groups, and resistor values:

    Diamond     Unison       Resistor
    Channels    Channels     Values
    ----------------------------------
    0, 1           1, 2        50  Ohms (2 channels are tied together for ganged by 2)
    2              3          3.9M Ohms
    3              4
    4              5           22M Ohms
    5              6
    6              7
    7              8             2 Ohms
    8              9           499 Ohms
    9             10
    10            11          5.1K Ohms
    11            12
    12            13          510K Ohms
    13            14
    14            15
    15            16            10 Ohms

    Pins        Unison Channels
    -------------------------------
    pin1        1
    pin3        3
    pin5        5
    pin8        8
    pin9        9
    pin11       11
    pin13       13
    pin16       16

    PinGroups     Pins
    ----------------------------------
    pgRes50G2     pin1
    pgRes3P9M     pin3
    pgRes22M      pin5
    pgRes2        pin8
    pgRes499      pin9
    pgRes5P1K     pin11
    pgRes510K     pin13
    pgRes10       pin16

    Simulation Supported: Yes

    DeviceSetup Tasks Tested:
        SetVoltage
        ChangeVoltage
        MaxExpectedVoltage
        MaxAllowedCurrent
        MinAllowedCurrent
        SetCurrent
        ChangeCurrent
        MaxExpectedCurrent
        MaxAllowedVoltage
        MinAllowedVoltage
        SupplyConnectMode
        RemoveSupply
        
    Instructions: Execute viVis16DeviceSetupHUT.ut from command line.
        There should be no error message. All tests must pass.

    CalibrateResistors Test:
        As this HUT is relying on VIS16 finger board installed on the VIS16 instrument, it may be
        exposed to random connectivity issue. In order to make it easy to detect the connectivity
        issue when new load board is installed, this HUT has the CalibrateResistors test to make
        that connections from the POGO to the resistors are good and the resistor values are
        within the spec limites.
        If the CalibrateResistors test passes, it will continue to run rest of the HUT tests as normal;
        otherwise, it will report the failing pins and skip rest of the HUT tests to avoid huge failing datalog.
        The user running this HUT should reseat the loadboard, clean the loadboard connection (if required).
        If connectivity problem persist, ask for hardware engineering support to resolve it.
        Always report connection issue to hardware engineering and steps taken to resolve them.
