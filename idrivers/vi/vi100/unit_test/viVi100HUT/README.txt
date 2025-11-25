List each HUT in this directory separately in this file:

HUT's
-----
1. viVi100HUT.ut

   Purpose: Test all VI APIs on Diamondx VI100
   Owner:   Vincent Tien
   Created: 04/07/2021

   History:
   Date:      Name     Description of change
   ================================================
   04/07/2021 vtien    Created
   07/16/2021 vtien    TEST(GangRegister) new test to test values of the registers related to gang
   08/11/2023 echen    TEST(Alarms) Test ReadAlarms API and related register values
   05/07/2024 wtsu     TEST(GDTSysConnectTEST) test system connection status on system GDT

   Supported Tester: Phoenix
   Supported Tester Models: Diamondx

   Required HW: 1 or 2 VI100 on any slot.
   Required Load Board Name: N/A

   Tests and the API's tested are briefly described below,
   More information can be found in SharePoint Group, Proj NG-VI, Documents > General > Phase 4 - Design-Verify > SW > NGVI_VI100_vi_hut_test_plan.docx

   API's Tested:
     Config
       None (will be tested in the future)

     Connect
       VI.Connect
       VI.ConnectDZ
       VI.Disconnect
       VI.GetConnectPath
       VI.GetConnectMode
       VI.GetConnectDZMode
       VI.SetSwitchMode
       VI.GetSwitchMode
       VI.Gate
       VI.GetGateState
       VI.ConnectMeasureTrigger        
       VI.DisconnectMeasureTrigger     
       VI.GetMeasureTriggerConnectState
       VI.GetMeasureTriggerSyncRef     
       VI.ConnectSourceTrigger         
       VI.DisconnectSourceTrigger      
       VI.GetSourceTriggerConnectState 
       VI.GetSourceTriggerSyncRef

     Clamp
       VI.SetClampsI
       VI.GetClampImax
       VI.GetClampImin
       VI.SetClampsV
       VI.GetClampVmax
       VI.GetClampVmin

     Force
       VI.ForceV
       VI.GetForceV
       VI.GetForceVRange
       VI.ForceI
       VI.GetForceI
       VI.GetForceIRange
       VI.Force
       VI.GetForceType

     Measure
       VI.SetInvalidMeasureValue
       VI.GetInvalidMeasureValue
       VI.SetMeasureVRange
       VI.GetMeasureVRange
       VI.SetMeasureIRange
       VI.GetMeasureIRange
       VI.SetMeasureSamples
       VI.GetMeasureSamples
       VI.SetMeasureDelay
       VI.GetMeasureDelay
       VI.GetMeasureFilterType
       VI.GetMeasureFilterFrequency
       VI.SetMeasureMethod
       VI.GetMeasureMethod
       VI.InitializeMeasure
       VI.MeasureVAverage
       VI.MeasureVSamples
       VI.MeasureVdiffAverage
       VI.MeasureVdiffSamples
       VI.MeasureIAverage
       VI.MeasureISamples
       VI.ClearMeasurements
       VI.StartMeasure
       VI.StartMeasureDiff    
       VI.GetMeasureType    
       VI.GetMeasureMode    
       VI.GetMeasureRefPins
       VI.ReadMeasureAverage
       VI.ReadMeasureGanged
       VI.ReadMeasureCount
       VI.SetSamplesAverageCount
       VI.GetSamplesAverageCount

     Waveform
       VI.DefineRampWaveform
       VI.DefineTriangleWaveform
       VI.GetWaveformType    
       VI.GetWaveformForceType    
       VI.GetWaveformSamples    
       VI.SetWaveformSampleRate    
       VI.GetWaveformSampleRate    
       VI.SetWaveformRange    
       VI.GetWaveformRange    
       VI.SetWaveformLoopCount
       VI.GetWaveformLoopCount    
       VI.GetRampWaveformStartLevel  
       VI.GetRampWaveformStopLevel  
       VI.GetTriangleWaveformStartLevel  
       VI.GetTriangleWaveformPeakLevel  
       VI.LoadWaveform
       VI.SelectWaveform
       VI.PrepareWaveform
       VI.StartWaveform
       VI.StopWaveform
       VI.DeleteWaveform
       VI.DeleteAllWaveforms    

     Compensation
       VI.SetDefaultBandwidth
       VI.SetBandwidthV
       VI.GetCompensationVType
       VI.GetCompensationVCload
       VI.SetBandwidth
       VI.GetBandwidth

     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       VI.SetRailsV
       VI.GetRailVmax
       VI.GetRailVmin
       VI.SetAccuracy
       VI.GetAccuracy
       VI.Initialize
       VI.GetConstraints
       VI.ReadAlarms
       VI.ManageAlarms

   Tests for Regression Testing:
     LoadBoardCheck
        Display Loadboard information. It also performs some environment settings for all other tests, such as ACT_SETTLE and CAL_BYPASS settings.
        This must be first test and cannot be bypassed.
     InitializeAdapterBoard
        Identify VI100 boards on the testhead crate and initialize the adapterboard which will be used in the reset of the tests.
        This must be second test and cannot be bypassed.
     InstrumentBoardInfo
        Display and validate VI100 boards' FPGA revisions including CPin and VIC which should be at least the minimum revision required to run this HUT.
     EVMAPCheck
        Check EVMAP, whether 1to1 mapping of 8 backplane event lines to segment event lines.
     SniffRunTimeTagSpeed
        Sniff the time it takes for a tag to make the round trip to VIC and back.
     ConnectRegister
        Test Connect API's by validating the related registers are written correctly.
     Rails
        Test VI.SetRailsV API by validating the related register values and the values gotten from VI.GetRailVmax and VI.GetRailVmin.
     ForceV
        Test VI.ForceV API by passing various values in every force ranges. The passing ranges are are validated to be promoted to the specific range correctly.
     ForceI
        Test VI.ForceI API by passing various values in every force ranges. The passing ranges are are validated to be promoted to the specific range correctly.
     VClamps
        Test Voltage Clamp API's by validating the related registers are written correctly.
     IClamps
        Test Current Clamp API's with every current ranges and validate the related registers are written correctly.
     BandwidthFrequency
        Test VI.SetBandwidth API in both FV and FI modes with various frequencies and validate the related registers are written correctly.
        The passing frequencies are validated to be promoted to the specific frequency correctly.
        VI.GetCompensationVType is tested as well that a proper compensation type is chosen.
     BandwidthV
        Test VI.SetBandwidthV API in both FV and FI modes with various compensation types.
     ForceClamp
        Test the interaction between Force API's and Clamp API's.
     Force
        Test Force API with various combinations of force, range and clamp values in both FV and FI modes.
     VClampsRails
        Validate that VI.SetClampsV API would properly adjust rails in automatic rail mode.
     ForceRails
        Validate that VI.ForceV API would properly adjust rails in automatic rail mode.
     PowerCompliance
        Test the power compliance with Force and Clamp API's.
        Various voltage and current values are tested, especially on the boundary of power compliance curves.
     SetMeasureVRange
        Test VI.SetMeasureVRange API with various scenarios to check whether the handling of measure voltage range is correct in measure type VI_MEASURE_V, VI_MEASURE_VDIFF, and VI_MEASURE_I_VDIFF. 
        VI100 has the support to setup both non-differential and differential measure voltage range, depending on which API form is used and which measure type of the pins are.
     ReadMeasureSamples
        Test VI.ReadMeasureSamples API by overwritting the capture memory to simulate capture memory loading procedure, and then validating the data read back by the API.
     MeasureVAverage
        Test VI.MeasureVAverage API with various measure settings. It measures the pins that are connected locally and being forced with voltage by Force API's.
        In the sub-test "Test ForceI MeasureV", cal-resistors are connected to pins and current is forced to produce voltage.
     MeasureIAverage
        Test VI.MeasureIAverage API with various measure settings.
        It measure the pins that are connected locally to cal-resistors and forced with voltage or current by Force API's.
     MeasureVSamples
        Test VI.MeasureVSamples API. It has the same testing conditions and procedures as those in Test MeasureVAverage, except the API being validated is replaced with VI.MeasureVSamples.
     MeasureISamples
        Test VI.MeasureISamples API. It has the same testing conditions and procedures as those in Test MeasureIAverage, except the API being validated is replaced with VI.MeasureISamples.
     MeasureVdiffAverage
        Test VI.MeasureVdiffAverage API with various measure settings. It measures the differential voltage between pins that are connected locally and being forced with voltage by Force API's.
        In the sub-test "Test ForceI MeasureVdiffAverage", cal-resistors are connected to one pin in the pair and current is forced to that pin to produce voltage.
        The pair of pins are adjacent and not across segments.
     MeasureVdiffSamples
        Test VI.MeasureVdiffSamples API with various measure settings. It measures the differential voltage between pins that are connected locally and being forced with voltage by Force API's.
        In the sub-test "Test ForceI MeasureVdiffSamples", cal-resistors are connected to one pin in the pair and current is forced to that pin to produce voltage.
        The pair of pins are adjacent and not across segments.
     Wait
        Test VI.Wait API in various scenarios, including the waits for sourcing and measuring triggered by CPU or external trigger, rail changes, connect state change, and gate state change.
     StartMeasureCpuV
        Test VI.StartMeasure API with VI_MEASURE_V for CPU trigger. The testing conditions and procedures are similar to Test MeasureVAverage and MeasureVSamples.
     StartMeasureCpuI
        Test VI.StartMeasure API with VI_MEASURE_I for CPU trigger. The testing conditions and procedures are similar to Test MeasureIAverage and MeasureISamples.
     StartMeasureCpuVI
        Test VI.StartMeasure API with VI_MEASURE_V_I for CPU trigger. The testing conditions and procedures are similar to StartMeasureCpuV and StartMeasureCpuI.
        The difference is that the voltage and current are measured together.
     StartMeasureDiffCpuVdiff
        Test VI.StartMeasureDiff API with VI_MEASURE_VDIFF for CPU trigger. The testing conditions and procedures are similar to Test MeasureVdiffAverage and MeasureVdiffSamples.
     StartMeasureDiffCpuIVdiff
        Test VI.StartMeasureDiff API with VI_MEASURE_I_VDIFF for CPU trigger. It measures the differential voltage between pins and the pins' current at the same time.
     StartMeasureTriggerV
        Test VI.StartMeasure API with VI_MEASURE_V for external trigger. The testing conditions and procedures are similar to Test StartMeasureCpuV.
     StartMeasureTriggerI
        Test VI.StartMeasure API with VI_MEASURE_I for external trigger. The testing conditions and procedures are similar to Test StartMeasureCpuI.
     StartMeasureTriggerVI
        Test VI.StartMeasure API with VI_MEASURE_V_I for external trigger. The testing conditions and procedures are similar to Test StartMeasureCpuVI.
     StartMeasureDiffTriggerVdiff
        Test VI.StartMeasure API with VI_MEASURE_VDIFF for external trigger. The testing conditions and procedures are similar to Test StartMeasureDiffCpuVdiff.
     StartMeasureDiffTriggerIVdiff
        Test VI.StartMeasure API with VI_MEASURE_I_VDIFF for external trigger. The testing conditions and procedures are similar to Test StartMeasureDiffCpuIVdiff.
     WaveformTriggers
        Test Waveform API's with various waveform settings. CPU and external triggers are tested.
     MeasureTriggerErrorAlarm
        Test the handling of event trigger errors and alarms in measurement by Measure API's.
     SourceTriggerErrorAlarm
        Test the handling of event trigger errors and alarms in sourcing by Waveform API's
     ClearMeasurements
        Test VI.ClearMeasurements API specifically for aborting capture. The general scenario is tested as a part of Test ReadMeasureCount.
     InitializeMeasure
        Test VI.InitializeMeasure API with various scenarios, including single-ended measurement and differential measurement with CPU trigger and external trigger.
        The handling of aborting capture by calling VI.InitializeMeasure is also tested.
     ReadMeasureCount
        Test VI.ReadMeasureCount and VI.ClearMeasurements API's with various measure settings. The handling of measure trigger error is tested as well.
     ReadPower
        Validate that VI100_PR_READ_POWER Property keeps the voltage, current, and differential voltage values from the last measurement read.
     LevelsSetup
        Test Level Setup Objects that should program the FW correctly.
        Validate no errors and FV_RNG or IRNG is programmed correctly.
        Use MeasureVAverage to validate force value.
     Initialize
        Test VI.Initialize API that all supported properties and register values are initialized as default values.
     PostMVDCapture
        Test the scenario that after coming out of MVD mode at 3V Unipolar range, the capture in single-ended measurement with forcing 0V.
        Test the scenario that changing Vdiff stimulus between end of acquisition and readback of the acquisition will not cause OVF.
      Alarms
        Test ReadAlarms API and related register values.
     LastTest
        Restore high voltage enable to the status before SW override and reset ACT_SETTLE.
        This must be the last test and cannot be bypassed.

   Other Tests:
     Defaults
        Test default values after test program load, after start-of-test and end-of-test.
        This test also performs in EUT and it doesn't provide FW or HW confirmation, so it doesn't need to be in the HUT regression.
     Constraints
        Test GetConstraints API.
        This test also performs in EUT and it doesn't provide FW or HW confirmation, so it doesn't need to be in the HUT regression.
     GangRegister
        Test values of the registers related to ganging, including static and dynamic ganging.
        This should be in HUT regression, but it is not complete yet. Once it is done, it will performed in HUT regression as well.
     MaxCapture
        Test the VI.StartMeasure API for VI_MEASURE_SAMPLES mode and VI_MEASURE_V_I type with max MeasureSampleCount and max MeasureSampleAverageCount.
        This test generally takes about 10 minutes.
     MVDMaxCapture
        Test the VI.StartMeasureDiff API for VI_MEASURE_SAMPLES mode and VI_MEASURE_I_VDIFF type with max MeasureSampleCount and max MeasureSampleAverageCount.
        This test generally takes about 50 minutes.
     RailEDVT_Stage5_Exp2
        Perform Programmable Rail EDVT - Stage 5 Experiment 2 values.
     RailEDVT_Stage5_Exp3
        Perform Programmable Rail EDVT - Stage 5 Experiment 3 values.
     RailEDVT_Stage5_Exp4
        Perform Programmable Rail EDVT - Stage 5 Experiment 4 values.
     RailEDVT_Stage5_MinMaxMin
        Perform Programmable Rail EDVT - Stage 5, Min to Max to Min.
     MvdBasicEDVT
        Perform basic differential Voltage measurement EDVT.
     MiMvdBasicEDVT
        Perform basic differential Voltage and Current concurrent measurement EDVT.
     DvmBusyEDVT
        Perform basic differential Voltage measurement EDVT which can be looped by setting the operator variable DvmBusyEDVT_LoopCount.
     BasicWaveformEDVT
        Perform basic waveform EDVT, including CPU trigger and external trigger.
     EventEDVT
        Perform event bus EDVT.
     GDTTEST
        Provide test cases and conditions for GDT testing.
     GDTSysConnectTEST
        Provide test cases to verify system GDT display for SYS.Connect, SYS.Disconnect and SYS.DisconnectAll. This test also can be used to verify the correctness of VI100 CalBus LED GDT display.

   Limitations:

   Notes: To optimize the SQA HUT testing time, properties that are not
     required to test on hardware are tested in the EUT (viVi100EUT)

   Instructions: run viVi100HUT.ut on tester
     There should be no error messages. All tests must pass.

