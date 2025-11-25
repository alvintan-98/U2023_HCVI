#pragma once
/*************************************************************************\
* (c) Copyright 2002-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Definitions shared between generic and physical VI drivers. 
    @ingroup Drivers */

#include "UTLProperty.h"
#include "dev/UnisonGDTSupport.h"
#include "dev/UTLCalibrationSupport.h"
#include "dev/UTLWaveformManager.h"

/// Generic DSP driver name
const   char  *const VI_NAME       =   "vi";

/// Generic VI GDT name
const   char  *const VI_GDT_NAME   =   "VI";

namespace UTL {

/// VI driver property IDs.
/** For backward compatability add new enums to the end of the list. */
enum VI_PR
{
	// I. Structure Properties       

	// 1. Config/Connect Section
	VI_PR_CONFIG_SETUP,
	//VI_PR_CONFIG_SETUP_HW,
	VI_PR_CONNECT_SETUP,
	VI_PR_CONNECT_SETUP_HW,
	VI_PR_TRIGGER_CONNECT,

	VI_PR_ABUS_CONNECT_QUERY,
	VI_PR_ABUS_CONNECT_SETUP,
	VI_PR_CONNECT_STATE_ABUS,

	// 2. Force Section:
	VI_PR_FORCEV_SETUP,
	VI_PR_FORCEV_SETUP_HW, //used by global_vi to do HW transactions on different instrument types in parallel
	VI_PR_FORCEI_SETUP,
	VI_PR_FORCEI_SETUP_HW,

	// 3. Measure Section:
	VI_PR_MEASURE_SETUP,
	VI_PR_MEASURE_SETUP_HW,

	// 4. Ripple Section:
	VI_PR_CONNECT_RIPPLE_SETUP,

	// 5. Compensation Section:
	VI_PR_BANDWIDTHV_SETUP,
	VI_PR_BANDWIDTH_FACTORS_SETUP,  //10+4

	// 6. Waveform Section:
	VI_PR_WAVEFORM_LOAD,
	VI_PR_WAVEFORM_PREPARE,
	VI_PR_WAVEFORM_START,
	VI_PR_WAVEFORM_DELETE,
	VI_PR_WAVEFORM_SETUP_READ,

	// 7. Misc Section:
	VI_PR_RAILSV_SETUP,

	// 8. Transient Detect Section:
	VI_PR_TRANSIENTDETECT_SETUP,

 	// II. Individual Properties for physical drivers

	// 1. Config Section:
	VI_PR_CONFIG_V,          //behave as VI_PR_CONFIG_V_MAX, see the comment of VI_PR_CONFIG_V_MIN below
	VI_PR_CONFIG_I,          //behave as VI_PR_CONFIG_I_MAX, see the comment of VI_PR_CONFIG_I_MIN below
	VI_PR_CONFIG_MODE,

	// 2. Connect Section:
	VI_PR_CONNECT_PATH,
	VI_PR_HS_CONNECT_MODE,  //20+4
	VI_PR_LS_CONNECT_MODE,
	VI_PR_MS_CONNECT,
	VI_PR_MS_CONNECT_MODE,
	VI_PR_GUARD_DISCONNECT_MODE,
	VI_PR_SWITCH_MODE,
	VI_PR_GATE_STATE,
	VI_PR_GATE_MODE,
	VI_PR_GATE_TIME,

	// 3. Trigger Section:
	VI_PR_MEASURE_TRIGGER_STATUS_START,
	VI_PR_MEASURE_TRIGGER_STATUS_STEP,
	VI_PR_MEASURE_TRIGGER_SYNCREF_START,  //30+4
	VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,
	VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START,
	VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP,
	VI_PR_MEASURE_TRIGGER_DELAY,
	VI_PR_SOURCE_TRIGGER_STATUS_START,
	VI_PR_SOURCE_TRIGGER_STATUS_STEP,
	VI_PR_SOURCE_TRIGGER_STATUS_GATE,
	VI_PR_SOURCE_TRIGGER_SYNCREF_START,
	VI_PR_SOURCE_TRIGGER_SYNCREF_STEP,
	VI_PR_SOURCE_TRIGGER_SYNCREF_GATE, 
	VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_START,  //40+4
	VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_STEP,
	VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_GATE,

	// 4. Force Section:
	VI_PR_VFORCE,
	VI_PR_VFORCE_VIS,
	VI_PR_VFORCE_PAS,
	VI_PR_VFORCE_RANGE,
	VI_PR_VFORCE_RANGE_VIS,
	VI_PR_VFORCE_RANGE_PAS,
	VI_PR_IFORCE,
	VI_PR_IFORCE_RANGE, //50+4
	VI_PR_FORCE_TYPE,
	VI_PR_ICLAMP_MIN,
	VI_PR_ICLAMP_MAX,
	VI_PR_VCLAMP_MIN,
	VI_PR_VCLAMP_MAX,

	// 5. Measure Section:
	VI_PR_MEASURE_INITIALIZE,
	VI_PR_MEASURE_INITIALIZE_HW,
	VI_PR_MEASURE_CLEAR,
	VI_PR_INVALID_MEASURE_VALUE,
	VI_PR_MEASURE_TYPE,
	VI_PR_MEASURE_STARTED,
	VI_PR_MEASURE_VRANGE,  //60+4+1
	VI_PR_MEASURE_IRANGE,
	VI_PR_MEASURE_MODE,
	VI_PR_MEASURE_SAMPLES,
	VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT,
	VI_PR_MEASURE_DELAY,
	VI_PR_MEASURE_FILTER_FREQUENCY,
	VI_PR_MEASURE_FILTER_TYPE,
	VI_PR_MEASURE_METHOD,
	VI_PR_READ_MEASURE_AVERAGE,
	VI_PR_READ_MEASURE_AVERAGE_HW,
	VI_PR_READ_MEASURE_SAMPLES,
	VI_PR_READ_MEASURE_COUNT,  //70+5+1
	VI_PR_MEASURE_MIN_DELAY,

	// 6. Ripple Section
	VI_PR_RIPPLE_CONNECT_PATH,
	VI_PR_RIPPLE_MODE,
	VI_PR_RIPPLE_GAIN,

	// 7. Compensation Section
	VI_PR_DEFAULT_BANDWIDTH,
	VI_PR_BANDWIDTH_FREQUENCY,
	VI_PR_COMPENSATIONV_CLOAD,
	VI_PR_COMPENSATIONV_TYPE,
	VI_PR_BANDWIDTH_T1,         //80+6
	VI_PR_BANDWIDTH_T2,
	VI_PR_BANDWIDTH_GAIN,
	VI_PR_AMMETER_COMPENSATION,

	// 8. Waveform Section
	VI_PR_WAVEFORM_SAMPLES,
	VI_PR_WAVEFORM_RANGE,
	VI_PR_WAVEFORM_SAMPLE_RATE,
	VI_PR_WAVEFORM_LOOP_COUNT,
	VI_PR_WAVEFORM_STOP,

	// 9. Misc Section
	VI_PR_TIMEOUT,
	VI_PR_WAIT,                  //90+6
	VI_PR_WAIT_FOR_CHARGE,
	VI_PR_ALARM_STATUS,
	VI_PR_VRAIL_MAX,
	VI_PR_VRAIL_MIN,
	VI_PR_RAILS_MODE,
	VI_PR_RAILS_AUTO_ENABLED,
	VI_PR_INITIALIZE,
	VI_PR_INITIALIZE_HW,
	VI_PR_DUTY_CYCLE_CREDIT,     //96+6+1
	VI_PR_SOURCE,
	VI_PR_ACCURACY,
	VI_PR_READ_OUTPUT_RESISTANCE,
	VI_PR_CHARGE_WAIT_THRESHOLD,

 	// 10. GDT
	VI_PR_COMBO_DCL_PPMU_RELAY, // added for FX2 VI and DIGITAL GDTs = SHN 4/7/11
	VI_PR_DCL_STATE,            // added for VI and DIGITAL GDTs = SHN 6/28/11
	VI_PR_PPMU_STATE,           // added for VI and DIGITAL GDTs = SHN 6/28/11
	VI_PR_DUT_RELAY,            // added for VI and DIGITAL GDTs JRM 034/05/2012
	//VI_PR_MEASURED_MODE_PM1D,
	//VI_PR_MEASURED_DIFFV_PM1D,
	//VI_PR_MEASURED_V_PM1D,
	//VI_PR_MEASURED_I_PM1D,
	//VI_PR_MEASURED_READ_PM1D,
	//VI_PR_VMEASURED_RANGE_PM1D,
	//VI_PR_IMEASURED_RANGE_PM1D,
	//VI_PR_MEASURED_SAMPLES_PM1D,
	//VI_PR_MEASURED_PERIOD_PM1D,       

	VI_PR_LVL_INTR,
	VI_PR_MCL_EXEC,
	VI_PR_PT_INTR,

	// 11. Transient Detect Section:
	VI_PR_TRANSIENTDETECT_ENABLE,
	VI_PR_TRANSIENTDETECT_MODE,
	VI_PR_TRANSIENTDETECT_TYPE,
	VI_PR_TRANSIENTDETECT_HILIM,
	VI_PR_TRANSIENTDETECT_LOLIM,

	// Digital resistive load support
	VI_PR_DIGITAL_LOAD_MODE,
	VI_PR_DIGITAL_LOAD_VREF,

	// Diag support
	VI_PR_INITIALIZE_SLOT,
	VI_PR_BULK_SUPPLY,
	VI_PR_CAL_ISINK,
	VI_PR_CHANNEL_DAC,
	VI_PR_DEBUG,
	VI_PR_REGISTER,
	VI_PR_RESET,
	VI_PR_SERIAL_NUM,
	VI_PR_TEMPERATURE,
	VI_PR_VOLTMETER,
	VI_PR_VFORCE_CHANNEL,
	VI_PR_COMPENSATION_CHANNEL,
	VI_PR_BANDWIDTH_CHANNEL,
	VI_PR_MEASURE_ENERGY_SETUP,
	VI_PR_MEASURE_SETUP_CHANNEL,
	VI_PR_WAIT_FOR_MEASURE_DONE,
	VI_PR_READ_MEASURE_CHANNEL,
	VI_PR_VOLTAGE_ALARMS,
	VI_PR_CAL_SET_FACTORS,
	VI_PR_CAL_VALID,
	VI_PR_CAL_IDENTITY_NUM,
	VI_PR_CAL_APPLY_FACTORS,
	VI_PR_CAL_FILE_READ_WRITE,
	VI_PR_CAL_TEMPERATURE,

