/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "UTLProperty.h"

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Definitions shared between generic and physical CPMU drivers. 
    @ingroup Drivers */

/// Generic CPMU driver name
const char *const CPMU_NAME = "cpmu";

namespace UTL {

/// CPMU driver property IDs.
/** For backward compatability add new enums to the end of the list. */
enum CPMU_PR
{
    CPMU_PR_INVALID = -1,
        
    // Structure Properties
    // Measure 
    CPMU_PR_MEASURE_SETUP,
    CPMU_PR_FORCE_SETUP,
    
    CPMU_PR_FORCE_TYPE_PM1D,
    CPMU_PR_VFORCE_PM1D,
    CPMU_PR_IFORCE_PM1D,
    CPMU_PR_VRANGE_PM1D,
    CPMU_PR_IRANGE_PM1D,
    CPMU_PR_VCLAMP_MIN_PM1D,
    CPMU_PR_VCLAMP_MAX_PM1D,
    CPMU_PR_ICLAMP_MIN_PM1D,
    CPMU_PR_ICLAMP_MAX_PM1D,
    CPMU_PR_GATE_STATE_PM1D,
        
    CPMU_PR_CONNECT_STATE_PM1D,       
    CPMU_PR_SWITCH_MODE_PM1D,
        
    CPMU_PR_MEASURE_INITIALIZE_PM1D,
    CPMU_PR_CLEAR_MEASUREMENTS_PM1D,
    CPMU_PR_MEASURE_TYPE_PM1D,
    CPMU_PR_MEASURE_MODE_PM1D,
    CPMU_PR_MEASURE_DELAY_PM1D,
    CPMU_PR_MEASURE_METHOD_S,
    CPMU_PR_INVALID_MEASURE_VALUE_PM1D,

    CPMU_PR_MEASURED_PM1D,
    CPMU_PR_MEASURED_PM2D,
    CPMU_PR_VMEASURED_RANGE_PM1D,
    CPMU_PR_IMEASURED_RANGE_PM1D,
    CPMU_PR_MEASURED_SAMPLES_PM1D,
    CPMU_PR_MEASURED_V_AVERAGE_PM1D,
    CPMU_PR_MEASURED_I_AVERAGE_PM1D,
    CPMU_PR_MEASURED_V_SAMPLE_PM2D,
    CPMU_PR_MEASURED_I_SAMPLE_PM2D,

    CPMU_PR_INITIALIZE,

    CPMU_PR_DEBUG_TRACE_S,
    CPMU_PR_DEBUG_TRACE_M1D
};

/// Task list for the UTL_CPMU_MEASURE_SETUP_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_CPMU_MEASURE_SETUP_TASK
    {
    /// Task for the StartMeasure statement
    UTL_CPMU_MEASURE_START_TASK,

    /// Task for the StartMeasure statement without clamps
    UTL_CPMU_MEASURE_START_WITHOUT_CLAMPS_TASK,

    /// Task for the atomic StartMeasure statement
    UTL_CPMU_ATOMIC_MEASURE_START_TASK,

    /// Task for the StartMeasureDiff statement
    UTL_CPMU_MEASURE_START_DIFF_TASK,

    /// Task for the atomic StartMeasureDiff statement
    UTL_CPMU_ATOMIC_MEASURE_START_DIFF_TASK,

    /// Task for setting the measure method (parallel/serial)
    UTL_CPMU_MEASURE_METHOD_TASK,
    
    /// Task for setting the measure voltage range
    UTL_CPMU_MEASURE_VRANGE_TASK,

    /// Task for setting the measure current range
    UTL_CPMU_MEASURE_IRANGE_TASK,

    /// Task for setting the number of measure samples
    UTL_CPMU_MEASURE_SAMPLES_TASK,

    /// Task for setting the intersample delay
    UTL_CPMU_MEASURE_DELAY_TASK,
    
    /// Task for the MeasureVAverage statement
    UTL_CPMU_MEASURE_VAVERAGE_TASK,

    /// Task for the MeasureVSamples statement
    UTL_CPMU_MEASURE_VSAMPLES_TASK,

    /// Task for the MeasureVdiffAverage statement
    UTL_CPMU_MEASURE_VDIFF_AVERAGE_TASK,

    /// Task for the MeasureVdiffSamples statement
    UTL_CPMU_MEASURE_VDIFF_SAMPLES_TASK,

    /// Task for the MeasureIAverage statement
    UTL_CPMU_MEASURE_IAVERAGE_TASK,

    /// Task for the MeasureISamples statement
    UTL_CPMU_MEASURE_ISAMPLES_TASK,

    /// Task for setting the measure filter
    UTL_CPMU_MEASURE_FILTER_TASK,

    /// Task for the InitializeMeasure statemnt
    UTL_CPMU_MEASURE_INITIALIZE_TASK,

    UTL_CPMU_MEASURE_NUM
    };


/// A structure for passing to the CPMU_PR_MEASURE_SETUP property.
struct UTL_CPMU_MEASURE_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_CPMU_MEASURE_SETUP_TASK Task;
    
