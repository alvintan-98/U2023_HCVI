Note: This HUT is not for SQA testing.

HUT's
-----
PDPatternLoaderPerformanceTestHUT.ut
  
    ===============================================================================
    Purpose: Measures pattern load time, for different number of sites, different number of 
             pins and different pattern sizes.

    History:
    Date:      Name     Description of change                   
    ================================================
    02/23/2021 nscheele Initial release.
    06/03/2022 athongkh Updated the loadboard information and the API list.

    Supported Tester Model:   DiamondX with one or more PD3x instruments

    Required HW:              at least one PD3x board in any slot
                                                 
    Required Load Board Name: None
                              This HUT can be run with or without the DMDx 50 OHM Fixture Load Board (part # 650-6436)
                              that has the PD3x SQA Finger Board (part # 974-1841)

    Associated Adapter Boards: AutoConfig_320pins_1site for 1 PD3x slot
                               AutoConfig_640pins_1site for 2 PD3x slots,
                               AutoConfig_960pins_1site for 3 PD3x slots. 
   
    Simulation Supported:     Yes, but not all features can be tested in simulation.

    Pattern Descriptions:

        DIGVecGxPdFailing.uno.gz  PatternType = Logic Pattern, NumVecs = 64
        DIG032kVecGxPd.uno.gz, PatternType = Logic Pattern, NumVecs = 32768
        DIG016kVec320P.uno.gz, PatternType = Logic Pattern, NumVecs = 16384
        DIG016kVec640P.uno.gz, PatternType = Logic Pattern, NumVecs = 16384
        DIG016kVec960P.uno.gz, PatternType = Logic Pattern, NumVecs = 16384
        DIG065kVec320P.uno.gz, PatternType = Logic Pattern, NumVecs = 65536
        DIG065kVec640P.uno.gz, PatternType = Logic Pattern, NumVecs = 65536
        DIG065kVec960P.uno.gz, PatternType = Logic Pattern, NumVecs = 65536
        DIG262kVec320P.uno.gz, PatternType = Logic Pattern, NumVecs = 262144
        DIG262kVec640P.uno.gz, PatternType = Logic Pattern, NumVecs = 262144
        DIG262kVec960P.uno.gz, PatternType = Logic Pattern, NumVecs = 262144

        The following 3 patterns have GX pinusage and can be run to get a comparison of performance between GX and PD
        To run with these patterns:
            Change PatternSetup DIGSetup320 to use these patterns
            TEST(AdapterBoardSetup):
                Force the number of PDboards to be 1
                Change AdapterObjectName to be:
                    AutoConfig_GX_192pins_1site for GX
                    AutoConfig_320pins_1site for PD
            Recompile the test program and patterns
        DIG016kVec320P_Test.uno.gz, PatternType = Logic Pattern, NumVecs = 16384
        DIG065kVec320P_Test.uno.gz, PatternType = Logic Pattern, NumVecs = 65536
        DIG262kVec320P_Test.uno.gz, PatternType = Logic Pattern, NumVecs = 262144


    Instructions: Execute PDPatternLoaderPerformanceTestHUT.ut from command line.
        There should be no error message. All tests must pass.