	VI_PR_DCV_DISPATCH,
	VI_PR_VCLAMP_ENABLED,
	VI_PR_MEASURE_SETUP_DIAG,
	VI_PR_CONNECT_SETUP_DIAG,
	VI_PR_FORCEV_SETUP_DIAG,
	VI_PR_FORCEI_SETUP_DIAG,
	VI_PR_VCLAMP_SINGLE,
	VI_PR_CLEAR_INSTRUMENT_PTR,
	VI_PR_LOAD_CAL,
	VI_PR_KELVIN_ALARM_SETUP,
	VI_PR_KELVIN_ALARM_THRESHOLD,
	VI_PR_READ_MEASURE_GANGED_DIAG,
	VI_PR_READ_TEMPERATURE,           // added for GDT support
	VI_PR_READ_POWER,                 // added for GDT support
	VI_PR_OVERPOWER_SETUP_DIAG,
	VI_PR_SEQUENCE_CONTROL,
	VI_PR_READ_MEASURE_WAVEFORM,
	VI_PR_READ_MEASURE_WAVEFORM_COUNT,
	VI_PR_READ_LEAKAGE_RESULT,
	VI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT,
	VI_PR_TRANSIENTDETECT_CURRENT_LIMIT,
	VI_PR_DYNAMIC_GANGING_ENABLE,
	VI_PR_CFM,  // SPR 168892 test time reduction by combining Connect, Force and Measure actions
	VI_PR_DEVICE_SETUP, // Property to initiate various VI Device Setup operations. This is a pin-based property and operates using UTL_DeviceSetupStruct.
	VI_PR_SURETEST_SUPPORT, // Property to execute various SureTest executable operations. This is a pin-based property.
	VI_PR_PREPARE_MEASURE_VRANGE,
	VI_PR_MANAGE_ALARM,
	VI_PR_TEST_KELVIN,
	VI_PR_READ_TEST_KELVIN_INFO,      // added for GDT support
	VI_PR_TEST_KELVIN_LIMITS,
	VI_PR_FORCE_CONTROL, // SPR193005. Providing idriver an opportunity to do special handling in the long-form VI.Force()
	VI_PR_CALIBRATION,
	VI_PR_CALIBRATION_NO_PIN,
	VI_PR_CONFIG_V_MIN,          //SPR194032 - new VI.SetConfig() with limits
	VI_PR_CONFIG_I_MIN,          //SPR194032 - new VI.SetConfig() with limits
	VI_PR_CONFIG_V_CHANNEL_LIMIT,//SPR194032 - new VI.SetConfig() with limits
	VI_PR_CONFIG_I_CHANNEL_LIMIT,//SPR194032 - new VI.SetConfig() with limits
	VI_PR_SET_AUTO_MEASURE_DELAY, // SPR 194776 VI100 extended validation message on measure timing
  VI_PR_REMOTE_SENSE_MODE,
	VI_PR_NUM,
};

/// Task list for the UTL_VI_CONNECT_STRUCT structure
enum UTL_VI_SURETEST_SUPPORT_TASK
{
    UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK,
    UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK,
// @cond INTERNAL
    UTL_VI_SURETEST_NUM 
// @endcond
};

/// A structure for passing to the UTL_VI_SURETEST_SUPPORT_NO_PARAMS_STRUCT property.
struct UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    const UTL_VI_SURETEST_SUPPORT_TASK Task;

    /// Constructor for the tasks that don't need params
    UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT (const UTL_VI_SURETEST_SUPPORT_TASK Task):
        Task (Task){}
};

/// A structure for passing to the UTL_VI_SURETEST_SUPPORT VCLAMPS property.
struct UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT: public UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT
{
    const FloatM1D& vClampMax;
    const FloatM1D& vClampMin;
    /// Constructor for the tasks that don't need parameters
    UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT (UTL_VI_SURETEST_SUPPORT_TASK Task, const FloatM1D&  vClampMax, const FloatM1D&  vClampMin):
        UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT(Task), vClampMax(vClampMax), vClampMin(vClampMin) {} 
};


/// Task list for the UTL_VI_CONNECT_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_CONNECT_PATH_TASK
{
    /// Task for the Connect statement
	UTL_VI_CONNECT_TASK,
    /// Task for the ConnectDZ statement
	UTL_VI_CONNECT_DZ_TASK,
    /// Task for the Disconnect statement
	UTL_VI_DISCONNECT_TASK,
// @cond INTERNAL
 	UTL_VI_CONNECT_NUM 
// @endcond
};

/// Digital PPMU connection state
enum UTL_VI_DCL_PPMU_STATE
{
  /// The PPMU is not connected to the DUT
  UTL_PASSIVE,
  /// The PPMU is connected to the DUT
  UTL_ACTIVE
};

/// A structure for passing to the VI_PR_CONNECT_SETUP property.
struct UTL_VI_CONNECT_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_VI_CONNECT_PATH_TASK Task;
    /// Connect path (DUT, through, etc.)
    const VIConnectPathM1D& Path;
    /// High sense connect mode (local, remote)
    const VIConnectModeM1D& HSMode;
    /// Low sense (DZ) connect mode (local, remote)
    const VIConnectModeM1D& LSMode;
	/// SmartMatrix control flag.  True = Matrix not affected. False = whole path is controlled.
    const bool InstrToMatrixOnly;

    /// Constructor for the connect tasks
    UTL_VI_CONNECT_STRUCT (UTL_VI_CONNECT_PATH_TASK task,
						   const VIConnectPathM1D& path, const VIConnectModeM1D& iHSMode,
						   const VIConnectModeM1D& iLSMode, bool iToMOnly=false):
	    Task (task), Path(path),  HSMode(iHSMode), LSMode(iLSMode), InstrToMatrixOnly(iToMOnly) {}

    /// Constructor for the disconnect task
    UTL_VI_CONNECT_STRUCT (UTL_VI_CONNECT_PATH_TASK task):
		Task (task), Path(UTL_VOID), HSMode (UTL_VOID), LSMode (UTL_VOID), InstrToMatrixOnly(false){}

	UTL_VI_CONNECT_STRUCT ():
		Task (UTL_VI_DISCONNECT_TASK), Path(UTL_VOID), HSMode (UTL_VOID), LSMode (UTL_VOID), InstrToMatrixOnly(false){}
};


/// Task list for the UTL_VI_TRIGGER_CONNECT_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_TRIGGER_CONNECT_TASK
{
    /// Task for the ConnectMeasureTrigger statement
    UTL_VI_MEASURE_TRIGGER_CONNECT_TASK,
    /// Task for the DisconnectMeasureTrigger statement
    UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK,
    /// Task for the ConnectSourceTrigger statement
    UTL_VI_SOURCE_TRIGGER_CONNECT_TASK,
    /// Task for the DisconnectSourceTrigger statement
    UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK,
// @cond INTERNAL
    UTL_VI_TRIGGER_CONNECT_NUM 
// @endcond
};

/// A structure for passing to the VI_PR_TRIGGER_CONNECT property.
struct UTL_VI_TRIGGER_CONNECT_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_VI_TRIGGER_CONNECT_TASK Task;
    /// Trigger type (start, step)
    const VITriggerTypeS& Type;
    /// Sync reference name
    const StringS& SyncRef;
    /// Sync line
    const IntM1D& SyncRefLine;

    /// Constructor for the connect tasks
    UTL_VI_TRIGGER_CONNECT_STRUCT (
        UTL_VI_TRIGGER_CONNECT_TASK task,
        const VITriggerTypeS& type,
        const StringS& syncRef, const IntM1D& syncRefLine ):
        Task (task), Type (type), SyncRef (syncRef), SyncRefLine (syncRefLine) {}

    /// Constructor for the disconnect tasks
    UTL_VI_TRIGGER_CONNECT_STRUCT (
        UTL_VI_TRIGGER_CONNECT_TASK task,
        const VITriggerTypeS& type):
        Task (task), Type (type), SyncRef (UTL_VOID), SyncRefLine (UTL_VOID) {}
};


/// Task list for the UTL_VI_FORCEV_SETUP_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_FORCEV_SETUP_TASK
{
    /// Task for the ForceV statement without range
	UTL_VI_FORCEV_TASK,
    /// Task for the ForceV statement with range
	UTL_VI_FORCEV_WITH_RANGE_TASK,
    /// Task for the ForceV statement with range and I clamps
	UTL_VI_FORCEV_WITH_CLAMPS_TASK,
    /// Task for the SetClampsI statement
    UTL_VI_SET_ICLAMPS_TASK,
// @cond INTERNAL
 	UTL_VI_FORCEV_NUM  
// @endcond
};

/// A structure for passing to the VI_PR_FORCEV_SETUP property.
struct UTL_VI_FORCEV_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
	UTL_VI_FORCEV_SETUP_TASK Task;
    /// Voltage to force
	const FloatM1D& Vforce; 
    /// Force voltage range
	const FloatM1D& Vrange;
    /// Max current clamp
	const FloatM1D& Iclampmax;
    /// Min current clamp
	const FloatM1D& Iclampmin;
    /// Measure current range
	const FloatM1D& Imeasrange;

    /// Indicates if the structure is passed from a Levels or Pin Type object.
    const bool IsCalledFromMclExecutive;

     /// Constructor for UTL_VI_FORCEV_TASK and UTL_VI_FORCEV_WITH_RANGE_TASK
	 UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_SETUP_TASK task,
								 const FloatM1D& vforce, const FloatM1D& vrange,
                               bool isCalledFromMclExecutive = false); //implemented in /vobs/idrivers/common/UTLViSupport.cpp

	 /// Constructor for UTL_VI_FORCEV_WITH_CLAMPS_TASK and UTL_VI_SET_ICLAMPS_TASK
     UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_SETUP_TASK task,
								 const FloatM1D& vforce, const FloatM1D& vrange,
								 const FloatM1D& iclampmax, const FloatM1D& iclampmin,
                                 bool isCalledFromMclExecutive = false); //implemented in /vobs/idrivers/common/UTLViSupport.cpp
       
    /// Constructor for UTL_VI_FORCEV_WITH_CLAMPS_TASK with I measure range
    UTL_VI_FORCEV_SETUP_STRUCT (UTL_VI_FORCEV_SETUP_TASK task,
								const FloatM1D& vforce, const FloatM1D& vrange,
                                const FloatM1D& imeasrange,
								const FloatM1D& iclampmax, const FloatM1D& iclampmin,
                                bool isCalledFromMclExecutive = false); //implemented in /vobs/idrivers/common/UTLViSupport.cpp
};

/// Task list for the UTL_VI_FORCEI_SETUP_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_FORCEI_SETUP_TASK
{
    /// Task for the ForceI statement without range
    UTL_VI_FORCEI_TASK,
    /// Task for the ForceI statement with range
    UTL_VI_FORCEI_WITH_RANGE_TASK,
    /// Task for the ForceI statement with range and V clamps
    UTL_VI_FORCEI_WITH_CLAMPS_TASK,
    /// Task for the SetClampsV statement
    UTL_VI_SET_VCLAMPS_TASK,
// @cond INTERNAL
 	UTL_VI_FORCEI_NUM  
// @endcond
};

/// A structure for passing to the VI_PR_FORCEI_SETUP property.
struct UTL_VI_FORCEI_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
	UTL_VI_FORCEI_SETUP_TASK Task;
    /// Current to force
	const FloatM1D& Iforce; 
    /// Force current range
	const FloatM1D& Irange;
    /// Max voltage clamp
	const FloatM1D& Vclampmax;
    /// Min voltage clamp
	const FloatM1D& Vclampmin;
     
    /// Indicates if the structure is passed from a Levels or Pin Type object.
    const bool IsCalledFromMclExecutive;

	/// Constructor for UTL_VI_FORCEI_TASK and UTL_VI_FORCEI_WITH_RANGE_TASK  
    UTL_VI_FORCEI_SETUP_STRUCT (
        UTL_VI_FORCEI_SETUP_TASK task,
        const FloatM1D& iforce,
        const FloatM1D& irange,
        bool isCalledFromMclExecutive = false); //implemented in /vobs/idrivers/common/UTLViSupport.cpp

	/// Constructor for UTL_VI_FORCEI_WITH_CLAMPS_TASK and UTL_VI_SET_VCLAMPS_TASK
    UTL_VI_FORCEI_SETUP_STRUCT (
        UTL_VI_FORCEI_SETUP_TASK task,
        const FloatM1D& iforce,
        const FloatM1D& irange,
        const FloatM1D& vclampmax,
        const FloatM1D& vclampmin,
        bool isCalledFromMclExecutive = false); //implemented in /vobs/idrivers/common/UTLViSupport.cpp
};
 
/// Task list for the UTL_VI_FORCE_CONTROL_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_FORCE_CONTROL_TASK
{
    /// Task for setting the ForceControl in long-form VI.Force()
    UTL_VI_FORCE_CONTROL_SET,
// @cond INTERNAL
    UTL_VI_FORCE_CONTROL_NUM
// @endcond
};