2. viVi100SyncSSiteHUT.ut

   Purpose: Test all VI APIs on Diamondx VI100 for sync trigger on single site
   Owner:   Kevin Wu
   Created: 01/05/2023

   History:
   Date:      Name     Description of change
   ================================================

   Supported Tester: Phoenix
   Supported Tester Models: Diamondx

   Required HW: 1 VI100 on any slot.
   Required Load Board Name: N/A

   Tests and the API's tested are briefly described below,
   More information can be found in SharePoint Group, Proj NG-VI, Documents > General > Phase 4 - Design-Verify > SW > NGVI_VI100_vi_hut_test_plan.docx

   API's Tested:
     Config
       None (will be tested in the future)
     Connect
       VI.Gate
       VI.ConnectMeasureTrigger
       VI.ConnectSourceTrigger
       VI.DisconnectMeasureTrigger
       VI.DisconnectSourceTrigger
     Clamp
       VI.SetClampsV
     Force
       VI.ForceV
       VI.GetForceV
       VI.GetForceVRange
       VI.ForceI
       VI.GetForceI
       VI.GetForceIRange
       VI.Force
       VI.GetForceType
     Measure
       VI.SetInvalidMeasureValue
       VI.ClearMeasurements
       VI.StartMeasure
       VI.ReadMeasureSamples
       VI.ReadMeasureCount
     Ripple
       None
     Waveform
       VI.DefineWaveform
       VI.DefineRampWaveform
       VI.DefineTriangleWaveform
       VI.SetWaveformSampleRate
       VI.SetWaveformRange
       VI.SetWaveformLoopCount
       VI.LoadWaveform
       VI.SelectWaveform
       VI.PrepareWaveform
       VI.StartWaveform
       VI.StopWaveform
       VI.DeleteWaveform
     Compensation
       None (tested in viVi100HUT.ut)
     Miscellaneous
       VI.SetTimeout
       VI.Wait

   Tests for Regression Testing:
     LoadBoardCheck
        Display Loadboard information. It also performs some environment settings for all other tests, such as ACT_SETTLE and CAL_BYPASS settings.
        This must be first test and cannot be bypassed.
     InitializeAdapterBoard
        Identify VI100 boards on the testhead crate and initialize the adapterboard which will be used in the reset of the tests.
        This must be second test and cannot be bypassed.
     InstrumentBoardInfo
        Display and validate VI100 boards' FPGA revisions including CPin and VIC which should be at least the minimum revision required to run this HUT.
     FvMvTrigger
        Test source/measure triggers on the same site with start/step trigger using VI_FORCE_V and VI_MEASURE_V.
     FvMvdiffTrigger
        Test source/measure triggers on the same site with start/step trigger using VI_FORCE_V and VI_MEASURE_VDIFF.
     FiMiTrigger
        Test source/measure triggers on the same site with start/step trigger using VI_FORCE_I and VI_MEASURE_I.
     FiMivTrigger
        Test source/measure triggers on the same site with start/step trigger using VI_FORCE_I and VI_MEASURE_V_I.
     FvMivdiffTrigger
        Test source/measure triggers on the same site with start/step trigger using VI_FORCE_I and VI_MEASURE_I_VDIFF.
     LastTest
        Restore high voltage enable to the status before SW override and reset ACT_SETTLE.
        This must be the last test and cannot be bypassed.

   Instructions: run viVi100SyncSSiteHUT.ut on tester
     There should be no error messages. All tests must pass.

