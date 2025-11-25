HUT's
-----
pd3xTimeAlignment.ut (not used for SQA test but for development or engineering purpose verification)

    Purpose: Test the timing alignment between GX1x and PD3x on VI digitizer (ADC measurement), Digital Level
             Comparator, and TMU measurement.
    Owner:   Anthony T
    Created: 01/03/2023

    History:
    Date:    Name     Description of change
    ================================================
    01/03/23 athongkh Created

    Supported Tester Model: DiamondX

    Required HW: - PD3x on slot 5 and GX1 (or DPIN96) on slot 14 on DMDx
                 
    Required Load Board:
        The DMDx 50 OHM Fixture Load Board (part # 650-6436) has the PD3x SQA Finger Board (part # 974-1841).
        This finger board has resistors connected to some channels and cable connections from
        the GX1 or DPIN96 channels to PD3x channels.

    Associated Adapter Boards:
        GX1_PD3x_4Sites_12p5V for the 12.5V compliance mode (mode 1) and
        GX1_PD3x_4Sites_25V for the 25V compliance mode (mode 2).

    Simulation Supported: Yes

    Instructions: Execute pd3xTimeAlignment.ut from command line.
        There should be no error message. All tests must pass.

    Connectivity Issue Check:
        As this HUT is relying on PD3x finger board installed on the PD3x and GX1 instruments,
        it is exposed to random connectivity issue. In order to make it easy to detect the connectivity issue when
        new load board is installed, this HUT has been updated with connection resistance test as first system level test.
        If the connection test passes, it will continue to run rest of the HUT tests as normal.
        If the connection test fails, it will report the failing pins and skip rest of the HUT
        tests (as they more than likely will fail).
        The user running this HUT should reseat the load board, clean the load board connection (if required) and
        if connectivity problem persist, ask for hardware engineering support to resolve it.
        Always report connection issue to hardware engineering and steps taken to resolve them.