/// A structure for passing to the VI_PR_FORCE_CONTROL property.
struct UTL_VI_FORCE_CONTROL_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_VI_FORCE_CONTROL_TASK Task;
    /// Force Control
    const VIForceControlS& ForceControl;     
    /// Indicates if the structure is passed from a Levels or Pin Type object.
    const bool IsCalledFromMclExecutive;

    /// Constructor for UTL_VI_FORCE_CONTROL_STRUCT
    UTL_VI_FORCE_CONTROL_STRUCT (
        UTL_VI_FORCE_CONTROL_TASK task,
        const VIForceControlS& forceControl,
        bool isCalledFromMclExecutive = false)
    : Task(task), ForceControl(forceControl), IsCalledFromMclExecutive(isCalledFromMclExecutive)
    { /* Intentionally left blank */ }
};
 

/// Task list for the UTL_VI_PREPARE_MEASURE_VRANGE_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_PREPARE_MEASURE_VRANGE_TASK_ENUM
{
    /// Task for the ForceI statement with measure range
    UTL_VI_PREPARE_MEASURE_VRANGE_TASK,
// @cond INTERNAL
    UTL_VI_PREPARE_MEASURE_VRANGE_TASK_NUM  
// @endcond
};

/// A structure for passing to the VI_PR_PREPARE_MEASURE_VRANGE property.
struct UTL_VI_PREPARE_MEASURE_VRANGE_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_VI_PREPARE_MEASURE_VRANGE_TASK_ENUM Task;
    /// Measure voltage range
    const FloatM1D& Vmeasrange;
     
    /// Indicates if the structure is passed from a Levels or Pin Type object.
    const bool IsCalledFromMclExecutive;

    /// Constructor for UTL_VI_PREPARE_MEASURE_VRANGE_TASK
    UTL_VI_PREPARE_MEASURE_VRANGE_STRUCT (
        UTL_VI_PREPARE_MEASURE_VRANGE_TASK_ENUM task,
        const FloatM1D& mvrange,
        bool isCalledFromMclExecutive = false)
    : Task(task), Vmeasrange(mvrange), IsCalledFromMclExecutive(isCalledFromMclExecutive)
    { /* Intentionally left blank */ }
};
 

/// Task list for the UTL_VI_MEASURE_SETUP_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_MEASURE_SETUP_TASK
{
    /// Task for the StartMeasure statement
	UTL_VI_MEASURE_START_TASK,
    /// Task for the StartMeasure statement without range, samples, and delay arguments
	UTL_VI_ATOMIC_MEASURE_START_TASK,
    /// Task for the StartMeasureDiff statement
	UTL_VI_MEASURE_START_DIFF_TASK,
    /// Task for the StartMeasureDiff statement without range, samples, and delay arguments
	UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK,
    /// Task for the SetMeasureVRange statement
	UTL_VI_MEASURE_VRANGE_TASK,
    /// Task for the SetMeasureIRange statement
	UTL_VI_MEASURE_IRANGE_TASK,
    /// Task for the SetMeasureSamples statement
	UTL_VI_MEASURE_SAMPLES_TASK,
    /// Task for the SetMeasureDelay statement
	UTL_VI_MEASURE_DELAY_TASK,
    /// Task for the MeasureVAverage statement
	UTL_VI_MEASURE_VAVERAGE_TASK,
    /// Task for the MeasureVSamples statement
	UTL_VI_MEASURE_VSAMPLES_TASK,
    /// Task for the MeasureVdiffAverage statement
	UTL_VI_MEASURE_VDIFF_AVERAGE_TASK,
    /// Task for the MeasureVdiffSamples statement
	UTL_VI_MEASURE_VDIFF_SAMPLES_TASK,
    /// Task for the MeasureIAverage statement
	UTL_VI_MEASURE_IAVERAGE_TASK,
    /// Task for the MeasureISamples statement
	UTL_VI_MEASURE_ISAMPLES_TASK,
    /// Task for the SetMeasureFilter statement
	UTL_VI_MEASURE_FILTER_TASK,
    /// Task for the SetSamplesAverageCount statement
	UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK,
// @cond INTERNAL
	UTL_VI_MEASURE_NUM
// @endcond
};


/// A structure for passing to the VI_PR_MEASURE_SETUP property.
struct UTL_VI_MEASURE_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
	UTL_VI_MEASURE_SETUP_TASK Task;
    /// Measure type (V, I, etc.)
	const VIMeasureTypeS& MeasType; 
    /// Measure mode (average, samples)
	const VIMeasureModeM1D& MeasMode;
    /// Measure range
	const FloatM1D& Range;
    /// Measure samples
	const UnsignedM1D& Samples;
    /// Measure delay
	const FloatM1D& Delay;	
    /// Reference for Vdiff measure
	const PinML& RefPins;
    /// Measure filter type (low-pass, bypass)
	const VIFilterTypeS& FilterType;
    /// Filter frequency
 	const FloatM1D& FilterFrequency;	  
    /// Indicates if the structure is passed from a Levels or Pin Type object.
 	const bool IsCalledFromMclExecutive;
    /// Number of ADC readings to average for each sample
	const UnsignedM1D& SamplesAverageCount;
    /// The minimum sampling interval to be used on the specified set of pins
    /// Based on this value the instrument is set to the correct sampling rate mode that
    /// will support this sampling interval
	const FloatM1D& MinDelay;
    /// Sync Trigger Types used for DCV only
	const VITriggerTypeS TrigType;
    /// Sync Trigger Connect States used for DCV only
	ConnectStateM1D TrigConnectState;
    /// Sync lines used for DCV only
	const UnsignedM1D& SyncLines;

	/// Constructor for immediate atomic measures (e.g. UTL_VI_MEASURE_VAVERAGE_TASK)
	UTL_VI_MEASURE_SETUP_STRUCT (
		UTL_VI_MEASURE_SETUP_TASK task)
		:
		Task(task),
		MeasType(UTL_VOID),
		MeasMode(UTL_VOID),
		Range(UTL_VOID),
		Samples(UTL_VOID),
		Delay(UTL_VOID),
		RefPins(UTL_VOID),
		FilterType(UTL_VOID),
		FilterFrequency(UTL_VOID),
		IsCalledFromMclExecutive(false),
		SamplesAverageCount(UTL_VOID),
		MinDelay(UTL_VOID), 
		TrigType(UTL_VOID),
		TrigConnectState(UTL_VOID),
		SyncLines(UTL_VOID) {}

	/// Constructor for immediate atomic Vdiff measures (e.g. UTL_VI_MEASURE_VDIFF_AVERAGE_TASK)
	UTL_VI_MEASURE_SETUP_STRUCT (
		UTL_VI_MEASURE_SETUP_TASK task,
		const PinML& refPins)
		:
		Task(task),
		MeasType(UTL_VOID),
		MeasMode(UTL_VOID),
		Range(UTL_VOID),
		Samples(UTL_VOID),
		Delay(UTL_VOID),
		RefPins(refPins),
		FilterType(UTL_VOID),
		FilterFrequency(UTL_VOID),
		IsCalledFromMclExecutive(false),
		SamplesAverageCount(UTL_VOID),
		MinDelay(UTL_VOID),
		TrigType(UTL_VOID),
		TrigConnectState(UTL_VOID),
		SyncLines(UTL_VOID) {}

	/// Constructor for UTL_VI_ATOMIC_MEASURE_START_TASK
	UTL_VI_MEASURE_SETUP_STRUCT (
		UTL_VI_MEASURE_SETUP_TASK task,
		const VIMeasureTypeS& measType,
		const VIMeasureModeM1D& measMode)
		:
		Task(task),
		MeasType(measType),
		MeasMode(measMode),
		Range(UTL_VOID),
		Samples(UTL_VOID),
		Delay(UTL_VOID),
		RefPins(UTL_VOID),
		FilterType(UTL_VOID),
		FilterFrequency(UTL_VOID),
		IsCalledFromMclExecutive(false),
		SamplesAverageCount(UTL_VOID),
		MinDelay(UTL_VOID),
		TrigType(UTL_VOID),
		TrigConnectState(UTL_VOID),
		SyncLines(UTL_VOID) {}

	/// Constructor for UTL_VI_MEASURE_START_TASK
	UTL_VI_MEASURE_SETUP_STRUCT (
		UTL_VI_MEASURE_SETUP_TASK task,
		const VIMeasureTypeS& measType,
		const VIMeasureModeM1D& measMode,
		const FloatM1D& range,
		const UnsignedM1D& samples,
		const FloatM1D& delay,
		const FloatM1D& minDelay=UTL_VOID)
		:
		Task(task),
		MeasType(measType),
		MeasMode(measMode),
		Range(range),
		Samples(samples),
		Delay(delay),
		RefPins(UTL_VOID),
		FilterType(UTL_VOID),
		FilterFrequency(UTL_VOID),
		IsCalledFromMclExecutive(false),
		SamplesAverageCount(UTL_VOID),
		MinDelay(minDelay),
		TrigType(UTL_VOID),
		TrigConnectState(UTL_VOID),
		SyncLines(UTL_VOID) {}

	/// Constructor for UTL_VI_MEASURE_START_TASK
	UTL_VI_MEASURE_SETUP_STRUCT (
		UTL_VI_MEASURE_SETUP_TASK task,
		const VIMeasureTypeS& measType,
		const VIMeasureModeM1D& measMode,
		const FloatM1D& range,
		const UnsignedM1D& samples,
		const FloatM1D& delay,
		const UnsignedM1D& samplesAverageCount,
		const FloatM1D& minDelay=UTL_VOID)
		:
		Task(task),
		MeasType(measType),
		MeasMode(measMode),
		Range(range),
		Samples(samples),
		Delay(delay),
		RefPins(UTL_VOID),
		FilterType(UTL_VOID),
		FilterFrequency(UTL_VOID),
		IsCalledFromMclExecutive(false),
		SamplesAverageCount(samplesAverageCount),
		MinDelay(minDelay),
		TrigType(UTL_VOID),
		TrigConnectState(UTL_VOID),
		SyncLines(UTL_VOID) {}

	/// Constructor for UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK
	UTL_VI_MEASURE_SETUP_STRUCT (
		UTL_VI_MEASURE_SETUP_TASK task,
		const VIMeasureTypeS& measType,
		const VIMeasureModeM1D& measMode,
		const PinML& refPins)
		:
		Task(task),
		MeasType(measType),
		MeasMode(measMode),
		Range(UTL_VOID),
		Samples(UTL_VOID),
		Delay(UTL_VOID),
		RefPins(refPins),
		FilterType(UTL_VOID),
		FilterFrequency(UTL_VOID),
		IsCalledFromMclExecutive(false),
		SamplesAverageCount(UTL_VOID),
		MinDelay(UTL_VOID),
		TrigType(UTL_VOID),
		TrigConnectState(UTL_VOID),
		SyncLines(UTL_VOID) {}

	/// Constructor for UTL_VI_MEASURE_START_DIFF_TASK
	UTL_VI_MEASURE_SETUP_STRUCT (
		UTL_VI_MEASURE_SETUP_TASK task,
		const VIMeasureTypeS& measType,
		const VIMeasureModeM1D& measMode,
		const FloatM1D& range,
		const UnsignedM1D& samples,
		const FloatM1D& delay,
		const PinML& refPins,
		const FloatM1D& minDelay=UTL_VOID)
		:
		Task(task),
		MeasType(measType),
		MeasMode(measMode),
		Range(range),
		Samples(samples),
		Delay(delay),
		RefPins(refPins),
		FilterType(UTL_VOID),
		FilterFrequency(UTL_VOID),
		IsCalledFromMclExecutive(false),
		SamplesAverageCount(UTL_VOID),
		MinDelay(minDelay),
		TrigType(UTL_VOID),
		TrigConnectState(UTL_VOID),
		SyncLines(UTL_VOID) {}

	/// Constructor for UTL_VI_MEASURE_START_DIFF_TASK
	UTL_VI_MEASURE_SETUP_STRUCT (
		UTL_VI_MEASURE_SETUP_TASK task,
		const VIMeasureTypeS& measType,
		const VIMeasureModeM1D& measMode,
		const FloatM1D& range,
		const UnsignedM1D& samples,
		const FloatM1D& delay,
		const PinML& refPins,
		const UnsignedM1D& SamplesAverageCount,
		const FloatM1D& minDelay=UTL_VOID)
		:
		Task(task),
		MeasType(measType),
		MeasMode(measMode),
		Range(range),
		Samples(samples),
		Delay(delay),
		RefPins(refPins),
		FilterType(UTL_VOID),
		FilterFrequency(UTL_VOID),
		IsCalledFromMclExecutive(false),
		SamplesAverageCount(SamplesAverageCount),
		MinDelay(minDelay),
		TrigType(UTL_VOID),
		TrigConnectState(UTL_VOID),
		SyncLines(UTL_VOID) {}

	/// Constructor for UTL_VI_MEASURE_RANGE_TASK
	UTL_VI_MEASURE_SETUP_STRUCT (
		UTL_VI_MEASURE_SETUP_TASK task,
		const FloatM1D& range,
		bool isCalledFromMclExecutive = false)
		:
		Task(task),
		MeasType(UTL_VOID),
		MeasMode(UTL_VOID),
		Range(range),
		Samples(UTL_VOID),
		Delay(UTL_VOID),
		RefPins(UTL_VOID),
		FilterType(UTL_VOID),
		FilterFrequency(UTL_VOID),
		IsCalledFromMclExecutive(isCalledFromMclExecutive),
		SamplesAverageCount(UTL_VOID),
		MinDelay(UTL_VOID),
		TrigType(UTL_VOID),
		TrigConnectState(UTL_VOID),
		SyncLines(UTL_VOID) {}

	/// Constructor for UTL_VI_MEASURE_RANGE_TASK with refPins
	UTL_VI_MEASURE_SETUP_STRUCT (
		UTL_VI_MEASURE_SETUP_TASK task,
		const PinML& refPins,
		const FloatM1D& range,
		bool isCalledFromMclExecutive = false)
		:
		Task(task),
		MeasType(UTL_VOID),  
		MeasMode(UTL_VOID),
		Range(range),
		Samples(UTL_VOID),
		Delay(UTL_VOID),
		RefPins(refPins),
		FilterType(UTL_VOID),
		FilterFrequency(UTL_VOID),
		IsCalledFromMclExecutive(isCalledFromMclExecutive),
		SamplesAverageCount(UTL_VOID),
		MinDelay(UTL_VOID),
		TrigType(UTL_VOID),
		TrigConnectState(UTL_VOID),
		SyncLines(UTL_VOID) {}

	/// Constructor for UTL_VI_MEASURE_SAMPLES_TASK
	UTL_VI_MEASURE_SETUP_STRUCT (
		UTL_VI_MEASURE_SETUP_TASK task,
		const UnsignedM1D& samples)
		:
		Task(task),
		MeasType(UTL_VOID),
		MeasMode(UTL_VOID),
		Range(UTL_VOID),
		Samples(samples),
		Delay(UTL_VOID),
		RefPins(UTL_VOID),
		FilterType(UTL_VOID),
		FilterFrequency(UTL_VOID),
		IsCalledFromMclExecutive(false),
		SamplesAverageCount(UTL_VOID),
		MinDelay(UTL_VOID),
		TrigType(UTL_VOID),
		TrigConnectState(UTL_VOID),
		SyncLines(UTL_VOID) {}

	/// Constructor for UTL_VI_MEASURE_FILTER_TASK
	UTL_VI_MEASURE_SETUP_STRUCT (
		UTL_VI_MEASURE_SETUP_TASK task,
		const VIFilterTypeS& filterType,
		const FloatM1D& filterFrequency)
		:
		Task(task),
		MeasType(UTL_VOID),
		MeasMode(UTL_VOID),
		Range(UTL_VOID),
		Samples(UTL_VOID),
		Delay(UTL_VOID),
		RefPins(UTL_VOID),
		FilterType(filterType),
		FilterFrequency(filterFrequency),
		IsCalledFromMclExecutive(false),
		SamplesAverageCount(UTL_VOID),
		MinDelay(UTL_VOID),
		TrigType(UTL_VOID),
		TrigConnectState(UTL_VOID),
		SyncLines(UTL_VOID) {}

	/// Constructor for UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK
	UTL_VI_MEASURE_SETUP_STRUCT (
		const UnsignedM1D& samplesAverageCount,
		UTL_VI_MEASURE_SETUP_TASK task)
		:
		Task(task),
		MeasType(UTL_VOID),
		MeasMode(UTL_VOID),
		Range(UTL_VOID),
		Samples(UTL_VOID),
		Delay(UTL_VOID),
		RefPins(UTL_VOID),
		FilterType(UTL_VOID),
		FilterFrequency(UTL_VOID),
		IsCalledFromMclExecutive(false),
		SamplesAverageCount(samplesAverageCount),
		MinDelay(UTL_VOID),
		TrigType(UTL_VOID),
		TrigConnectState(UTL_VOID),
		SyncLines(UTL_VOID) {}

	/// Constructor for UTL_VI_MEASURE_START_TASK
	UTL_VI_MEASURE_SETUP_STRUCT (
		UTL_VI_MEASURE_SETUP_TASK task,
		const VIMeasureTypeS& measType,
		const VIMeasureModeM1D& measMode,
		const FloatM1D& range,
		const UnsignedM1D& samples,
		const UnsignedM1D& syncLines,
		const FloatM1D& delay,
		const VITriggerTypeS trigType,
		const ConnectStateM1D trigConnectState)
		:
		Task(task),
		MeasType(measType),
		MeasMode(measMode),
		Range(range),
		Samples(samples),
		Delay(delay),
		RefPins(UTL_VOID),
		FilterType(UTL_VOID),
		FilterFrequency(UTL_VOID),
		IsCalledFromMclExecutive(false),
		SamplesAverageCount(UTL_VOID),
		MinDelay(UTL_VOID),
		TrigType(trigType),
		TrigConnectState(trigConnectState),
		SyncLines(syncLines) {}
};


