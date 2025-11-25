HUT's
-----
PD3xLevelsHUT.ut

    Purpose: Tests the DIGITAL generic driver API implementations for PD3x.


    Owner: Kalai Karuppaiyan
    Created: July 23, 2020

    History:
    Date:      Name     Description of change       
    ================================================
    07/23/2020 kkaruppa Initial release.
    06/01/2022 athongkh Updated the loadboard information and the API list.
    
    Supported Tester Model: DiamondX

    Required HW: PD3x on slot 5 and GX1 (or DPIN86) on slot 14.

    Required Load Board:
        The DMDx 50 OHM Fixture Load Board (part # 650-6436) has the PD3x SQA Finger Board (part # 974-1841).
        This finger board has resistors connected to some channels and cable connections from
        the GX1 or DPIN96 channels to PD3x channels.

    Associated Adapter Boards:
        GX1x_PD3x_9Sites_AdapterBoard_12p5V or DPIN96_PD3x_3Sites_AdapterBoard_12p5V for the 12.5V compliance mode (mode 1) and
        GX1x_PD3x_9Sites_AdapterBoard_25V or DPIN96_PD3x_3Sites_AdapterBoard_25V for the 25V compliance mode (mode 2).

    Simulation Supported: Yes

    Notes: To optimize the SQA HUT testing time, some API's that are not
        required to test on hardware are tested in EUT (../PD3xLevelsEUT/PD3xLevelsEUTLIB.cpp)

    APIs Tested:

        Include File for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        Pin Modes
            DIGITAL.SetDriveMode
            DIGITAL.GetDriveMode
            DIGITAL.SetCompareMode
            DIGITAL.GetCompareMode         (EUT only)
            DIGITAL.SetLoadMode
            DIGITAL.GetLoadMode
        Levels
            DIGITAL.SetVoh
            DIGITAL.GetVoh
            DIGITAL.SetVol
            DIGITAL.GetVol
            DIGITAL.SetVohVol
            DIGITAL.SetIoh
            DIGITAL.SetIol
            DIGITAL.SetIohIol
            DIGITAL.GetIoh
            DIGITAL.GetIol
            DIGITAL.GetIohRange
            DIGITAL.GetIolRange
            DIGITAL.SetVref
            DIGITAL.GetVref
            DIGITAL.SetRlv
            DIGITAL.GetRlv
            DIGITAL.SetVih                 (EUT only)
            DIGITAL.SetVil                 (EUT only)
            DIGITAL.SetVihVil
            DIGITAL.GetVih                 (EUT only)
            DIGITAL.GetVil                 (EUT only)
            DIGITAL.SetClv                 (EUT only)
            DIGITAL.GetClv                 (EUT only)
            DIGITAL.SetVch                 (EUT only)         
            DIGITAL.SetVcl                 (EUT only)
            DIGITAL.SetVchVcl              (EUT only)
            DIGITAL.GetVch                 (EUT only)
            DIGITAL.GetVcl                 (EUT only)
        Pin States
            DIGITAL.SetDriveState
            DIGITAL.GetDriveState
            DIGITAL.ReadCompareState
            DIGITAL.TestCompareState
            DIGITAL.TestCompareStateSequential
        Connect
            DIGITAL.Connect
            DIGITAL.Disconnect
            DIGITAL.GetConnectState
        Parameter Search
            DIGITAL.ExecuteSearch
            DIGITAL.ReadSearchResult 
        Miscellaneous
            DIGITAL.Initialize
            DIGITAL.SetTimeout
            DIGITAL.GetConstraints         (EUT only)
            DIGITAL.GetInvalidFloatValuea  (EUT only)
            DIGITAL.GetInvalidIntegerValue (EUT only)


    Instructions: Execute PD3xLevelsHUT.ut from command line.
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