    /// Force/measure type (FVMI, FIMV, etc.)
    const VIForceMeasureTypeS& ForceMeasureType; 
    
    /// Measure method (parallel/serial)
    const MeasureMethodS& MeasureMethod;
    
    /// Force value
    const FloatM1D& ForceValue;
    
    /// Clamp max value
    const FloatM1D& ClampMaxValue;
    
    /// Clamp min value
    const FloatM1D& ClampMinValue;
    
    /// Connect sequence (make before break, break before make)
    const VIConnectSequenceS& ConnectSequence;
    
    /// Settling delay
    const FloatS& SettlingDelay;
    
    /// Measure range
    const FloatM1D& MeasureRange;
    
    /// Measure mode (samples or average)
    const VIMeasureModeS& MeasureMode;
    
    /// Number of measurement samples
    const UnsignedM1D& Samples;
    
    /// Intersample delay
    const FloatM1D& MeasureDelay;	

    /// Constructor for UTL_CPMU_MEASURE_RANGE_TASK 
    UTL_CPMU_MEASURE_SETUP_STRUCT (UTL_CPMU_MEASURE_SETUP_TASK task, const FloatM1D& measureRange):
        Task(task), ForceMeasureType(UTL_VOID), MeasureMethod(UTL_VOID), ForceValue(UTL_VOID),
        ClampMaxValue(UTL_VOID), ClampMinValue(UTL_VOID), ConnectSequence(UTL_VOID),
        SettlingDelay(UTL_VOID), MeasureRange(measureRange), MeasureMode(UTL_VOID),
        Samples(UTL_VOID),MeasureDelay(UTL_VOID){}

    /// Constructor for UTL_CPMU_MEASURE_SAMPLES_TASK
    UTL_CPMU_MEASURE_SETUP_STRUCT (UTL_CPMU_MEASURE_SETUP_TASK task, const UnsignedM1D& samples):
        Task(task), ForceMeasureType(UTL_VOID), MeasureMethod(UTL_VOID), ForceValue(UTL_VOID),
        ClampMaxValue(UTL_VOID), ClampMinValue(UTL_VOID), ConnectSequence(UTL_VOID),
        SettlingDelay(UTL_VOID), MeasureRange(UTL_VOID), MeasureMode(UTL_VOID),
        Samples(samples),MeasureDelay(UTL_VOID){}

    /// Constructor for UTL_CPMU_MEASURE_INITIALIZE_TASK
    UTL_CPMU_MEASURE_SETUP_STRUCT (UTL_CPMU_MEASURE_SETUP_TASK task,
                                   const MeasureMethodS& measureMethod,
                                   const FloatM1D& measureRange,
                                   const UnsignedM1D& samples,
                                   const FloatM1D& measureDelay):
        Task(task), ForceMeasureType(UTL_VOID), MeasureMethod(measureMethod), ForceValue(UTL_VOID),
        ClampMaxValue(UTL_VOID), ClampMinValue(UTL_VOID), ConnectSequence(UTL_VOID),
        SettlingDelay(UTL_VOID), MeasureRange(measureRange), MeasureMode(UTL_VOID),
        Samples(samples),MeasureDelay(measureDelay){}

    /// Constructor for UTL_CPMU_MEASURE_VAVERAGE_TASK, UTL_CPMU_MEASURE_VSAMPLES_TASK, UTL_CPMU_MEASURE_IAVERAGE_TASK, UTL_CPMU_MEASURE_ISAMPLES_TASK    
    UTL_CPMU_MEASURE_SETUP_STRUCT (UTL_CPMU_MEASURE_SETUP_TASK task):
        Task(task), ForceMeasureType(UTL_VOID), MeasureMethod(UTL_VOID), ForceValue(UTL_VOID),
        ClampMaxValue(UTL_VOID), ClampMinValue(UTL_VOID), ConnectSequence(UTL_VOID),
        SettlingDelay(UTL_VOID), MeasureRange(UTL_VOID), MeasureMode(UTL_VOID),
        Samples(UTL_VOID), MeasureDelay(UTL_VOID){}
        
    /// Constructor for UTL_CPMU_MEASURE_START_TASK 
    UTL_CPMU_MEASURE_SETUP_STRUCT (UTL_CPMU_MEASURE_SETUP_TASK task,
                                   const VIForceMeasureTypeS& forceMeasureType, 
                                   const MeasureMethodS& measureMethod,
                                   const FloatM1D& forceValue,
                                   const FloatM1D& clampMaxValue,
                                   const FloatM1D& clampMinValue,
                                   const VIConnectSequenceS& connectSequence,
                                   const FloatS& settlingDelay,
                                   const FloatM1D& measureRange,
                                   const VIMeasureModeS& measureMode,
                                   const UnsignedM1D& samples,
                                   const FloatM1D& measureDelay):
        Task(task), ForceMeasureType(forceMeasureType), MeasureMethod(measureMethod),
        ForceValue(forceValue), ClampMaxValue(clampMaxValue), ClampMinValue(clampMinValue),
        ConnectSequence(connectSequence), SettlingDelay(settlingDelay),
        MeasureRange(measureRange), MeasureMode(measureMode),
        Samples(samples), MeasureDelay(measureDelay){}

};