/// Task list for the UTL_VI_BANDWIDTH_SETUP_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_BANDWIDTH_TASK
{    
    /// Task for the SetBandwidthV statement 
	UTL_VI_BANDWIDTHV_TASK,
    /// Task for the SetBandwidthFactors statement 
    UTL_VI_BANDWIDTH_FACTORS_TASK,
// @cond INTERNAL
 	UTL_VI_BANDWIDTH_NUM  
// @endcond
};

/// A structure for passing to the VI_PR_BANDWIDTHV_SETUP property.
struct UTL_VI_BANDWIDTH_SETUP_STRUCT : public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_VI_BANDWIDTH_TASK Task;
    /// Compensation type (min overshoot, min settling time, etc.)
    const VICompensationTypeM1D& CompensationType;
    /// Capacitive load
    const FloatM1D& Load;
    /// Time constant 1
    const FloatM1D& T1;
    /// Time constant 2
    const FloatM1D& T2;
    /// Proportional gain
    const FloatM1D& Gain;
    /// Indicates if the structure is passed from a Pin Type object.
    const bool IsCalledFromMclExecutive;
    
	/// Constructor for UTL_VI_BANDWIDTHV_TASK
	UTL_VI_BANDWIDTH_SETUP_STRUCT (UTL_VI_BANDWIDTH_TASK task, 
								   const VICompensationTypeM1D & compensationType, const FloatM1D& load, bool isCalledFromMclExecutive = false):
		Task (task), CompensationType(compensationType), Load (load), T1(UTL_VOID), T2(UTL_VOID), Gain(UTL_VOID), IsCalledFromMclExecutive(isCalledFromMclExecutive) {}
		
	/// Constructor for UTL_VI_BANDWIDTH_FACTORS_TASK
	UTL_VI_BANDWIDTH_SETUP_STRUCT (UTL_VI_BANDWIDTH_TASK task,
										   const FloatM1D& t1, const FloatM1D&t2, const FloatM1D& gain, bool isCalledFromMclExecutive = false):
		Task (task), CompensationType(UTL_VOID), Load (UTL_VOID), T1(t1), T2(t2), Gain(gain), IsCalledFromMclExecutive(isCalledFromMclExecutive) {} 
};

/// Task list for the UTL_VI_CONNECT_RIPPLE_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_RIPPLE_TASK
{
    /// Task for the ConnectRipple statement
	UTL_VI_CONNECT_RIPPLE_TASK,
    /// Task for the DisconnectRipple statement
	UTL_VI_DISCONNECT_RIPPLE_TASK,
// @cond INTERNAL
 	UTL_VI_RIPPLE_NUM 
// @endcond  
};

/// A structure for passing to the VI_PR_CONNECT_RIPPLE_SETUP property.
struct UTL_VI_CONNECT_RIPPLE_STRUCT : public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_VI_RIPPLE_TASK Task;
    /// Connect path (DUT, ABUS)
    const VIRippleConnectPathM1D& Path;
    /// Connect mode (straight, inverted)
    const VIRippleModeM1D& Mode;
    
	/// Constructor for UTL_VI_CONNECT_RIPPLE_TASK
	UTL_VI_CONNECT_RIPPLE_STRUCT (UTL_VI_RIPPLE_TASK task, 
								   const VIRippleConnectPathM1D& path, const VIRippleModeM1D& mode):
		Task (task), Path(path), Mode (mode) {}

	/// Constructor for UTL_VI_DISCONNECT_RIPPLE_TASK
	UTL_VI_CONNECT_RIPPLE_STRUCT (UTL_VI_RIPPLE_TASK task):
		Task (task), Path(UTL_VOID), Mode (UTL_VOID) {}
};


/// Task list for the UTL_VI_RAILS_SETUP_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_RAILS_SETUP_TASK
{
    /// Task for the SetRailsV statement
	UTL_RAILSV_TASK,
    /// Task for the EnableAutomaticRails statement
	UTL_AUTO_RAILS_TASK,
// @cond INTERNAL
 	UTL_RAILSV_NUM    
// @endcond
};

/// A structure for passing to the VI_PR_RAILSV_SETUP property.
struct UTL_VI_RAILS_SETUP_STRUCT : public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_VI_RAILS_SETUP_TASK Task;
    /// Max V rail value
    const FloatM1D& RailMax;
    /// Min V rail value
    const FloatM1D& RailMin;
    /// Rail mode (positive, negative, balanced)
    const VIRailsModeM1D& RailMode;

    /// Constructor for UTL_VI_RAILS_SETUP_TASK
	UTL_VI_RAILS_SETUP_STRUCT (UTL_VI_RAILS_SETUP_TASK task,  const FloatM1D& railMax, const FloatM1D& railMin, const VIRailsModeM1D& railMode):
		Task (task), RailMax(railMax), RailMin(railMin), RailMode(railMode) {}   

    /// Constructor for UTL_VI_RAILS_SETUP_TASK without rail mode
	UTL_VI_RAILS_SETUP_STRUCT (UTL_VI_RAILS_SETUP_TASK task,  const FloatM1D& railMax, const FloatM1D& railMin):
		Task (task), RailMax(railMax), RailMin(railMin), RailMode(UTL_VOID) {}   

    /// Constructor for UTL_AUTO_RAILS_TASK
	UTL_VI_RAILS_SETUP_STRUCT (UTL_VI_RAILS_SETUP_TASK task):
		Task (task), RailMax(UTL_VOID), RailMin(UTL_VOID), RailMode(UTL_VOID) {}   

};


/// Task list for the UTL_VI_CONFIG_SETUP_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_CONFIG_SETUP_TASK
{
	/// Task for the SetConfig statement without config mode
	UTL_VI_SET_CONFIG_NO_MODE_TASK,
	/// Task for the SetConfig statement with config mode
	UTL_VI_SET_CONFIG_WITH_MODE_TASK,
	/// Task for the SetConfigIndependent statement
	UTL_VI_SET_CONFIG_INDEPENDENT_TASK,
	/// Task for the SetConfig statement with limits
	UTL_VI_SET_CONFIG_WITH_LIMITS_TASK
};

