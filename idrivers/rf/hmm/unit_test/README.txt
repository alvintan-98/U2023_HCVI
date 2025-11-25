List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. HmmHUT.ut

   Purpose: Test all RF APIs on X-Series HMM
   Owner:   Raya Young
   Created: 06/03/2020

   History:
   Date:    Name     Description of change
   ================================================
   06/03/20 ryoung   Created
   08/02/21 azunino  Revised - HMM changed from being used at >=8.0GHz to >=8.5GHz, and added 2nd harmonic test to test the change.

   Supported Tester: X-Series
   Required HW:      HMM, DIGHB, (RF32[1..32] or RedDragon)

   Required Load Board: HMM AUTOCAL LOADBOARD (PART # 979-1629-10)

   Test Plan: http://pdeng.ltx.com/projects/UPA/Phase_3_-_Design/Software_unit_test_test_plan/HmmHUT_TestPlan.docx

   APIs TESTED:
   ------------
   RF.OpenAutoCalLoadBoard(false)
   RF.CloseAutoCalLoadBoard(false)
   RF.SetAutoCalLoadBoardExternalSourceOff()
   RF.SetAutoCalLoadBoardExternalSourceOn()
   RF.SetAutoCalLoadBoardExternalSource ()
   RF.ReadAutoCalLoadBoardFactors()

   RF.DefineSetup(..., RF_MEASURE)
   RF.DefineSetup(..., RF_MEASURE_EXTENDED)
   RF.DeleteSetup()
   RF.ResolveSetup()

   RF.SetDigitizer()

   RF.GetMeasureBin()
   RF.GetMeasureIFGain()
   RF.GetMeasureRFGain()
   RF.GetMeasureSamples()

   RF.Prepare()

   RF.ReadCalFactorsRF()
   RF.ReadCalFactorsIF()

   RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ...)
   RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_RAW, ...)
   RF.ReadFrequencyDomain(msr, RF_LOG_DBC, RF_DATA_CALIBRATED, ...)
   RF.ReadFrequencyDomain(msr, RF_LOG_DBC, RF_DATA_RAW, ...)
   RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, ...)
   RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, ...)
   RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, ...)
   RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_RAW, ...)
   RF.ReadEnvelopePower()
   RF.ReadPower()
   RF.ReadPowerUser()
   RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, ...)
   RF.ReadTimeDomain(msr, RF_DATA_RAW, ...)

   RF.SetMeasureHarmonic()
   RF.SetMeasure()
   RF.SetMeasureUser()
   RF.SetMeasureEnvelopePower()

   RF.StartMeasure()



   Instructions: run HmmHUT.ut on tester
     There should be no error messages. All tests must pass.

   Debug support:
     'setenv HMM_HUT_DEBUG' or operator variable "ShowDebugInfo=TRUE" enables output of basic debug messages

   Verbose levels:
     Use the operator variable 'Verbose' to control the level of detail that the dataviewer outputs.

   Tolerance:
     If 'ToleranceOverride' is set to TRUE:
       results within a band of +/- Tolerance are considered a Pass
     Otherwise Tolerance is determined according to the platform type.
       Currently the Tolerance on WDSP-based systems is 1 and the tolerance on DIGHB-based systems is 5
     The Tolerance in use will be displayed at the top of the dataviewer.

   Level    Information
   ======================================
     1      Test headers
     2      Sub-test headers
     3      Sub-sub-test headers
     4      Additional debug information
