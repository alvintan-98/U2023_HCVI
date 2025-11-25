
Benchmark UT's
--------------
1. viHcviBenchmarkHUT.ut

    Purpose: Test the performance of all VI APIs on Diamondx HCVI for internal purposes
    Owner:   Luqman
    Created: 10/28/2025

    History:
    Date:       Name      Description of change
    ================================================
    10/28/2025  luqman    Created

    Supported Tester: Diamondx (can also be run on simulator)
    Required HW:      1 or 2 HCVI instrument in any slot

    Supported Tester Models: DMDx, DxV
    Required Load Board: None

    API's Tested (TBD):


    Instructions: run viHcviBenchmarkHUT.una or runBenchmark script on tester or simulator.
      There should be no error messages. All tests must pass.
      The dataviewer will have comma separated data that can be exported into a CSV file for analysis
      Typically, the tests takes (The time should be added here after all test cases being finished) to run on simulator, 
                 and (The time should be added here after all test cases being finished) to run on hardware.