/// A structure for passing to the VI_PR_CONFIG_SETUP property.
struct UTL_VI_CONFIG_SETUP_STRUCT : public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_VI_CONFIG_SETUP_TASK Task;
    /// Max voltage
	const FloatM& MaxV;
    /// Max current
	const FloatM& MaxI;
    /// Config mode (pulsed, continuous)
    const VIConfigModeM& Config;
    /// For Setup with Limits
    const FloatM& MinV;
    const FloatM& MinI;
    const FloatM& ChanLimitV;
    const FloatM& ChanLimitI;

	/// Constructor for UTL_VI_SET_CONFIG_WITH_MODE_TASK and UTL_VI_SET_CONFIG_NO_MODE_TASK
    UTL_VI_CONFIG_SETUP_STRUCT (UTL_VI_CONFIG_SETUP_TASK task,  const FloatM& maxV, const FloatM& maxI, const VIConfigModeM& config = UTL_VOID):
		Task (task), MaxV(maxV), MaxI(maxI), Config(config),
		MinV(UTL_VOID), MinI(UTL_VOID), ChanLimitV(UTL_VOID), ChanLimitI(UTL_VOID)
	{   }

    /// Constructor for UTL_VI_SET_CONFIG_INDEPENDENT_TASK
	UTL_VI_CONFIG_SETUP_STRUCT (UTL_VI_CONFIG_SETUP_TASK task):
		Task (task), MaxV(UTL_VOID), MaxI(UTL_VOID), Config(UTL_VOID),
		MinV(UTL_VOID), MinI(UTL_VOID), ChanLimitV(UTL_VOID), ChanLimitI(UTL_VOID)
	{   }

	/// Constructor for UTL_VI_SET_CONFIG_WITH_LIMITS_TASK
	UTL_VI_CONFIG_SETUP_STRUCT (UTL_VI_CONFIG_SETUP_TASK task, const VIConfigModeM& config, const FloatM& maxI, const FloatM& maxV, const FloatM& minI, const FloatM& minV, const FloatM& chanLimitI, const FloatM& chanLimitV):
		Task (task), MaxV(maxV), MaxI(maxI), Config(config),
		MinV(minV), MinI(minI), ChanLimitV(chanLimitV), ChanLimitI(chanLimitI)
	{   }
};

/// Task list for the UTL_VI_WAVEFORM_LOAD_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_WAVEFORM_LOAD_TASK_ENUM
{
    /// Task for the LoadWaveform statement
    UTL_VI_WAVEFORM_LOAD_TASK,
// @cond INTERNAL
    UTL_VI_WAVEFORM_LOAD_NUM
// @endcond
};

/// A structure for passing to the VI_PR_WAVEFORM_LOAD property.
struct UTL_VI_WAVEFORM_LOAD_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_VI_WAVEFORM_LOAD_TASK_ENUM Task;
    /// Waveform pointer
    UTL_DSP_WAVEFORM* Waveform;
    /// Waveform data
    const FloatM1D& Data;

    /// Constructor for UTL_VI_WAVEFORM_LOAD_TASK
    UTL_VI_WAVEFORM_LOAD_STRUCT (
        UTL_VI_WAVEFORM_LOAD_TASK_ENUM task,
        UTL_DSP_WAVEFORM* waveform,
        const FloatM1D& data)
        : Task(task), Waveform(waveform), Data(data) {}
};

/// Task list for the UTL_VI_WAVEFORM_DELETE_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_WAVEFORM_DELETE_TASK_ENUM
{
    /// Task for the DeleteWaveform statement
    UTL_VI_WAVEFORM_DELETE_TASK,
    /// Task for the DeleteAllWaveforms statement
    UTL_VI_WAVEFORM_DELETE_ALL_TASK,
// @cond INTERNAL
    UTL_VI_WAVEFORM_DELETE_NUM
// @endcond
};

/// A structure for passing to the VI_PR_WAVEFORM_DELETE property.
struct UTL_VI_WAVEFORM_DELETE_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_VI_WAVEFORM_DELETE_TASK_ENUM Task;
    /// Waveform pointer
    UTL_DSP_WAVEFORM* Waveform;

    /// Constructor for UTL_VI_WAVEFORM_DELETE_TASK
    UTL_VI_WAVEFORM_DELETE_STRUCT (
        UTL_VI_WAVEFORM_DELETE_TASK_ENUM task,
        UTL_DSP_WAVEFORM* waveform)
        : Task(task), Waveform(waveform) {}

    /// Constructor for UTL_VI_WAVEFORM_DELETE_ALL_TASK
    UTL_VI_WAVEFORM_DELETE_STRUCT (
        UTL_VI_WAVEFORM_DELETE_TASK_ENUM task)
        : Task(task), Waveform(NULL) {}
};

/// Task list for the UTL_VI_WAVEFORM_SETUP_READ_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_WAVEFORM_SETUP_READ_TASK_ENUM
{
    /// Task for the GetWaveformSampleRate statement
    UTL_VI_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK,
    /// Task for the GetWaveformRange statement
    UTL_VI_WAVEFORM_SETUP_READ_RANGE_TASK,
// @cond INTERNAL
    UTL_VI_WAVEFORM_SETUP_READ_NUM
// @endcond
};

/// A structure for passing to the VI_PR_WAVEFORM_SETUP_READ property.
struct UTL_VI_WAVEFORM_SETUP_READ_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_VI_WAVEFORM_SETUP_READ_TASK_ENUM Task;
    /// Waveform pointer
    const UTL_DSP_WAVEFORM* Waveform;
    /// Sample rate
    FloatM1D& SampleRate;
    /// Range
    FloatM1D& Range;

    /// Constructor for UTL_VI_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK and UTL_VI_WAVEFORM_SETUP_READ_RANGE_TASK
    UTL_VI_WAVEFORM_SETUP_READ_STRUCT (
        UTL_VI_WAVEFORM_SETUP_READ_TASK_ENUM task,
        const UTL_DSP_WAVEFORM* waveform,
        FloatM1D& sampleRate,
        FloatM1D& range);
};

/// Task list for the UTL_VI_TRANSIENTDETECT_SETUP_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_TRANSIENTDETECT_SETUP_TASK
{
    /// Task for the SetTransientLimits statement
	UTL_TRANSIENTDETECT_TASK,
    /// Task for the Enable/DisableTransientDetect statement
	UTL_TRANSIENTDETECT_ENABLE_TASK,
// @cond INTERNAL
 	UTL_TRANSIENTDETECT_NUM
// @endcond
};

/// A structure for passing to the VI_PR_TRANSIENTDETECT_SETUP property.
struct UTL_VI_TRANSIENTDETECT_SETUP_STRUCT : public UTL_GENERIC_STRUCT
{
    /// Task to execute
	UTL_VI_TRANSIENTDETECT_SETUP_TASK Task;
    /// Transient Detect type (V / I)
	const VIMeasureTypeS& VIMode;
    /// Transient Detect status ( high, low, both, none)
    const VITransientStatusS& LimMode;
    /// High limit value
    const FloatM1D& HighLimit;
    /// Low limit value
    const FloatM1D& LowLimit;
    /// Transient Detect Enabled/Disabled. Applicable only for the UTL_TRANSIENTDETECT_ENABLE_TASK
    const BoolS Enable;

    /// Constructor for UTL_TRANSIENTDETECT_TASK
    UTL_VI_TRANSIENTDETECT_SETUP_STRUCT (
		UTL_VI_TRANSIENTDETECT_SETUP_TASK task,
		const VIMeasureTypeS& viMode,
		const VITransientStatusS& limMode,
		const FloatM1D& highLimit,
		const FloatM1D& lowLimit)
		:
		Task( task ),
		VIMode( viMode ),
		LimMode( limMode ),
		HighLimit( highLimit ),
		LowLimit( lowLimit ),
		Enable(UTL_VOID)
		{}

	/// Constructor for UTL_TRANSIENTDETECT_ENABLE_TASK
	UTL_VI_TRANSIENTDETECT_SETUP_STRUCT (
		UTL_VI_TRANSIENTDETECT_SETUP_TASK task,
		const BoolS& enable)
		:
		Task( task ),
		VIMode( UTL_VOID ),
		LimMode( UTL_VOID ),
		HighLimit( UTL_VOID ),
		LowLimit( UTL_VOID ),
		Enable( enable )
		{}
};

enum UTL_VI_MANAGE_ALARM_TASK_ENUM
{
    UTL_VI_MANAGE_ALARM_ALTER_MASKING_TASK,
    UTL_VI_MANAGE_ALARM_GET_MASKING_TASK,
    UTL_VI_MANAGE_ALARM_GET_CONDITION_TASK,
    UTL_VI_MANAGE_ALARM_GET_DLOG_STR_TASK,
    UTL_VI_MANAGE_ALARM_DISPLAY_REPORT_TASK
};

struct UTL_VI_MANAGE_ALARM_STRUCT : public UTL_GENERIC_STRUCT
{
    // If the member variables of the type of reference to Non-const are not bound to any passed-in argument,
    //   they will be bound to the private DUMMY variable.
    //
    UTL_VI_MANAGE_ALARM_TASK_ENUM Task;
    //
    const VIAlarmsActionS& Action;
    //could be input or output, depend on the action
    UnsignedM1D& Mask;
    //could be input or output, depend on the action
    UnsignedM1D& Unmask;
    //
    const IntM1D& AlarmType;
    //
    UnsignedM1D& Conditions; 
    //
    StringM1D& Dlog; 
    //
    const UnsignedS& TestId;
    
    //for UTL_VI_MANAGE_ALARM_ALTER_MASKING_TASK and
    //    UTL_VI_MANAGE_ALARM_GET_MASKING_TASK
    UTL_VI_MANAGE_ALARM_STRUCT (UTL_VI_MANAGE_ALARM_TASK_ENUM task,
                                const VIAlarmsActionS& action,
                                UnsignedM1D& mask,
                                UnsignedM1D& unmask)
        : Task(task)
        , Action(action)
        , Mask(mask)
        , Unmask(unmask)
        , AlarmType(UTL_VOID)
        , Conditions(DummyUnsignedM1D)
        , Dlog(DummyStringM1D)
        , TestId(UTL_VOID)
    {   }

    //for UTL_VI_MANAGE_ALARM_GET_CONDITION_TASK
    UTL_VI_MANAGE_ALARM_STRUCT (UTL_VI_MANAGE_ALARM_TASK_ENUM task,
                                const VIAlarmsActionS& action,
                                const IntM1D& alarmType,
                                UnsignedM1D& conditionss)
        : Task(task)
        , Action(action)
        , Mask(DummyUnsignedM1D)
        , Unmask(DummyUnsignedM1D)
        , AlarmType(alarmType)
        , Conditions(conditionss)
        , Dlog(DummyStringM1D)
        , TestId(UTL_VOID)
    {   }

    //for UTL_VI_MANAGE_ALARM_GET_DLOG_STR_TASK
    UTL_VI_MANAGE_ALARM_STRUCT (UTL_VI_MANAGE_ALARM_TASK_ENUM task,
                                const VIAlarmsActionS& action,
                                const IntM1D& alarmType,
                                StringM1D& alarmDlog)
        : Task(task)
        , Action(action)
        , Mask(DummyUnsignedM1D)
        , Unmask(DummyUnsignedM1D)
        , AlarmType(alarmType)
        , Conditions(DummyUnsignedM1D)
        , Dlog(alarmDlog)
        , TestId(UTL_VOID)
    {   }

    //for UTL_VI_MANAGE_ALARM_DISPLAY_REPORT_TASK
    UTL_VI_MANAGE_ALARM_STRUCT (UTL_VI_MANAGE_ALARM_TASK_ENUM task,
                                const VIAlarmsActionS& action,
                                const UnsignedS& testId)
        : Task(task)
        , Action(action)
        , Mask(DummyUnsignedM1D)
        , Unmask(DummyUnsignedM1D)
        , AlarmType(UTL_VOID)
        , Conditions(DummyUnsignedM1D)
        , Dlog(DummyStringM1D)
        , TestId(testId)
    {   }

private:
    //static dummy variable for initializing the reference variable(s) and shouldn't be accessed 
    static UnsignedM1D DummyUnsignedM1D; 
    static StringM1D   DummyStringM1D;

};

