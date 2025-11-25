
Benchmark UT's
--------------
1. pmvix_cbit_benchmark.ut

    Purpose: Test the performance of all CBIT APIs on Diamondx PMVI for internal purposes
    Owner:   Kevin Wu
    Created: 01/06/2022
 
    History:
    Date:    Name     Description of change
    ================================================
    01/06/22 kwu      Created
 
    Supported Tester: Diamondx (can also be run on simulator)
    Required HW:      1 or 2 PMVIx instrument in any slot
 
    Supported Tester Models: DMDx, DxV
    Required Load Board: None
 
    API's Tested:
    Control
        Open
        Close
        Set
    Output Status
        GetBooleanStatus
        GetUnsignedStatus
    
    Instructions: run pmvix_cbit_benchmark.ut on tester or simulator
        There should be no error messages. All tests must pass.
        The dataviewer will have comma separated data that can be exported into a CSV file for analysis
