// ***************************************************************************** 
// UTLViSupport.cpp- implements the constructors for VI_FORCEV and I.
//  Created by Adel Sawaya - Jan 16, 2015
//// ***************************************************************************** 
#include <dev/UTLDigitalSupport.h>
#include <dev/UTLViSupport.h>
#include "ExternalVarSupport.h"

using namespace UTL;

/// Constructor for UTL_VI_FORCEV_TASK and UTL_VI_FORCEV_WITH_RANGE_TASK
UTL_VI_FORCEV_SETUP_STRUCT::
UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_SETUP_TASK task,
                            const FloatM1D& vforce, const FloatM1D& vrange,
                            bool isCalledFromMclExecutive ):
  Task (task), Vforce (vforce), Vrange (vrange), Iclampmax (UTL_VOID),
  Iclampmin (UTL_VOID), Imeasrange (UTL_VOID),
  IsCalledFromMclExecutive (isCalledFromMclExecutive)
{ /* Intentionally left blank */ }

/// Constructor for UTL_VI_FORCEV_WITH_CLAMPS_TASK and UTL_VI_SET_ICLAMPS_TASK
UTL_VI_FORCEV_SETUP_STRUCT::
UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_SETUP_TASK task,
                            const FloatM1D& vforce, const FloatM1D& vrange,
                            const FloatM1D& iclampmax, const FloatM1D& iclampmin,
                            bool isCalledFromMclExecutive ):
  Task (task), Vforce (vforce), Vrange (vrange), Iclampmax (iclampmax),
  Iclampmin (iclampmin), Imeasrange (UTL_VOID),
  IsCalledFromMclExecutive (isCalledFromMclExecutive)
{ /* Intentionally left blank */ }

/// Constructor for UTL_VI_FORCEV_WITH_CLAMPS_TASK and UTL_VI_SET_ICLAMPS_TASK
UTL_VI_FORCEV_SETUP_STRUCT::
UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_SETUP_TASK task,
                            const FloatM1D& vforce, const FloatM1D& vrange,
                            const FloatM1D& imeasrange,
                            const FloatM1D& iclampmax, const FloatM1D& iclampmin,
                            bool isCalledFromMclExecutive ):
  Task (task), Vforce (vforce), Vrange (vrange), Iclampmax (iclampmax),
  Iclampmin (iclampmin), Imeasrange (imeasrange),
  IsCalledFromMclExecutive (isCalledFromMclExecutive)
{ /* Intentionally left blank */ }

/// Constructor for UTL_VI_FORCEI_TASK and UTL_VI_FORCEI_WITH_RANGE_TASK  
UTL_VI_FORCEI_SETUP_STRUCT::
UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_SETUP_TASK task,
                            const FloatM1D& iforce,
                            const FloatM1D& irange,
                            bool isCalledFromMclExecutive ):
  Task (task),  Iforce(iforce), Irange(irange), Vclampmax (UTL_VOID),
  Vclampmin (UTL_VOID),
  IsCalledFromMclExecutive(isCalledFromMclExecutive)
{ /* Intentionally left blank */ }

/// Constructor for UTL_VI_FORCEI_WITH_CLAMPS_TASK and UTL_VI_SET_VCLAMPS_TASK
UTL_VI_FORCEI_SETUP_STRUCT::
UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_SETUP_TASK task,
                            const FloatM1D& iforce,
                            const FloatM1D& irange,
                            const FloatM1D& vclampmax,
                            const FloatM1D& vclampmin,
                            bool isCalledFromMclExecutive):
  Task (task), Iforce(iforce), Irange(irange), Vclampmax (vclampmax),
  Vclampmin (vclampmin),
  IsCalledFromMclExecutive(isCalledFromMclExecutive)
{ /* Intentionally left blank */ }

// ---------------------------------------------------------------------------

/// Constructor for UTL_VI_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK and UTL_VI_WAVEFORM_SETUP_READ_RANGE_TASK
UTL_VI_WAVEFORM_SETUP_READ_STRUCT::
UTL_VI_WAVEFORM_SETUP_READ_STRUCT (UTL_VI_WAVEFORM_SETUP_READ_TASK_ENUM task,
                                   const UTL_DSP_WAVEFORM* waveform,
                                   FloatM1D& sampleRate,
                                   FloatM1D& range) :
    Task(task), Waveform(waveform), SampleRate(sampleRate), Range(range)
{
    // Mark return parameters non-scalar for multi-thread to work properly in physical driver
    UTL_SV_Helpers::ClearScalarValue(SampleRate);
    UTL_SV_Helpers::ClearScalarValue(Range);
}

// ---------------------------------------------------------------------------

/// Constructor for UTL_VI_SLMS_RESULT - passing sequenced leakage measurement system result commands (VI_PR_READ_LEAKAGE_RESULT property).
UTL_VI_SLMS_RESULT::UTL_VI_SLMS_RESULT (VILeakageResultStruct &result) :
    Results(result)
{
    // Mark return parameters non-scalar for multi-thread to work properly in physical driver
    UTL_SV_Helpers::ClearScalarValue(Results.TestResult);
    UTL_SV_Helpers::ClearScalarValue(Results.LeakageCurrent);
    UTL_SV_Helpers::ClearScalarValue(Results.ForcedVoltage);
    UTL_SV_Helpers::ClearScalarValue(Results.LeakageTime);
    UTL_SV_Helpers::ClearScalarValue(Results.PeakCurrent);
    UTL_SV_Helpers::ClearScalarValue(Results.PeakCurrentVoltage);
    UTL_SV_Helpers::ClearScalarValue(Results.PeakCurrentTime);
}

// ---------------------------------------------------------------------------

/// Constructor for UTL_VI_READALARM_STRUCT - return alarms results (VI_PR_ALARM_STATUS property).
UTL_VI_READALARM_STRUCT::UTL_VI_READALARM_STRUCT (const IntS& alarmsToClear, IntM1D& alarms) :
    AlarmsToClear(alarmsToClear),
    Alarms(alarms)
{
    // Mark return parameters non-scalar for multi-thread to work properly in physical driver
    UTL_SV_Helpers::ClearScalarValue(Alarms);
}

// ---------------------------------------------------------------------------

UTL_VI_READ_WAVEFORM_MEASURE_STRUCT::UTL_VI_READ_WAVEFORM_MEASURE_STRUCT(UTL_VI_WAVEFORM_MEASURE_TASK task, FloatS& iDataSampleRate, FloatM2D& iWaveform) :
    Task(task), DataSampleRate(iDataSampleRate), Waveform(iWaveform)
{ 
    // Mark return parameters non-scalar for multi-thread to work properly in physical driver
    UTL_SV_Helpers::ClearScalarValue(Waveform);
}

// ---------------------------------------------------------------------------
UnsignedM1D UTL_VI_MANAGE_ALARM_STRUCT::DummyUnsignedM1D = UTL_VOID;
StringM1D UTL_VI_MANAGE_ALARM_STRUCT::DummyStringM1D = UTL_VOID;

// ---------------------------------------------------------------------------
