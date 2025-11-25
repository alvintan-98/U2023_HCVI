///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2021 by Cohu Inc, Milpitas, California.                  //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    Cohu reserves all rights, title and interest with respect          //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module: VI100_DCV_Lib.cpp
//
// Description: VI100 code for OnLibraryLoad and OnLibraryUnload
//
// History:
//          04/20/2021 Wayne Wang Rev 1Created
//
///////////////////////////////////////////////////////////////////////////

#include "check/VI100_GateTest.h"
#include "check/VI100_RegisterTest.h"
#include "check/VI100_RailTest.h"
#include "check/VI100_PowerMonitor.h"
#include "check/VI100_MemoryBIST.h"
#include "check/VI100_MemoryTest.h"
#include "check/VI100_HVAuthzdAndLBPresent.h"
#include "check/VI100_EventBus.h"
#include "check/VI100_TemperatureMonitor.h"
#include "check/VI100_TransientDetect.h"
#include "check/VI100_BusAccess.h"
#include "check/VI100_InternalSwitchChk.h"
#include "check/VI100_Noise.h"
#include "check/VI100_Bandwidth.h"
#include "check/VI100_AmmeterCompensation.h"
#include "check/VI100_DUTIOTest.h"
#include "check/VI100_LeakageTest.h"
#include "check/VI100_AlarmTest.h"
#include "check/VI100_VoltmeterModeChk.h"
#include "check/VI100_ForceVoltageMeasureCurrent.h"
#include "check/VI100_Slewrate.h"
#include "check/VI100_GangingChk.h"
#include "check/VI100_MeasureVoltage.h"
#include "check/VI100_RelayCount.h"
#include "check/VI100_VoltageStabilityTest.h"
#include "check/VI100_DifferentialMeasureVoltageNoise.h"

#include "common/VI100_CalfileTask.h"
#include "common/VI100_ResistorCal.h"
#include "common/VI100_ForceVoltageCal.h"
#include "common/VI100_ForceVoltageMeasureVoltage.h"
#include "common/VI100_MeasureCurrentCmrr.h"
#include "common/VI100_VoltageClamp.h"
#include "common/VI100_HVAuthzd.h"
#include "common/VI100_CurrentClamps.h"
#include "common/VI100_DifferentialMeasureVoltage.h"
#include "common/VI100_DifferentialMeasureVoltageCmrr.h"
#include "common/VI100_DifferentialMeasureVoltageCmrr_Old.h"
#include "common/VI100_ForceCurrentMeasureCurrent.h"
#include "common/VI100_ForceCurrentMeasureCurrent_DMM.h"
#include "common/VI100_ForceCurrentCmrr.h"
#include "common/VI100_CommonModeTests.h"
#include "common/VI100_Rail.h"
#include "common/VI100_Cleanup.h"
#include "common/VI100_LBPresent.h"

#include "cal/VI100_VoltageClampCal.h"
#include "cal/VI100_CurrentClampsCal.h"

#include "verify/VI100_GangingVrf.h"
#include "verify/VI100_CurrentClampCmrr.h"
#include "verify/VI100_IVChannelCornerTest.h"
#include "verify/VI100_DifferentialMeasureVoltageStackVoltage.h"
#include "verify/VI100_DifferentialMeasureVoltageSimultaneous.h"
#include "verify/VI100_LowSenseQualityScreen.h"
#include "verify/VI100_Leakage.h"
#include "verify/VI100_ForceVoltageMeasureCurrentVrf.h"

