
Benchmark UT's
--------------
viFpviBenchmarkHUT.ut

    Purpose: Test the performance of relative VI APIs on Diamondx FPVIx/FPVI for internal purposes
    Owner:   Abby Cheng 
    Created: 03/20/2023

    History:
    Date:    Name     Description of change
    ================================================
    03/20/23 abcheng  Created
    10/04/23 azunino  Added Transient Detect + ReadAlarms (for transient) benchmark

    Supported Tester: Diamondx (can also be run on simulator)
    Required HW:      1 FPVIx/FPVI instrument in any slot

    Supported Tester Models: DMDx
    Required Load Board: None

    API's Tested:
      Measure
        VI.MeasureVAverage 
        VI.MeasureIAverage 
      Ammeter and Load Compensation
        VI.SetAmmeterCompensation
        VI.SetBandwidth
        VI.SetBandwidthFactors
        VI.SetDefaultBandwidth
      Transient Detect
        VI.EnableTransientLimits
        VI.DisableTransientLimits
        VI.SetTransientLimits
      Miscellaneous Instructions
        VI.ReadAlarms

   Instructions: run viFpviBenchmarkHUT.ut on tester or simulator
     The dataviewer will have comma separated data that can be exported into a CSV file for analysis.
     The default adapterboard is using brd1_1site_gang0 to collect one site data. To collect data for two 
     or eight sites change the adapterboard to brd1_2site_gang0 or brd1_8site_gang0, respectively.

