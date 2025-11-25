
Benchmark UT's
--------------
1. tmuVi100Benchmark.ut

    Purpose: Evaluate the performance of selected TMU APIs on the DiamondX VI100 for internal testing purposes.
    Owner:   Vincent Tien
    Created: 11/11/2024
 
    History:
    Date:       Name     Description of change
    ================================================
    11/11/2024  vtien    Created
    05/06/2025  luqman   Revised the purpose description
 
    Supported Tester: Diamondx (can also be run on simulator)
    Required HW:      1 VI100 instrument in any slot
 
    Supported Tester Models: DMDx, DxV
    Required Load Board: None
 
    API's Tested:
    TMU Levels
        TMU.ReadCompareState
    TMU Measure Statements
        TMU.MeasureFrequency
        TMU.MeasurePeriod
        TMU.ReadStatus
    TMU Frequency Counter
        TMU.MeasureFrequencyByCount
        TMU.ReadPulseCount
        TMU.ReadResolution

    Instructions: run tmuVi100BenchmarkHUT.ut or runBenchmark script on tester or simulator
        There should be no error messages. All tests must pass.
        The dataviewer will have comma separated data that can be exported into a CSV file for analysis
