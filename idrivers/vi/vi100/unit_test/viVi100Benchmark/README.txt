
Benchmark UT's
--------------
1. viVi100BenchmarkHUT.ut

    Purpose: Test the performance of all VI APIs on Diamondx VI100 for internal purposes
    Owner:   WT Su
    Created: 07/28/2022

    History:
    Date:       Name      Description of change
    ================================================
    07/28/2022  wtsu      Created
    09/12/2022  jpanopul  Modified to use only viVi100Benchmark.una

    Supported Tester: Diamondx (can also be run on simulator)
    Required HW:      1 or 2 VI100 instrument in any slot

    Supported Tester Models: DMDx, DxV
    Required Load Board: None

    API's Tested:
      Initialize
        VI.Initialize
      Connection
        VI.Connect 
        VI.ConnectDZ 
        VI.Disconnect 
        VI.Gate 
      Triggers
        VI.ConnectMeasureTrigger 
        VI.ConnectSourceTrigger 
        VI.DisconnectMeasureTrigger 
        VI.DisconnectSourceTrigger 
      Clamps
        VI.GetClampImax 
        VI.GetClampImin 
        VI.GetClampVmax 
        VI.GetClampVmin
        VI.SetClampsI 
        VI.SetClampsV 
      AmmeterAndLoadCompensation
        VI.SetAmmeterCompensation
        VI.SetBandwidthV 
        VI.SetDefaultBandwidth 
      Force
        VI.Force 
        VI.ForceI 
        VI.ForceV 
        VI.GetForceVRange 
      Measure
        VI.ClearMeasurements 
        VI.GetMeasureIRange 
        VI.GetMeasureSamples 
        VI.InitializeMeasure 
        VI.MeasureIAverage 
        VI.MeasureISamples 
        VI.MeasureVAverage 
        VI.MeasureVSamples 
        VI.ReadMeasureAverage 
        VI.ReadMeasureCount 
        VI.ReadMeasureGanged 
        VI.ReadMeasureSamples 
        VI.SetMeasureDelay 
        VI.SetMeasureFilter 
        VI.SetMeasureIRange 
        VI.SetMeasureMethod 
        VI.SetMeasureSamples 
        VI.SetMeasureVRange 
        VI.SetSamplesAverageCount 
        VI.StartMeasure 
      Waveform
        VI.DefineRampWaveform 
        VI.DefineTriangleWaveform 
        VI.DeleteAllWaveforms
        VI.DeleteWaveform 
        VI.GetRampWaveformStartLevel 
        VI.GetTriangleWaveformPeakLevel 
        VI.GetWaveformForceType 
        VI.GetWaveformLoopCount 
        VI.GetWaveformSampleRate 
        VI.GetWaveformSamples 
        VI.LoadWaveform 
        VI.PrepareWaveform 
        VI.SelectWaveform 
        VI.SetWaveformLoopCount 
        VI.SetWaveformRange 
        VI.SetWaveformSampleRate 
        VI.StartWaveform 
        VI.StopWaveform 
      Miscellaneous
        VI.GetAlarmMask
        VI.GetConstraints
        VI.ManageAlarms
        VI.ReadAlarms 
        VI.SetRailsV
        VI.SetTimeout 
        VI.Wait 

    Along with the above APIs the test also benchmarks the VI100 MCL::Executive property for the Levels Setup object.

    Instructions: run viVi100BenchmarkHUT.una or runBenchmark script on tester or simulator.
      There should be no error messages. All tests must pass.
      The dataviewer will have comma separated data that can be exported into a CSV file for analysis
      Typically, the tests takes (The time should be added here after all test cases being finished) to run on simulator, 
                 and (The time should be added here after all test cases being finished) to run on hardware.

      The master excel benchmark spreadsheet is located on teams at Proj NG-VI->Documents->General->Phase 4 - Design-Verify->SW->Benchmark->TTR_masterVI100_32.xlsx
      The spreadsheet is layed out so each TEST block has it's own sheet for data analysis. The sheet shows single-site analysis
      and 8-site analysis for each test in that TEST block.
      Instructions to update TTR_masterVI100_32.xlsx:
        Run the script runBenchmark.  This will create 2 .csv files. One file is single-site execution, the other file is 8-site execution.
        Open the .csv file in Excel.  Each TEST block data of the file can be copied and overlayed(pasted) onto the TTR_masterVI100_32.xlsx.
        The data should line up correctly and overlay the existing data.  If not then find out why the data is out of alignment and fix.
        The graphs will automatically be updated to the new data that was pasted into the spreadsheet.
        Save the excel workbook.
      Instructions to add additonal tests into an existing spreadsheet.
        Copy the desired spreadsheet to a new spreadsheet.  This new spreadsheet will be deleted when the task is completed.
        Cut (not copy) the rows of data including the graphs from the new spreadsheet and paste onto the desired spreadhseet at the bottom. Keep the number of rows between tests the same.
        Doing the cut vs copy is important and the graphs will be updated from the corresponding data.
        Update the spreadhseet with new data from the .csv file as above in Instructions to update TTR_masterVI100_32.xlsx.
        Delete the new spreadhseet that graphs were cut from.
        Save the excel workbook.
        