3. viVi100SyncMSiteHUT.ut

   Purpose: Test all VI APIs on Diamondx VI100 for sync trigger on multiple sites
   Owner:   Kevin Wu
   Created: 01/05/2023

   History:
   Date:      Name     Description of change
   ================================================

   Supported Tester: Phoenix
   Supported Tester Models: Diamondx

   Required HW: 1 VI100 on any slot.
   Required Load Board Name: N/A

   Tests and the API's tested are briefly described below,
   More information can be found in SharePoint Group, Proj NG-VI, Documents > General > Phase 4 - Design-Verify > SW > NGVI_VI100_vi_hut_test_plan.docx

   API's Tested:
     Config
       None (will be tested in the future)
     Connect
       VI.Gate
       VI.ConnectMeasureTrigger
       VI.ConnectSourceTrigger
       VI.DisconnectMeasureTrigger
       VI.DisconnectSourceTrigger
     Clamp
       VI.SetClampsV
     Force
       VI.ForceV
       VI.GetForceV
       VI.GetForceVRange
       VI.ForceI
       VI.GetForceI
       VI.GetForceIRange
       VI.Force
       VI.GetForceType
     Measure
       VI.SetInvalidMeasureValue
       VI.ClearMeasurements
       VI.StartMeasure
       VI.ReadMeasureSamples
       VI.ReadMeasureCount
     Ripple
       None
     Waveform
       VI.DefineWaveform
       VI.DefineRampWaveform
       VI.DefineTriangleWaveform
       VI.SetWaveformSampleRate
       VI.SetWaveformRange
       VI.SetWaveformLoopCount
       VI.LoadWaveform
       VI.SelectWaveform
       VI.PrepareWaveform
       VI.StartWaveform
       VI.StopWaveform
       VI.DeleteWaveform
     Compensation
       None (tested in viVi100HUT.ut)
     Miscellaneous
       VI.SetTimeout
       VI.Wait

   Tests for Regression Testing:
     LoadBoardCheck
        Display Loadboard information. It also performs some environment settings for all other tests, such as ACT_SETTLE and CAL_BYPASS settings.
        This must be first test and cannot be bypassed.
     InitializeAdapterBoard
        Identify VI100 boards on the testhead crate and initialize the adapterboard which will be used in the reset of the tests.
        This must be second test and cannot be bypassed.
     InstrumentBoardInfo
        Display and validate VI100 boards' FPGA revisions including CPin and VIC which should be at least the minimum revision required to run this HUT.
     FvMvTrigger
        Test source/measure triggers from different sites with start/step trigger types using VI_FORCE_V and VI_MEASURE_V.
     FvMvdiffTrigger
        Test source/measure triggers from different sites with start/step trigger types using VI_FORCE_V and VI_MEASURE_VDIFF.
     FiMiTrigger
        Test source/measure triggers from different sites with start/step trigger types using VI_FORCE_I and VI_MEASURE_I.
     FiMivTrigger
        Test source/measure triggers from different sites with start/step trigger types using VI_FORCE_I and VI_MEASURE_V_I.
     FvMivdiffTrigger
        Test source/measure triggers from different sites with start/step trigger types using VI_FORCE_I and VI_MEASURE_I_VDIFF.
     LastTest
        Restore high voltage enable to the status before SW override and reset ACT_SETTLE.
        This must be the last test and cannot be bypassed.

   Instructions: run viVi100SyncMSiteHUT.ut on tester
     There should be no error messages. All tests must pass.