/// A structure for passing clearAlarms mask and reading alarms (VI_PR_ALARM_STATUS property).
struct UTL_VI_READALARM_STRUCT : public UTL_GENERIC_STRUCT
{
    /// AlarmsToClear mask indicating what alarm Bits to clear
    const IntS& AlarmsToClear;
    /// Alarms read from the hardware
    IntM1D& Alarms;

    /// Constructor for UTL_VI_READALARM_STRUCT - return alarms results (VI_PR_ALARM_STATUS property).
    UTL_VI_READALARM_STRUCT (const IntS& alarmsToClear, IntM1D& alarms);
};

/// Task list for the UTL_VI_SLMS_SEQUENCE_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_VI_SLMS_SEQUENCE_TASK_ENUM {
    /// Task for the EndSequence statement
    UTL_VI_SEQUENCE_END_TASK,
    /// Task for Deletion of Sequence
    UTL_VI_SEQUENCE_DELETE_TASK,
    /// Task for Starting of Sequence execution
    UTL_VI_SEQUENCE_START_TASK,
    /// Task for Stop/Abort of Sequence execution
    UTL_VI_SEQUENCE_STOP_TASK
};

/// A structure for passing sequence task commands (VI_PR_SEQUENCE_CONTROL property).
struct UTL_VI_SLMS_SEQUENCE_STRUCT : public UTL_GENERIC_STRUCT {
    /// Task to execute
    const UTL_VI_SLMS_SEQUENCE_TASK_ENUM     Task;
    /// Sequence pointer
    const UTL_VI_SLMS_SEQUENCE*              Sequence;
    /// Flag to indicate whether error is encountered or not (defaults to ErrorStatus as false)
    bool                                     ErrorStatus;

    /// Constructor - saves the values
    UTL_VI_SLMS_SEQUENCE_STRUCT (const UTL_VI_SLMS_SEQUENCE_TASK_ENUM task, const UTL_VI_SLMS_SEQUENCE* sequence) : Task(task), Sequence(sequence), ErrorStatus(false) {
        // Intentionally kept blank
    }
    /// Set the error status (used by physical driver to notify error status back to generic driver)
    void SetErrorStatus(bool error) {
        ErrorStatus |= error;
    }
    /// Get the current error status
    bool GetErrorStatus() const {
        return ErrorStatus;
    }
};

/// A structure for passing sequenced leakage measurement system result commands (VI_PR_READ_LEAKAGE_RESULT property).
struct UTL_VI_SLMS_RESULT : public UTL_GENERIC_STRUCT {
    /// Result with leakage measurement information
    VILeakageResultStruct& Results;

    /// Constructor - saves the values
    UTL_VI_SLMS_RESULT (VILeakageResultStruct &result);
};
/// Task list for the UTL_VI_KELVIN_ALARM_SETUP_STRUCT structure
/** For backward compatibility add new enums to the end of the list. */
enum UTL_VI_KELVIN_ALARM_SETUP_TASK
{
  /// Task for the SetKelvinAlarmThreshold statement
  UTL_SET_KELVIN_ALARM_THRESHOLD_TASK,
// @cond INTERNAL
  UTL_VI_KELVIN_ALARM_SETUP_NUM
// @endcond
};

/// A structure for passing the kelvin alarm threshold voltages and getting
//  back the indicators of the operations result (VI_PR_KELVIN_ALARM_SETUP property).
struct UTL_VI_KELVIN_ALARM_SETUP_STRUCT : public UTL_GENERIC_STRUCT
{
  /// Task to execute
  UTL_VI_KELVIN_ALARM_SETUP_TASK Task;

  /// threshold values to be written to the hardware
  const FloatM1D& Vthreshold;

  /// Returns an indication if the thresholds were actually programmed.
  /** Pins that don't support programmable kelvin alarm thresholds will not fault but will return false. */
  BoolM1D& ReturnThresholdsProgrammed;    

  /// Constructor
  UTL_VI_KELVIN_ALARM_SETUP_STRUCT (
    UTL_VI_KELVIN_ALARM_SETUP_TASK task,
    const FloatM1D& threshold,
    BoolM1D& success)
    :
    Task( task ),
    Vthreshold( threshold ),
    ReturnThresholdsProgrammed( success )
    {}
};

/// A structure for passing to the VI_PR_TEST_KELVIN property.
//  return whether the connections are good or bad and the results of measurement voltage value (VI_PR_TEST_KELVIN property).
struct UTL_VI_TEST_KELVIN_STRUCT : public UTL_GENERIC_STRUCT
{
  VITestKelvinResultStruct& Results; // it contains kelvin test high/low result and the measured voltages.
  const FloatM2D& SimulatedMeasureVoltage; // optional user provided kelvin test high/low simulated measured voltages.
  const FloatM1D& Iforce;  // optional user provided FI value to be used to perform the test (UTL_VOID means use the default 10uA)
  const FloatM1D& Rload;   // optional user provided value for LB HF-GND path resistance
  const FloatS& SettlingDelay; // optional user provided value for settling time (if not UTL_VOID, overrides usage of active settling)
  const VITestKelvinPathS TestKelvinPath; // optional user provided kelvin test path to be used to perform the test (default is VI_TEST_KELVIN_DEFAULT)

  // Constructor for VI_PR_TEST_KELVIN
  UTL_VI_TEST_KELVIN_STRUCT (
      VITestKelvinResultStruct& results,
      const FloatM2D& simulatedMeasureVoltage,
      const FloatM1D& iforce,
      const FloatM1D& rload,
      const FloatS& settlingDelay,
      const VITestKelvinPathS testKelvinPath)
      :
      Results(results),
      SimulatedMeasureVoltage(simulatedMeasureVoltage),
      Iforce(iforce),
      Rload(rload),
      SettlingDelay(settlingDelay),
      TestKelvinPath(testKelvinPath) 
	  {}
};

struct UTL_VI_TEST_KELVIN_LIMITS_STRUCT : public UTL_GENERIC_STRUCT
{
    FloatM2D& LowLimit;
    FloatM2D& HighLimit;
    const FloatM1D& Iforce;
    const FloatM1D& Rload;
    const VITestKelvinPathS TestKelvinPath;

    UTL_VI_TEST_KELVIN_LIMITS_STRUCT (FloatM2D& lowLimit,
                                      FloatM2D& highLimit,
                                      const FloatM1D& iforce,
                                      const FloatM1D& rload,
                                      const VITestKelvinPathS testKelvinPath)
        :
        LowLimit(lowLimit),
        HighLimit(highLimit),
        Iforce(iforce),
        Rload(rload),
        TestKelvinPath(testKelvinPath) 
    {}
};

typedef EnumM1D<VI_TEST_KELVIN_PATH>    VITestKelvinPathM1D;

/// A structure for reading last TestKelvin information (VI_PR_READ_TEST_KELVIN_INFO property).
struct UTL_VI_READ_TEST_KELVIN_INFO_STRUCT : public UTL_GENERIC_STRUCT
{
  FloatM1D& LastIforce;   // values returned to caller
  FloatM1D& LastRload;
  FloatM1D& LastSettlingDelay;
  VITestKelvinPathM1D& LastTestKelvinPath;
  FloatM1D& LastResultMVHighLow;
  FloatM1D& LastResultMVHigh;
  TMResultM1D& LastResultHigh;
  TMResultM1D& LastResultLow;
  FloatM1D& LastTimeStamp;

  /// Constructor for UTL_VI_READ_TEST_KELVIN_INFO_STRUCT
  UTL_VI_READ_TEST_KELVIN_INFO_STRUCT (
        FloatM1D& lastIforce,
        FloatM1D& lastRload,
        FloatM1D& lastSettlingDelay,
        VITestKelvinPathM1D& lastTestKelvinPath,
        FloatM1D& lastResultMVHighLow,
        FloatM1D& lastResultMVHigh,
        TMResultM1D& lastResultHigh,
        TMResultM1D& lastResultLow,
        FloatM1D& lastTimeStamp)
        :
        LastIforce(lastIforce),
        LastRload(lastRload),
        LastSettlingDelay(lastSettlingDelay),
        LastTestKelvinPath(lastTestKelvinPath),
        LastResultMVHighLow(lastResultMVHighLow),
        LastResultMVHigh(lastResultMVHigh),
        LastResultHigh(lastResultHigh),
        LastResultLow(lastResultLow),
        LastTimeStamp(lastTimeStamp)
     { }
};

/// Task list for the UTL_VI_READ_POWER_STRUCT structure
/** For backward compatibility add new enums to the end of the list. */
enum UTL_VI_READ_POWER_TASK
{
  /// Task for the UTL_VI_READ_POWER property
  UTL_VI_READ_POWER_BOARD_INFO_TASK,
  UTL_VI_READ_POWER_CHAN_INFO_TASK,
  UTL_VI_READ_CHAN_LAST_MVMI_TASK,
  UTL_VI_READ_POWER_CHAN_QUAD_A_TASK,
  UTL_VI_READ_POWER_CHAN_QUAD_B_TASK,
// @cond INTERNAL
  UTL_VI_READ_POWER_TASK_NUM
// @endcond
};

/// A structure for reading power information (VI_PR_READ_POWER property).
struct UTL_VI_READ_POWER_STRUCT : public UTL_GENERIC_STRUCT
{
  /// Task to execute
  UTL_VI_READ_POWER_TASK Task;

  FloatM1D& PowerUsed;   // values returned to caller
  FloatM1D& PowerLimit;
  FloatM1D& LastMV;
  FloatM1D& LastMI;
  FloatM1D& LastMVD;

  /// Constructor for UTL_VI_READ_POWER_BOARD_INFO_TASK
  UTL_VI_READ_POWER_STRUCT (
      UTL_VI_READ_POWER_TASK task,
      FloatM1D& powerUsed,
      FloatM1D& powerLimit)
      :
      Task( task ),
      PowerUsed( powerUsed ),
      PowerLimit( powerLimit ),
	  LastMV( UTL_VOID ),
	  LastMI( UTL_VOID ),
	  LastMVD( UTL_VOID )
    { }

  /// Constructor for UTL_VI_READ_POWER_CHAN_INFO_TASK
  UTL_VI_READ_POWER_STRUCT (
      UTL_VI_READ_POWER_TASK task,
      FloatM1D& powerUsed)
      :
      Task( task ),
      PowerUsed( powerUsed ),
      PowerLimit( UTL_VOID ),
	  LastMV( UTL_VOID ),
	  LastMI( UTL_VOID ),
	  LastMVD( UTL_VOID )
  { }

  /// Constructor for UTL_VI_READ_LAST_MVMI_CHAN_INFO_TASK.
  //  Need to pass more than 2 arguments otherwise confilicts with constructor above.
  UTL_VI_READ_POWER_STRUCT (
      UTL_VI_READ_POWER_TASK task,
      FloatM1D& powerUsed,
      FloatM1D& powerLimit,
      FloatM1D& lastMV,
	  FloatM1D& lastMI)
      :
      Task( task ),
      PowerUsed( powerUsed ),
      PowerLimit( powerLimit ),
	  LastMV( lastMV ),
	  LastMI( lastMI ),
	  LastMVD( UTL_VOID )
  { }

  /// Constructor to get the last differential voltage or last single-ended voltage.
  UTL_VI_READ_POWER_STRUCT (
      UTL_VI_READ_POWER_TASK task,
      FloatM1D& powerUsed,
      FloatM1D& powerLimit,
      FloatM1D& lastMV,
	  FloatM1D& lastMI,
	  FloatM1D& lastMVD)
      :
      Task( task ),
      PowerUsed( powerUsed ),
      PowerLimit( powerLimit ),
	  LastMV( lastMV ),
	  LastMI( lastMI ),
	  LastMVD( lastMVD )
  { }
};