/// Task list for the UTL_CPMU_FORCE_SETUP_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_CPMU_FORCE_SETUP_TASK
{
    /// Force voltage
    UTL_CPMU_FORCEV_TASK,

    /// Force current
    UTL_CPMU_FORCEI_TASK,

    /// Force voltage with range
    UTL_CPMU_FORCEV_RANGE_TASK,

    /// Force current with range
    UTL_CPMU_FORCEI_RANGE_TASK,

    /// Set voltage clamps
    UTL_CPMU_SET_VCLAMPS_TASK,

    /// Set current clamps
    UTL_CPMU_SET_ICLAMPS_TASK,

    /// Task for forcing voltage with the composite VI.Force statement 
    UTL_CPMU_FORCEV_SETUP_TASK,

    /// Task for forcing current with the composite VI.Force statement 
    UTL_CPMU_FORCEI_SETUP_TASK,    

    /// Task for forcing voltage and measure range with the composite VI.Force statement 
    UTL_CPMU_FORCEV_MEAS_SETUP_TASK,

    /// Task for forcing current and measure range with the composite VI.Force statement 
    UTL_CPMU_FORCEI_MEAS_SETUP_TASK    
};

/// A structure for passing to the CPMU_PR_FORCE_SETUP property.
struct UTL_CPMU_FORCE_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_CPMU_FORCE_SETUP_TASK Task;

    /// Force value
    const FloatM1D& Force; 

    /// Force range
    const FloatM1D& Range; 
    
    /// Clamp max value
    const FloatM1D& ClampMax;
    
    /// Clamp min value
    const FloatM1D& ClampMin;
    
    /// Measure range
    const FloatM1D& MeasRange; 
    
    /// A returned flag indicating if the clamps have been programmed
    BoolM1D& ReturnClampsProgrammed;

    /// Constructor for full force instruction
    UTL_CPMU_FORCE_SETUP_STRUCT (UTL_CPMU_FORCE_SETUP_TASK task, const FloatM1D& force, const FloatM1D& range,
                                 const FloatM1D& clampMax, const FloatM1D& clampMin, const FloatM1D& meas_range,
                                 BoolM1D& returnClampsProgrammed):
        Task (task),  Force(force), Range(range), ClampMax (clampMax), ClampMin (clampMin), MeasRange(meas_range),
        ReturnClampsProgrammed(returnClampsProgrammed){}

    /// Constructor for forcing with two clamps
    UTL_CPMU_FORCE_SETUP_STRUCT (UTL_CPMU_FORCE_SETUP_TASK task, const FloatM1D& force, const FloatM1D& range,
                                 const FloatM1D& clampMax, const FloatM1D& clampMin, BoolM1D& returnClampsProgrammed):
        Task (task),  Force(force), Range(range), ClampMax (clampMax), ClampMin (clampMin), MeasRange(UTL_VOID),
        ReturnClampsProgrammed(returnClampsProgrammed){}

    /// Constructor for forcing with range
    UTL_CPMU_FORCE_SETUP_STRUCT (UTL_CPMU_FORCE_SETUP_TASK task, const FloatM1D& force, const FloatM1D& range):
        Task (task),  Force(force), Range(range), ClampMax (UTL_VOID), ClampMin (UTL_VOID), MeasRange(UTL_VOID),
        ReturnClampsProgrammed(UTL_VOID){}
    
    /// Constructor for forcing without a range
    UTL_CPMU_FORCE_SETUP_STRUCT (UTL_CPMU_FORCE_SETUP_TASK task, const FloatM1D& force):
        Task (task),  Force(force), Range(UTL_VOID), ClampMax (UTL_VOID), ClampMin (UTL_VOID), MeasRange(UTL_VOID),
        ReturnClampsProgrammed(UTL_VOID){}
    
    /// Constructor for clamps only
    UTL_CPMU_FORCE_SETUP_STRUCT (UTL_CPMU_FORCE_SETUP_TASK task, const FloatM1D& clampMax, const FloatM1D& clampMin,
                                 BoolM1D& returnClampsProgrammed):
        Task (task),  Force(UTL_VOID), Range(UTL_VOID), ClampMax (clampMax), ClampMin (clampMin), MeasRange(UTL_VOID),
        ReturnClampsProgrammed(returnClampsProgrammed){}
};

}