#include "edvt/VI100_ForceVoltageRangingAndFullScaleLevel.h"
#include "edvt/VI100_MeasureVoltageRangingAndFullScaleLevel.h"
#include "edvt/VI100_ForceCurrentMeasureCurrentRangingAndFullScaleLevel.h"
#include "edvt/VI100_MeasureCurrentRangingAndFullScaleLevel.h"
#include "edvt/VI100_DifferentialMeasureVoltageRanging.h"
#include "edvt/VI100_ForceVoltageCurrentClampRange.h"
#include "edvt/VI100_ForceCurrentVoltageClampRange.h"
#include "edvt/VI100_ProgrammableRailBringUp.h"
#include "edvt/VI100_ProgrammableRailLinearity.h"
#include "edvt/VI100_ProgrammableRailVoltageNoiseVerifyAtNoLoad.h"
#include "edvt/VI100_ProgrammableRailVoltageStepTransientAtNoLoad.h"
#include "edvt/VI100_ProgrammableRailVoltageNoiseVerifyAtLoad.h"
#include "edvt/VI100_ProgrammableRailLoadTransientVerifyAtLoad.h"
#include "edvt/VI100_ProgrammableRailAccuracyVerifyAtLoad.h"
#include "edvt/VI100_AmmeterLeakage.h"
#include "edvt/VI100_AmmeterDielectricAbsorption.h"
#include "edvt/VI100_PA164VoltageStabilitySweep.h"
#include "edvt/VI100_ForceDacWaveformPerformance.h"
#include "edvt/sharkfin/VI100_ForceVoltageBandwidthandSettlingTime.h"
#include "edvt/sharkfin/VI100_ForceVoltageTransients.h"
#include "edvt/sharkfin/VI100_ForceVoltageCapacitiveLoadSettlingTime.h"
#include "edvt/sharkfin/VI100_ForceVoltageBandwidthTransients.h"
#include "edvt/sharkfin/VI100_ForceCurrentSettlingTime.h"
#include "edvt/sharkfin/VI100_ForceCurrentTransients.h"
#include "edvt/sharkfin/VI100_MeasureVoltageBandwidthandSettlingTime.h"
#include "edvt/sharkfin/VI100_MeasureCurrentBandwidthandSettlingTime.h"
#include "edvt/sharkfin/VI100_ForceCurrentAccuracy.h"
#include "edvt/sharkfin/VI100_ForceCurrentGangingAccuracy.h"
#include "edvt/sharkfin/VI100_ForceVoltageGangingAccuracy.h"
#include "edvt/sharkfin/VI100_ForceVoltageShortCircuitTest.h"
#include "edvt/sharkfin/VI100_KelvinCircuitTest.h"
#include "edvt/sharkfin/VI100_KelvinCircuitTestWithResistiveLoad.h"
#include "edvt/sharkfin/VI100_KelvinCircuitTestWithCapacitiveLoad.h"
#include "edvt/sharkfin/VI100_KelvinCircuitTestWithResistiveLoadAnd100uAFI.h"
#include "edvt/sharkfin/VI100_ResistorMeasurements.h"
#include "edvt/sharkfin/VI100_InputImpedanceVoltageModeAndInputBiasCurrent.h"
#include "edvt/sharkfin/VI100_MeasureOverRangeRecovery.h"
#include "edvt/sharkfin/VI100_ModeSwitchingTransients.h"
#include "edvt/sharkfin/VI100_PA164VoltageStabilityPhaseMargin.h"
#include "edvt/sharkfin/VI100_ForceVoltageShortCircuitClampTest.h"
#include "edvt/sharkfin/VI100_PulsedForceCurrentWithResistiveLoad.h"
#include "edvt/sharkfin/VI100_GuardTraceRisingTime.h"
#include "edvt/sharkfin/VI100_Tmu.h"
#include "edvt/proto/VI100_FullPowerTest.h"
#include "edvt/proto/VI100_FullCurrentAccuracyTest.h"
#include "edvt/dutio/VI100_LowForceToLowSenseFaultVoltage.h"
#include "edvt/dutio/VI100_AbsoluteMaxRatingsHFtoHS.h"
#include "edvt/dutio/VI100_VoltageBetweenHFtoHS.h"
#include "edvt/dutio/VI100_VoltageBetweenLFtoLS.h"
#include "edvt/dutio/VI100_HighForcePathResistance.h"
// ---------------------------------------------------------------------------

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is
// called from the Dispatcher, when the library is opened.
bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{

    // ======================================
    // Checker tasks
    // ======================================

    taskFactory.Register<VI100_HVAuthzdEnable>                    ("VI100_HVAuthzdEnable");
    taskFactory.Register<VI100_HVAuthzdAndLBPresent>              ("VI100_HVAuthzdAndLBPresent");
    taskFactory.Register<VI100_GateTest>                          ("VI100_GateTest");
    taskFactory.Register<VI100_ResistorCal>                       ("VI100_ResistorChk");
    taskFactory.Register<VI100_RailTest>                          ("VI100_RailTest");
    taskFactory.Register<VI100_RegisterTest>                      ("VI100_RegisterTest");
    taskFactory.Register<VI100_PowerMonitor>                      ("VI100_PowerMonitor");
    taskFactory.Register<VI100_DdrBistTest>                       ("VI100_DdrBistTest");
    taskFactory.Register<VI100_DdrMemoryTest>                     ("VI100_DdrMemoryTest");
    taskFactory.Register<VI100_EventBus>                          ("VI100_EventBus");
    taskFactory.Register<VI100_HVAuthzdDisable>                   ("VI100_HVAuthzdDisable");
    taskFactory.Register<VI100_TemperatureMonitor>                ("VI100_TemperatureMonitor");
    taskFactory.Register<VI100_CurrentClamps>                     ("VI100_CurrentClamps");
    taskFactory.Register<VI100_TransientDetect>                   ("VI100_TransientDetect");
    taskFactory.Register<VI100_BusAccess>                         ("VI100_BusAccess");
    taskFactory.Register<VI100_IVChannelCornerTest>               ("VI100_IVChannelCornerTest");
    taskFactory.Register<VI100_InternalSwitchChk>                 ("VI100_InternalSwitchChk");
    taskFactory.Register<VI100_Noise>                             ("VI100_Noise");
    taskFactory.Register<VI100_Bandwidth>                         ("VI100_Bandwidth");
    taskFactory.Register<VI100_AmmeterCompensation>               ("VI100_AmmeterCompensation");
    taskFactory.Register<VI100_DUTIOTest>                         ("VI100_DUTIOTest");
    taskFactory.Register<VI100_LeakageTest>                       ("VI100_LeakageTest");
    taskFactory.Register<VI100_AlarmTest>                         ("VI100_AlarmTest");
    taskFactory.Register<VI100_VoltmeterModeChk>                  ("VI100_VoltmeterModeChk");
    taskFactory.Register<VI100_ForceVoltageMeasureCurrent>        ("VI100_ForceVoltageMeasureCurrent");
    taskFactory.Register<VI100_Slewrate>                          ("VI100_Slewrate");
    taskFactory.Register<VI100_MeasureVoltage>                    ("VI100_MeasureVoltage");
    taskFactory.Register<VI100_LBPresentBypass>                   ("VI100_LBPresentBypass");
    taskFactory.Register<VI100_LBPresentReset>                    ("VI100_LBPresentReset");
    taskFactory.Register<VI100_RelayCount>                        ("VI100_RelayCount");
    taskFactory.Register<VI100_VoltageStabilityTest>              ("VI100_VoltageStabilityTest");
    taskFactory.Register<VI100_DifferentialMeasureVoltageNoise>   ("VI100_DifferentialMeasureVoltageNoise");

    // ======================================
    // EDVT Checker tasks
    // ======================================
    
    taskFactory.Register<VI100_ForceVoltageRangingAndFullScaleLevel>   ("VI100_ForceVoltageRangingAndFullScaleLevel");
    taskFactory.Register<VI100_MeasureVoltageRangingAndFullScaleLevel> ("VI100_MeasureVoltageRangingAndFullScaleLevel");
    taskFactory.Register<VI100_ForceCurrentMeasureCurrentRangingAndFullScaleLevel> ("VI100_ForceCurrentMeasureCurrentRangingAndFullScaleLevel");
    taskFactory.Register<VI100_MeasureCurrentRangingAndFullScaleLevel> ("VI100_MeasureCurrentRangingAndFullScaleLevel");
    taskFactory.Register<VI100_DifferentialMeasureVoltageRanging>      ("VI100_DifferentialMeasureVoltageRanging");
    taskFactory.Register<VI100_ForceVoltageCurrentClampRange>          ("VI100_ForceVoltageCurrentClampRange");
    taskFactory.Register<VI100_ForceCurrentVoltageClampRange>          ("VI100_ForceCurrentVoltageClampRange");
    taskFactory.Register<VI100_ForceVoltageBandwidthandSettlingTime>   ("VI100_ForceVoltageBandwidthandSettlingTime");
    taskFactory.Register<VI100_ForceVoltageTransients>                 ("VI100_ForceVoltageTransients");
    taskFactory.Register<VI100_ForceVoltageCapacitiveLoadSettlingTime> ("VI100_ForceVoltageCapacitiveLoadSettlingTime");
    taskFactory.Register<VI100_ForceVoltageBandwidthTransients>        ("VI100_ForceVoltageBandwidthTransients");
    taskFactory.Register<VI100_ForceCurrentSettlingTime>               ("VI100_ForceCurrentSettlingTime");
    taskFactory.Register<VI100_ForceCurrentTransients>                 ("VI100_ForceCurrentTransients");
    taskFactory.Register<VI100_MeasureVoltageBandwidthandSettlingTime> ("VI100_MeasureVoltageBandwidthandSettlingTime");
    taskFactory.Register<VI100_MeasureCurrentBandwidthandSettlingTime> ("VI100_MeasureCurrentBandwidthandSettlingTime");
    taskFactory.Register<VI100_ForceCurrentAccuracy>                   ("VI100_ForceCurrentAccuracy");
    taskFactory.Register<VI100_ForceCurrentGangingAccuracy>            ("VI100_ForceCurrentGangingAccuracy");
    taskFactory.Register<VI100_ForceVoltageGangingAccuracy>            ("VI100_ForceVoltageGangingAccuracy");
    taskFactory.Register<VI100_ForceVoltageShortCircuitTest>           ("VI100_ForceVoltageShortCircuitTest");
    taskFactory.Register<VI100_KelvinCircuitTest>                      ("VI100_KelvinCircuitTest");
    taskFactory.Register<VI100_KelvinCircuitTestWithResistiveLoad>     ("VI100_KelvinCircuitTestWithResistiveLoad");
    taskFactory.Register<VI100_KelvinCircuitTestWithCapacitiveLoad>    ("VI100_KelvinCircuitTestWithCapacitiveLoad");
    taskFactory.Register<VI100_KelvinCircuitTestWithResistiveLoadAnd100uAFI>       ("VI100_KelvinCircuitTestWithResistiveLoadAnd100uAFI");
    taskFactory.Register<VI100_ResistorMeasurements>                   ("VI100_ResistorMeasurements");
    taskFactory.Register<VI100_InputImpedanceVoltageModeAndInputBiasCurrent>       ("VI100_InputImpedanceVoltageModeAndInputBiasCurrent");
    taskFactory.Register<VI100_FullPowerTest>                          ("VI100_FullPowerTest");
    taskFactory.Register<VI100_MeasureOverRangeRecovery>               ("VI100_MeasureOverRangeRecovery");
    taskFactory.Register<VI100_LowForceToLowSenseFaultVoltage>         ("VI100_LowForceToLowSenseFaultVoltage");
    taskFactory.Register<VI100_AbsoluteMaxRatingsHFtoHS>               ("VI100_AbsoluteMaxRatingsHFtoHS");
    taskFactory.Register<VI100_ProgrammableRailBringUp>                ("VI100_ProgrammableRailBringUp");
    taskFactory.Register<VI100_ProgrammableRailVoltageNoiseVerifyAtNoLoad>         ("VI100_ProgrammableRailVoltageNoiseVerifyAtNoLoad");
    taskFactory.Register<VI100_ProgrammableRailVoltageStepTransientAtNoLoad>       ("VI100_ProgrammableRailVoltageStepTransientAtNoLoad");
    taskFactory.Register<VI100_ProgrammableRailLinearity>              ("VI100_ProgrammableRailLinearity");
    taskFactory.Register<VI100_ProgrammableRailVoltageNoiseVerifyAtLoad>           ("VI100_ProgrammableRailVoltageNoiseVerifyAtLoad");
    taskFactory.Register<VI100_ProgrammableRailLoadTransientVerifyAtLoad>          ("VI100_ProgrammableRailLoadTransientVerifyAtLoad");
    taskFactory.Register<VI100_ProgrammableRailAccuracyVerifyAtLoad>               ("VI100_ProgrammableRailAccuracyVerifyAtLoad");
    taskFactory.Register<VI100_VoltageBetweenHFtoHS>                   ("VI100_VoltageBetweenHFtoHS");
    taskFactory.Register<VI100_VoltageBetweenLFtoLS>                   ("VI100_VoltageBetweenLFtoLS");
    taskFactory.Register<VI100_HighForcePathResistance>                ("VI100_HighForcePathResistance");
    taskFactory.Register<VI100_FullCurrentAccuracyTest>                ("VI100_FullCurrentAccuracyTest");
    taskFactory.Register<VI100_AmmeterLeakage>                         ("VI100_AmmeterLeakage");
    taskFactory.Register<VI100_AmmeterDielectricAbsorption>            ("VI100_AmmeterDielectricAbsorption");
    taskFactory.Register<VI100_ModeSwitchingTransients>                ("VI100_ModeSwitchingTransients");
    taskFactory.Register<VI100_PA164VoltageStabilitySweep>             ("VI100_PA164VoltageStabilitySweep");
    taskFactory.Register<VI100_PA164VoltageStabilityPhaseMargin>       ("VI100_PA164VoltageStabilityPhaseMargin");
    taskFactory.Register<VI100_ForceVoltageShortCircuitClampTest>      ("VI100_ForceVoltageShortCircuitClampTest");
    taskFactory.Register<VI100_ForceDacWaveformPerformance>            ("VI100_ForceDacWaveformPerformance");
    taskFactory.Register<VI100_PulsedForceCurrentWithResistiveLoad>    ("VI100_PulsedForceCurrentWithResistiveLoad");
    taskFactory.Register<VI100_GuardTraceRisingTime>                   ("VI100_GuardTraceRisingTime");
    taskFactory.Register<VI100_Tmu>                                    ("VI100_Tmu");
    
    // ======================================
    // Cal tasks
    // ======================================
    
    taskFactory.Register<VI100_ResistorCal>                       ("VI100_ResistorCal");
    taskFactory.Register<VI100_LoadCal>                           ("VI100_LoadCal");
    taskFactory.Register<VI100_LoadDefaultCal>                    ("VI100_LoadDefaultCal");
    taskFactory.Register<VI100_SaveCal>                           ("VI100_SaveCal");
    taskFactory.Register<VI100_ForceVoltageCal>                   ("VI100_ForceVoltageCal");
    taskFactory.Register<VI100_DifferentialMeasureVoltage>        ("VI100_DifferentialMeasureVoltage");
    taskFactory.Register<VI100_DifferentialMeasureVoltageCmrr>    ("VI100_DifferentialMeasureVoltageCmrr");
    taskFactory.Register<VI100_DifferentialMeasureVoltageCmrr_Old>("VI100_DifferentialMeasureVoltageCmrr_Old");
    taskFactory.Register<VI100_ForceCurrentMeasureCurrent>        ("VI100_ForceCurrentMeasureCurrent");
    taskFactory.Register<VI100_VoltageClampCal>                   ("VI100_VoltageClampCal");
    taskFactory.Register<VI100_CurrentClampsCal>                  ("VI100_CurrentClampsCal");
    taskFactory.Register<VI100_Cleanup>                           ("VI100_Cleanup");
    taskFactory.Register<VI100_ForceCurrentMeasureCurrent_DMM>    ("VI100_ForceCurrentMeasureCurrent_DMM");
    taskFactory.Register<VI100_ForceVoltageMeasureVoltage>        ("VI100_ForceVoltageMeasureVoltage");
    taskFactory.Register<VI100_MeasureCurrentCmrr>                ("VI100_MeasureCurrentCmrr");
    taskFactory.Register<VI100_ForceCurrentCmrr>                  ("VI100_ForceCurrentCmrr");
    taskFactory.Register<VI100_Rail>                              ("VI100_Rail");
    
    // ======================================
    // Verify tasks
    // ======================================

    taskFactory.Register<VI100_VoltageClamp>                      ("VI100_VoltageClamp");
    taskFactory.Register<VI100_GangingTest>                       ("VI100_GangingTest");
    taskFactory.Register<VI100_GangingVrf>                        ("VI100_GangingVrf");
    taskFactory.Register<VI100_CurrentClampCmrr>                  ("VI100_CurrentClampCmrr");
    taskFactory.Register<VI100_DifferentialMeasureVoltageStackVoltage>        ("VI100_DifferentialMeasureVoltageStackVoltage");
    taskFactory.Register<VI100_DifferentialMeasureVoltageSimultaneous>        ("VI100_DifferentialMeasureVoltageSimultaneous");
    taskFactory.Register<VI100_MICmrrEngr>                  ("VI100_MICmrrEngr");
    taskFactory.Register<VI100_FICmrrEngr>                  ("VI100_FICmrrEngr");
    taskFactory.Register<VI100_LowSenseQualityScreen>       ("VI100_LowSenseQualityScreen");
    taskFactory.Register<VI100_Leakage>                     ("VI100_Leakage");
    taskFactory.Register<VI100_ForceVoltageMeasureCurrentVrf>     ("VI100_ForceVoltageMeasureCurrentVrf");

    return true;
}

// ---------------------------------------------------------------------------

// OnLibraryUnload is optional.
bool OnLibraryUnload()
{
    return true;
}

// ---------------------------------------------------------------------------