/// Task list for the UTL_VI_READ_WAVEFORM_MEASURE_STRUCT structures
/** For backward compatibility add new enums to the end of the list. */
enum UTL_VI_WAVEFORM_MEASURE_TASK
{
    UTL_VI_READ_WAVEFORM_MEASURE_TASK,      ///< Task for the ReadWaveformMeasure statement

// @cond INTERNAL
    UTL_VI_READ_WAVEFORM_MEASURE_NUM
// @endcond
};

/// A structure for passing to the VI_PR_READ_MEASURE_WAVEFORM property.
struct UTL_VI_READ_WAVEFORM_MEASURE_STRUCT: public UTL_GENERIC_STRUCT
{
    const UTL_VI_WAVEFORM_MEASURE_TASK Task; ///< Task to execute
    FloatS& DataSampleRate;                   ///< Return sampling rate of the measure waveform
    FloatM2D& Waveform;                       ///< Return per-pin time sampled waveform

    UTL_VI_READ_WAVEFORM_MEASURE_STRUCT(UTL_VI_WAVEFORM_MEASURE_TASK task, FloatS& iDataSampleRate, FloatM2D& iWaveform);

    virtual ~UTL_VI_READ_WAVEFORM_MEASURE_STRUCT()
    { /* Intentionally left blank */ }
};

//#define USE_UTL_VI_CFM_TRIGGER_SUPPORT

enum UTL_VI_CFM_SETUP_CHANGED {
	CFM_SETUP_UNCHANGED     =  0x0000,
	CFM_CONNECT_NEEDED      =  0x0001,
	CFM_GATE_ON_NEEDED      =  0x0002,
	CFM_MEAS_SETUP_NEEDED   =  0x0004,
	CFM_FORCE_SETUP_NEEDED  =  0x0008,
	CFM_SETUP_NEEDED        = (CFM_FORCE_SETUP_NEEDED | CFM_MEAS_SETUP_NEEDED | CFM_GATE_ON_NEEDED | CFM_CONNECT_NEEDED),
	CFM_FORCE_TYPE          =  0x8000,
	CFM_FORCE_VALUE         =  0x4000,
	CFM_FORCE_RANGE         =  0x2000,
	CFM_CLAMP_MAX           =  0x1000,
	CFM_CLAMP_MIN           =  0x0800,
	CFM_MEAS_TYPE           =  0x0400,
	CFM_MEAS_RANGE          =  0x0200,
	CFM_MEAS_SAMPLES        =  0x0100,
// Potential future bit usage
//  CFM_MEAS_FILTER         =  0x0080,
//  CFM_MEAS_RATE           =  0x0040,
//  CFM_MEAS_SAMPLE_AVG_CNT =  0x0020,
};

enum UTL_VI_CFM_SETUP_ACTIONS {
	CFM_SETUP_NOT_NEEDED = 0x00,
	CFM_DISABLE_FORCE    = 0x01,
	CFM_SETUP_FORCE      = 0x02,
	CFM_SETUP_MEASURE    = 0x04,
	CFM_CONNECT          = 0x08,
	CFM_ENABLE_FORCE     = 0x10,
	CFM_GATE_ON          = 0x20,
};

/// Task list for the UTL_VI_CFM_STRUCT structure
/** For backward compatibility add new enums to the end of the list. */
enum UTL_VI_CFM_TASK
{
  /// Task for the UTL_VI_CFM_STRUCT property
  UTL_VI_CFM_SETUP_AND_START_TASK,
  UTL_VI_CFM_DISCONNECT_TASK,
#ifdef USE_UTL_VI_CFM_TRIGGER_SUPPORT
  UTL_VI_CFM_SETUP_AND_ARM_TASK,
  UTL_VI_CFM_READ_AND_DISCONNECT_TASK,
#endif
// @cond INTERNAL
  UTL_VI_CFM_TASK_NUM
// @endcond
};

/// A structure for efficiently performing Connect, Force and Measure actions (VI_PR_CFM property).
struct UTL_VI_CFM_STRUCT : public UTL_GENERIC_STRUCT
{
  UTL_VI_CFM_TASK           Task;  // Task to execute
  const VI_FORCE_TYPE       ForceType;
  const double              ForceValue;
  const double              ForceRange;
  const double              ClampMax;
  const double              ClampMin;
  const unsigned            Samples;
#ifdef USE_UTL_VI_CFM_TRIGGER_SUPPORT
  const unsigned            SamplesAverageCount;
#endif
  const VI_MEASURE_TYPE     MeasType;
#ifdef USE_UTL_VI_CFM_TRIGGER_SUPPORT
  const VI_MEASURE_MODE     MeasMode;
#endif
  const double              MeasRange;
  const double              SettlingTime;
  const VI_CONNECT_SEQUENCE ConnectSequence;
#ifdef USE_UTL_VI_CFM_TRIGGER_SUPPORT
  const VI_TRIGGER_TYPE     MeasTriggerType;
  const StringS&            SyncRef;
#endif

  /// Constructor for UTL_VI_CFM_SETUP_AND_START_TASK
  UTL_VI_CFM_STRUCT (
      UTL_VI_CFM_TASK           task,  // Task to execute
      const VI_FORCE_TYPE       forceType,
      const double              forceValue,
      const double              forceRange,
      const double              clampMax,
      const double              clampMin,
      const VI_MEASURE_TYPE     measType,
#ifdef USE_UTL_VI_CFM_TRIGGER_SUPPORT
      const VI_MEASURE_MODE     measMode,
#endif
      const double              measRange,
      const unsigned            samples,
#ifdef USE_UTL_VI_CFM_TRIGGER_SUPPORT
      const unsigned            samplesAverageCount,
#endif
      const double              settlingTime,
      const VI_CONNECT_SEQUENCE connectSequence
  )
      :
      Task               ( task ),
      ForceType          ( forceType ),
      ForceValue         ( forceValue ),
      ForceRange         ( forceRange ),
      ClampMax           ( clampMax ),
      ClampMin           ( clampMin ),
      MeasType           ( measType ),
#ifdef USE_UTL_VI_CFM_TRIGGER_SUPPORT
      MeasMode           ( measMode ),
#endif
      MeasRange          ( measRange ),
      Samples            ( samples ),
#ifdef USE_UTL_VI_CFM_TRIGGER_SUPPORT
      SamplesAverageCount( samplesAverageCount ),
#endif
      SettlingTime       ( settlingTime ),
#ifdef USE_UTL_VI_CFM_TRIGGER_SUPPORT
      ConnectSequence    ( connectSequence ),
      MeasTriggerType    ( VI_TRIGGER_START ),
      SyncRef            ( UTL_VOID ),
#else
      ConnectSequence    ( connectSequence )
#endif
    { }

  /// Constructor for UTL_VI_CFM_DISCONNECT_TASK
  UTL_VI_CFM_STRUCT ( )
      :
      Task( UTL_VI_CFM_DISCONNECT_TASK ),
      // All of the following values are not critical for the disconnect task;
      // just initializing the data members to avoid ValGrind errors
      ForceType          ( VI_FORCE_R ),
      ForceValue         ( 0.0 ),
      ForceRange         ( 0.0 ),
      ClampMax           ( 0.0 ),
      ClampMin           ( 0.0 ),
      MeasType           ( VI_MEASURE_UNDEFINED ),
#ifdef USE_UTL_VI_CFM_TRIGGER_SUPPORT
      MeasMode           ( VI_MEASURE_AVERAGE ),
#endif
      MeasRange          ( 0.0 ),
      Samples            ( 0 ),
#ifdef USE_UTL_VI_CFM_TRIGGER_SUPPORT
      SamplesAverageCount( 0 ),
#endif
      SettlingTime       ( 0.0 ),
#ifdef USE_UTL_VI_CFM_TRIGGER_SUPPORT
      ConnectSequence    ( VI_DISCONNECT_AFTER ),
      MeasTriggerType    ( VI_TRIGGER_START ),
      SyncRef            ( UTL_VOID )
#else
      ConnectSequence    ( VI_DISCONNECT_AFTER )
#endif
  { }
};

/// A structure for passing to the VI_PR_CALIBRATION property.
typedef UTL_CALIBRATION_STRUCT<VICalibrationTypeS> UTL_VI_CALIBRATION_STRUCT;

/// GDT class for use in VI drivers 
class UTL_VI_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
public:

    /// Constructor
	UTL_VI_GDT_Instrument( int hw_type ) : UTL_GDT_INSTRUMENT( VI_GDT_NAME, hw_type )
	{ 
	}

    /// Destructor
	virtual ~UTL_VI_GDT_Instrument()
	{ }

    /// Initializes the GDT properties.
	int		Initialize		( void );
    /// Updates the GDT properties from the hardware.
	void	GetProperties	( const PinML& pins );
    /// Checks for interrelated GDT properties upon user interaction.
	void	CheckProperties	( const PinM&  pin );
	/// Updates the hardware from the GDT properties.
    void	ApplyProperties	( const PinM&  pin );
    /// Executes a GDT operation.
	void	DoOperation		( const PinML& pins, int operation );

    /// Loads the enumerations and the panel XMLs. 
    /** Must be implemented in derived classes. */
	virtual	void 	InitializeSpecific( void );

	virtual	bool	MeasurementInProgress( void ) { return false; }

private:

	void GetWaveformProperties(const PinML& pins);
	
	//hsio support ------------------------
	struct serdesPinPair
	{
		serdesPinPair() : 
			i_idxPinP(-1), 
			i_idxPinN(-1), 
			str_pinNameP(),
			str_pinNameN()
		{}
		int i_idxPinP;
		int i_idxPinN;
		std::string str_pinNameP;
		std::string str_pinNameN;
	};
	void TiePins(const PinML& pins);
	bool GetTiedPin( const char* strPin,  const char*& strTiedPin, bool& bPinType, bool& bTiedPinType);
	int GetTiedPinIdx( const char* strPin, bool& bTiedPinIsP);
	int GetPinIdx( const char* strPin);
	std::map<int, int> mapPinPair;
	std::map<int, int> mapPinIdPair;
	std::map<int, serdesPinPair> mapPinPairs;
	//----------------------------------------

protected :

// @cond INTERNAL
	//
	//	measure types
	//
	StringS1D 	measureTypes;

	//hsio ppmu support
	VIForceTypeM1D	viSerdesForceType;
	FloatM1D viSerdesVcom;
	FloatM1D viSerdesVref;
	IntM1D	viSerdesMeasType;
// @endcond
};

/// VI GDT property IDs.
/** For backwards compatability add new enums to the end of the list. */
enum VI_GDT_PR
{
	//	force GDT properties
	//
	VI_GDT_PR_FORCE_TYPE,						//	0
	VI_GDT_PR_VFORCE,
	VI_GDT_PR_VFORCE_RANGE,
	VI_GDT_PR_VFORCE_RELAY,
	VI_GDT_PR_IFORCE,
	VI_GDT_PR_IFORCE_RANGE,			
	VI_GDT_PR_IFORCE_RELAY,
	
	//hsio ----------------------
	VI_SERDES_GDT_PR_PPMU_CONNECT,
	VI_SERDES_GDT_PR_FORCE_TYPE,
	VI_SERDES_GDT_PR_CONNECT_RELAY_P,
	VI_SERDES_GDT_PR_CONNECT_RELAY_N,
	VI_SERDES_GDT_PR_P_OR_N,
	VI_SERDES_GDT_PR_VCOM,
	VI_SERDES_GDT_PR_VREF,
	VI_SERDES_GDT_PR_DCL_STATE,
	VI_SERDES_GDT_PR_PPMU_STATE,		
	VI_SERDES_GDT_PR_PPMU_OPPOSITE_STATE,
	VI_SERDES_GDT_PR_VCOM_STATE,
	VI_SERDES_GDT_PR_COUP_RELAY_P,
	VI_SERDES_GDT_PR_COUP_RELAY_N,
	//---------------------------

