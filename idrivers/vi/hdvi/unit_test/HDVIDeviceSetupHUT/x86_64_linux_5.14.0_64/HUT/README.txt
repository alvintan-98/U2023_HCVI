HUT's
-----
viHDVIDeviceSetupHUT.ut

    Purpose: Test SureTest DeviceSetup tasks on Diamondx HDVI.
    Owner:   Anthony Thongkham
    Created: 09/13/2022

    History:
    Date:    Name     Description of change
    ================================================
    09/13/22 athongkh Created

    Supported Tester Model: Diamondx

    Required HW: HDVI on any slot but SQA tester (ex. ca-sqa-dmdx1) has HDVI in slot 8.

    Required Load Board:
        Osprey SQA loadboard (979-1574-00), or a loadboard with the HDVI Jig (979-1649).

    Associated Adapter Board(s): using "HDVI_2sites_lb"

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
        
    Instructions: Execute viHDVIDeviceSetupHUT.ut from command line.
        There should be no error message. All tests must pass.

    CalibrateResistors Test:
        As this HUT is relying on HDVI finger board installed on the HDVI instrument, it may be
        exposed to random connectivity issue. In order to make it easy to detect the connectivity
        issue when new load board is installed, this HUT has the CalibrateResistors test to make
        that connections from the POGO to the resistors are good and the resistor values are
        within the spec limites.
        If the CalibrateResistors test passes, it will continue to run rest of the HUT tests as normal;
        otherwise, it will report the failing pins and skip rest of the HUT tests to avoid huge failing datalog.
        The user running this HUT should reseat the loadboard, clean the loadboard connection (if required).
        If connectivity problem persist, ask for hardware engineering support to resolve it.
        Always report connection issue to hardware engineering and steps taken to resolve them.