4. viVi100SharkfinHUT.ut

   Purpose: Test all VI APIs which need sharkfin jig to be installed on Diamondx VI100
   Owner:   Abby Cheng
   Created: 07/06/2024

   History:
   Date:      Name     Description of change
   ================================================
   07/06/2024 acheng   Created and added TEST(TestKelvin)

   Supported Tester: Phoenix
   Supported Tester Models: DxV
   Required HW: 1 VI100 on any slot.
                SDU on slot 1
   Required Load Board Name: Shark Fin Jig; Part Number #956-1856

   Additional Supported Tester Models: DMDx
   Required HW: 1 VI100 on any slot.
                SDU on slot 0 as VI100 in cage1; SDU on slot 32 as VI100 in cage2;
   Required Load Board Name: Shark Fin Jig; Part Number #956-1856

   Tests and the API's tested are briefly described below,
   More information can be found in SharePoint Group, Proj NG-VI, Documents > General > Phase 4 - Design-Verify > SW > NGVI_VI100_vi_hut_test_plan.docx

   API's Tested:
     Miscellaneous
       VI.TestKelvin

   Tests for Regression Testing:
     InitializeAdapterBoard
        Identify VI100 boards on the testhead crate and initialize the adapterboard which will be used in the reset of the tests.
        Display Loadboard information. It also performs some environment settings for all other tests, such as ACT_SETTLE and CAL_BYPASS settings.
        PowerOn the skarkfin.
        This must be first test and cannot be bypassed.
     InstrumentBoardInfo
        Display and validate VI100 boards' FPGA revisions including CPin and VIC which should be at least the minimum revision required to run this HUT.
     TestKelvin
        Test kelvin connection with multiple senarios and validate the measure results.
     LastTest
        reset ACT_SETTLE and poweroff the sharkfin.
        This must be the last test and cannot be bypassed.

   Instructions: run viVi100SharkfinHUT.ut on tester
     There should be no error messages. All tests must pass.
