HSI2XBurstMUT.ut

    Purpose: Tests HSI2x waveform compiler and pattern burst functionality for HSI2x-EDUM using 
             HSI2x(Drive) and GX1(compare) or DPIN96 (compare) on hardware.

    Owner(s):   Gary Tellgren/Mahesh Dua
    Created:    10-31-2022

    History:
    Date         Name                       Description of change
    ==========   ========================   ============================================
    10-31-2022   Gary Tellgren/Mahesh Dua   Initial release
    03-02-2023   Anthony Zunino             Updating to MUT, adding MixedSerdesBurst and
                                            MixedPatternSlot Tests, updating AdapterBoard info

    Supported Tester         : DiamondX/DxV with an HSI2x and a DPIN96 instrument
    Required Hardware        : One HSI2x in Slot9 and one DPIN96 board in Slot 12
    Required Load Board Name : HSI2x to DPIN96 Loopback / SQA Fixture #6 LOADBOARD
    Associated Adapter Board : MixDigitalDPinDualSite_2
    
    TEST(s):
        LoadBoardCheck
        SystemCheck
        SimpleFunctional(MTD)
        BasicFunctional(MTD)
        Functional(Mixed)
        FunctionalDR16_1(Mixed)
        FailLogTest(MTD)
        FailLogTestDR16(Mixed)
        DatalogTest(MTD)
        DatalogTestDR16(Mixed)
        HSIKeepAliveTest
        KeepAliveTest(MTD)
        KeepAliveTest(Mixed)
        PinModes
        DrvSearch
        BasicFunctional_FreqDomain(MTD)
        Latency1
        Latency2
        HSI2xT0AlignmentTest
        SerdesBurst(Mixed)
        PatternSlotUsage(Mixed)

    Instructions: Execute HSI2XBurstMUT.ut from command line.
                  There should be no error message. All tests must pass.

    (Note: The unit test expects datalog to be off during the duration of test)
