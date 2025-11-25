HUT's
-----
PDMTDPatternLoaderHUT.ut

    Purpose: Test MTD pattern loader operation. No burst is 
             executed. The test program will evaluate the pattern memory 
             against known good pattern memory images and then decide whether 
             the test is pass or fail after pattern load is done.

    History:
    Date:      Name     Description of change                   
    ================================================
    05/26/2021 NTS      Initial release
    01/10/2022 HZ       Renamed from PDMtd to PDMTD...
    06/02/2022 athongkh Updated the loadboard information and the API list.
  
    Supported Tester Model:   DiamondX with PD3x instruments

    Required HW:              One PD3x board in slot 5.
                              Note: If multiple PD3x boards are in the sysmtem, the PD3x board in the first slot will be used.
                                                 
    Required Load Board Name: None
                              Note: This HUT can be run also if the DMDx 50 OHM Fixture Load Board (part # 650-6436) is docked.

    Associated Adapter Board: AutoConfig_EvenOdd_Generic_1Site_MTD

    Simulation Supported:     No

    Pattern Descriptions:

        MTD1_PatA
            D_50M Pins on first segment 1~16
            D_80M Pins on first segment 16~31
            D_200M Pins on second segment 81~96
            D_100M Pins on third segment 161~176
        MTD2_PatA
            D_50M Pins on first segment 0~15
            D_200M Pins on second segment 64~79
            D_100M Pins on third segment 128~143

    APIs Tested:

        Include File for API's listed below:
            /vobs/idrivers/digital/apps/DIGITAL.h

        Connection
            DIGITAL.Connect
        Burst Control
            DIGITAL.TestPattern
            DIGITAL.GetNumPatternInfoRecs
            DIGITAL.GetPatternInfo
            DIGITAL.GetPatternPinInfo
       Flags and Counters
            DIGITAL.ReadCounter
        Miscellaneous
            DIGITAL.SetTimeout

    Instructions: Execute PDMTDPatternLoaderHUT.ut from command line.
        There should be no error message. All tests must pass.