	//	clamp GDT properties
	//
	VI_GDT_PR_VCLAMP_MAX,
	VI_GDT_PR_VCLAMP_MIN,
	VI_GDT_PR_ICLAMP_MAX,
	VI_GDT_PR_ICLAMP_MIN,
	VI_GDT_PR_VCLAMP_MAX_RELAY,
	VI_GDT_PR_VCLAMP_MIN_RELAY,
	VI_GDT_PR_ICLAMP_MAX_RELAY,
	VI_GDT_PR_ICLAMP_MIN_RELAY,

	//	measure GDT properties
	//
	VI_GDT_PR_MEASURE_VALUE,
	VI_GDT_PR_LAST_MEASURE_TYPE,
	VI_GDT_PR_MEASURE_TYPE,
	VI_GDT_PR_MEASURE_MODE,		//	average or samples
	VI_GDT_PR_MEASURE_METHOD,	//	serial or parallel
	VI_GDT_PR_MEASURE_VRANGE,
	VI_GDT_PR_MEASURE_VRELAY,
	VI_GDT_PR_MEASURE_HI_VRELAY,
	VI_GDT_PR_MEASURE_LO_VRELAY,
	VI_GDT_PR_MEASURE_IRANGE,
	VI_GDT_PR_MEASURE_IRELAY,
	VI_GDT_PR_MEASURE_SAMPLES,
	VI_GDT_PR_MEASURE_AVERAGE_COUNT,
	VI_GDT_PR_MEASURE_DELAY,
	VI_GDT_PR_MEASURE_FILTER_TYPE,
	VI_GDT_PR_MEASURE_FILTER_FREQ,
	VI_GDT_PR_MEASURE_SIMULATED_VALUE,
	VI_GDT_PR_MEASURE_COUNT,

	//	connect GDT properties
	//
	VI_GDT_PR_CONNECT_PATH,
	VI_GDT_PR_CONNECT_MODE,
	VI_GDT_PR_CONNECT_MODE_HS,
	VI_GDT_PR_CONNECT_MODE_LS,	
    VI_GDT_PR_CONNECT_MODE_MS,
    VI_GDT_PR_CONNECT_STATE_MS,

	VI_GDT_PR_CONNECT_DUT_INPUT_RELAY,
	VI_GDT_PR_CONNECT_ALT_INPUT_RELAY,
	VI_GDT_PR_CONNECT_ABUS_FORCE_RELAY,
	VI_GDT_PR_CONNECT_DUT_FORCE_RELAY,
	VI_GDT_PR_CONNECT_LOOPBACK_RELAY,

	VI_GDT_PR_CONNECT_REMOTE_HIZ_RELAY,	
	VI_GDT_PR_CONNECT_LOCAL_SENSE_RELAY,
	VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY,
	VI_GDT_PR_CONNECT_ABUS_SENSE_RELAY,

	VI_GDT_PR_CONNECT_DZ_RELAY,
	VI_GDT_PR_CONNECT_GROUND_RELAY,
	VI_GDT_PR_CONNECT_OUTPUT_ON_OFF_SWITCH,

    VI_GDT_PR_GUARD_DISCONNECT_MODE,

	VI_GDT_PR_GATE_STATE,					
	VI_GDT_PR_GATE_MODE,
	VI_GDT_PR_GATE_TIME,

	VI_GDT_PR_DCL_RELAY,
	VI_GDT_PR_COMBO_DCL_RELAY,
	VI_GDT_PR_COMBO_PPMU_RELAY,
	VI_GDT_PR_DUT_RELAY,
	VI_GDT_PR_DCL_STATE,
	VI_GDT_PR_PPMU_STATE,
	
	//	compensation GDT properties
	//
	VI_GDT_PR_COMP_BW_FREQ,
	VI_GDT_PR_COMP_BW_TYPE,
	VI_GDT_PR_COMP_BW_CLOAD,				

	//	ripple GDT properties
	//
	VI_GDT_PR_RIPPLE_PATH,
	VI_GDT_PR_RIPPLE_MODE,
	VI_GDT_PR_RIPPLE_GAIN,
	VI_GDT_PR_RIPPLE_RELAY,

	//	rails GDT properties
	//
	VI_GDT_PR_RAILS_MODE,					
	VI_GDT_PR_RAILS_UPPER,
	VI_GDT_PR_RAILS_LOWER,
	VI_GDT_PR_RAILS_AUTO_ENABLED,

	//	syncref properties
	//
	VI_GDT_PR_SRC_TRIG_START_STATE,
	VI_GDT_PR_SRC_TRIG_START_SYNCREF,
	VI_GDT_PR_SRC_TRIG_STEP_STATE,			
	VI_GDT_PR_SRC_TRIG_STEP_SYNCREF,
	VI_GDT_PR_SRC_TRIG_GATE_STATE,
	VI_GDT_PR_SRC_TRIG_GATE_SYNCREF,
	VI_GDT_PR_MEAS_TRIG_START_STATE,
	VI_GDT_PR_MEAS_TRIG_START_SYNCREF,	
	VI_GDT_PR_MEAS_TRIG_STEP_STATE,
	VI_GDT_PR_MEAS_TRIG_STEP_SYNCREF,
	VI_GDT_PR_MEAS_TRIG_DELAY,

	//	waveform GDT properties
	//
	VI_GDT_PR_WAVEFORM_NAME,
	VI_GDT_PR_WAVEFORM_SAMPLES,
	VI_GDT_PR_WAVEFORM_STATUS,			

	//	misc properties
	//
	VI_GDT_PR_CONNECT_MS,
	VI_GDT_PR_SWITCH_MODE,

	//	alarm GDT properties
	//
	VI_GDT_PR_ALARM_MAX_CLAMP,
	VI_GDT_PR_ALARM_MIN_CLAMP,
	VI_GDT_PR_ALARM_CLAMP,			
	VI_GDT_PR_ALARM_DUTY_CYCLE,
	VI_GDT_PR_ALARM_GATE,
	VI_GDT_PR_ALARM_UNDER_CURRENT,
	VI_GDT_PR_ALARM_OVER_TEMP,

	//	config GDT properties
	//
	VI_GDT_PR_CONFIG_MODE,				
	VI_GDT_PR_CONFIG_MAXV,
	VI_GDT_PR_CONFIG_MAXI,

	//	other waveform GDT properties
	//
	VI_GDT_PR_COMP_BW_T1,
	VI_GDT_PR_COMP_BW_T2,
	VI_GDT_PR_COMP_BW_GAIN,				
	VI_GDT_PR_COMP_AMMETER,

	//	other compensation properties
	//
	VI_GDT_PR_WAVEFORM_TYPE,
	VI_GDT_PR_WAVEFORM_FORCE_TYPE,
	VI_GDT_PR_WAVEFORM_FORCE_VRANGE,
	VI_GDT_PR_WAVEFORM_FORCE_IRANGE,	
	VI_GDT_PR_WAVEFORM_SAMPLE_RATE,	
	VI_GDT_PR_WAVEFORM_LOOP_COUNT,
	VI_GDT_PR_WAVEFORM_START_OFFSET,
	VI_GDT_PR_WAVEFORM_NUM_SAMPLES,

	VI_GDT_PR_WAVEFORM_SINE_FREQ,			
	VI_GDT_PR_WAVEFORM_SINE_PHASE,
	VI_GDT_PR_WAVEFORM_SINE_AMP,
	VI_GDT_PR_WAVEFORM_SINE_OFFSET,

	VI_GDT_PR_WAVEFORM_RAMP_START_LEVEL,
	VI_GDT_PR_WAVEFORM_RAMP_STOP_LEVEL,		

	VI_GDT_PR_WAVEFORM_TRIANGLE_START_LEVEL,
	VI_GDT_PR_WAVEFORM_TRIANGLE_PEAK_LEVEL,

	//	general GDT properties
	//
	VI_GDT_PR_TIMEOUT,
	VI_GDT_PR_DUTY_CYCLE_CREDIT,
	VI_GDT_PR_SOURCE,					
	VI_GDT_PR_ACCURACY,	
	VI_GDT_PR_OUTPUT_RESISTANCE_VALUE,
	VI_GDT_PR_CHARGE_WAIT_THRESHOLD,

    //  new relays for guard
    VI_GDT_PR_GUARD_FORCE_RELAY,
    VI_GDT_PR_GUARD_GROUND_RELAY,

    //  new alarms
    VI_GDT_PR_ALARM_MEASURE_OVERFLOW,
    VI_GDT_PR_ALARM_MEASURE_UNDERFLOW,

	VI_GDT_PR_CONNECT_VM_SENSE_RELAY,
	VI_GDT_PR_CONNECT_VM_SWITCH,
	VI_GDT_PR_ALARM_TRANSIENT_HILIMIT,
	VI_GDT_PR_ALARM_TRANSIENT_LOLIMIT,

	//	config GDT properties
	//
	VI_GDT_PR_TRANSIENT_ENABLED,	// On / Off
	VI_GDT_PR_TRANSIENT_TYPE,		// V / I
	VI_GDT_PR_TRANSIENT_MODE,		// Hi / Lo / Both
	VI_GDT_PR_TRANSIENT_HILIMIT,	// Value
	VI_GDT_PR_TRANSIENT_LOLIMIT,	// Value

	VI_GDT_PR_LED_TIMEOUT,			// new misc property
	VI_GDT_PR_KELVIN_THRESHOLD,
	VI_GDT_PR_ALARM_KELVIN_HIGH,
	VI_GDT_PR_ALARM_KELVIN_LOW,
	VI_GDT_PR_ALARM_TRIGGER,

	//	how many GDT properties are there
	//
	VI_GDT_PR_NUMBER	

};

/// VI GDT operation IDs.
/** For backwards compatability add new enums to the end of the list. */
enum VI_GDT_OP
{
	//	general GDT operations
	//
	VI_GDT_OP_INITIALIZE,
	VI_GDT_OP_ENABLE_AUTO_RAILS,
	VI_GDT_OP_CONFIG_INDEPENDENT,
	VI_GDT_OP_READ_ALARMS,

	//	compensation GDT operations
	//
	VI_GDT_OP_COMP_SET_DEF_BW,
	VI_GDT_OP_COMP_SET_AMMETER,

	//	measure GDT operations
	//
	VI_GDT_OP_MEASURE_INITIALIZE,
	VI_GDT_OP_MEASURE_CLEAR,
	VI_GDT_OP_MEASURE_START,
	VI_GDT_OP_MEASURE,
	VI_GDT_OP_MEASURE_READ_AVE,
	VI_GDT_OP_MEASURE_READ_GANG,
	//	VI_GDT_OP_MEASURE_V_AVE,
	//	VI_GDT_OP_MEASURE_I_AVE,
	//	VI_GDT_OP_MEASURE_COUNT,
	//	VI_GDT_OP_MEASURE_VDIFF_AVE,
	//	VI_GDT_OP_MEASURE_START_DIFF,

	//	waveform GDT operations
	//
	VI_GDT_OP_WAVEFORM_LOAD,
	VI_GDT_OP_WAVEFORM_START,
	VI_GDT_OP_WAVEFORM_STOP,
	VI_GDT_OP_WAVEFORM_CLEAR,
	VI_GDT_OP_WAVEFORM_DELETE,
	VI_GDT_OP_WAVEFORM_DELETE_ALL,

	//hsio vi support
	VI_SERDES_GDT_OP_MEASURE,
	//
	
	//	how many GDT operations are there
	//
	VI_GDT_OP_NUMBER

};

/// VI GDT pannels.
enum VI_GDT_PANEL
{
    /// Main VI GDT panel
	VI_GDT_PANEL_MAIN,
    /// Secondary VI GDT panel
	VI_GDT_PANEL_SECONDARY
};

/// VI GDT graphic tags
enum VI_GDT_GRAPHIC_TAG
{
	VI_GDT_TAG_TEXT1,
	VI_GDT_TAG_BOX1,
	VI_GDT_TAG_LINE1
};

}//namespace

