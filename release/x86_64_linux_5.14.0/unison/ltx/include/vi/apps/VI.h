#pragma once
/*************************************************************************\
* (c) Copyright 2007-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VI.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The generic DC power (VI) instrument driver defines the APIs for all the VI physical instrument drivers.
// The strategy is to have the generic driver provide the superset of all VI functions, and have the physical
// drivers ignore APIs that they cannot support.
// This module implements a set of VI properties that represent atomic parameters to a VI instrument,
// and a set of APIs that breakdown a users function into property values.  The physical driver then builds
// a hardware manipulation APIs from the properties.
// The scheme allows for a totally general mapping from user generic APIs to physical APIs (whatever they might be).
//
// IMPLEMENTATION:
// Data classes:
// VI_PR is the set of VI properties which represent the values that define the state of any VI pin.
// VI parameter enums which work with the generic APIs.
// UTL_VI class contains the API for unison users.
//
// 2007-11-15 kps
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "UnisonVars.h"
#include "GlobalEnums.h"
#include "UnisonDriversCommon.h"

namespace UTL
{
// moved to VI_PR /vobs/idrivers/include/user/VISupport.h





enum VI_CONSTR
    {
	VI_CONSTR_VFORCE,       /* force voltage range (FloatS1D) */
	VI_CONSTR_IFORCE,       /* force current range (FloatS1D) */
	VI_CONSTR_VCLAMP_MAX,   /* upper voltage clamp range (FloatS1D) */
	VI_CONSTR_VCLAMP_MIN,   /* lower voltage clamp range (FloatS1D) */
	VI_CONSTR_ICLAMP_MAX,   /* upper current clamp range (FloatS1D) */
	VI_CONSTR_ICLAMP_MIN,   /* lower current clamp range (FloatS1D) */
	VI_CONSTR_VMEASURE,     /* measure voltage range (FloatS1D) */
	VI_CONSTR_IMEASURE,     /* measure current range (FloatS1D) */
	VI_CONSTR_MEASURE_SAMPLES,  /* measure samples (UnsignedS1D) */
	VI_CONSTR_MEASURE_DELAY,  /* measure delay (FloatS1D) */
	VI_CONSTR_MEASURE_TRIGGER_DELAY,  /* measure trigger delay (FloatS1D) */
	VI_CONSTR_GATE_TIME,    /* gate on-time (FloatS1D) */
	VI_CONSTR_RIPPLE_GAIN,  /* ripple gain (FloatS1D) */
	VI_CONSTR_CLOAD,        /* load capacitance (FloatS1D) */
	VI_CONSTR_RLOAD,        /* load resistance (FloatS1D)(deprecated) */
	VI_CONSTR_COMP_T1,      /* bulk capacitance time constant (FloatS1D) */
	VI_CONSTR_COMP_T2,      /* integrator time constant (FloatS1D) */
	VI_CONSTR_COMP_GAIN,    /* loop gain (FloatS1D) */
	VI_CONSTR_CONFIG_V,    /* maximum voltage for the channel/ganged channels (FloatS1D) */
	VI_CONSTR_CONFIG_I,    /* maximum current for the channel/ganged channels (FloatS1D) */
	VI_CONSTR_WAVEFORM_SAMPLE_RATE, /* waveform sample rate (FloatS1D) */
	VI_CONSTR_WAVEFORM_LOOP_COUNT,  /* waveform loop count (UnsignedS1D) */
	VI_CONSTR_WAVEFORM_SAMPLES,     /* waveform samples (UnsignedS1D) */
	VI_CONSTR_CHARGE_WAIT_THRESHOLD, /* charge wait threshold (FloatS1D) */
	VI_CONSTR_BANDWIDTH_FREQUENCY, /* voltage loop bandwidth (FloatS1D) */
	VI_CONSTR_KELVIN_ALARM_THRESHOLD, /* kelvin alarm threshold voltage (FloatS1D) */
	VI_CONSTR_TRANSIENT_VOLTAGE, /* transient detect voltage (FloatS1D) */
	VI_CONSTR_TRANSIENT_CURRENT, /* transient detect current (FloatS1D) */
	// @cond INTERNAL
	VI_CONSTR_NUM
	// @endcond
};

// VI parameter enums for user APIs.
    enum VI_CONFIG_MODE
    {
        VI_CONFIG_PULSED,          /* Configuration is for a pulsed force current */
        VI_CONFIG_CONTINUOUS       /* Configuration is for a continuous force current */
    };

    enum VI_CONNECT_PATH
    {
        VI_TO_DUT,                 /* VI connected to the DUT */
        VI_TO_ABUS,                /* VI connected to the Analog Bus line(s) supported by the hardware */
        VI_LOOPBACK,               /* VI connected to loopback path (used for Multiwave PPMU current measure) */
        VI_DISCONNECTED            /* VI disconnected */
    };

    enum VI_CONNECT_MODE
    {
        VI_MODE_LOCAL,             /* Local sense */
        VI_MODE_REMOTE,            /* Remote sense */
        VI_MODE_REMOTE_HIZ,        /* High-impedance remote sense */
        VI_MODE_VM,                /* Voltmeter on the remote sense lines */
        VI_MODE_THROUGH,           /* For HDVI and PMVI<sub>x</sub>, close both sense and force loop relays. For VS1K, this is used
                                       to connect the ALT path, passing the DUT pin through to another instrument. */
        VI_MODE_DISCHARGE          /* Discharge mode */
    };

    enum VI_CONNECT_MS_MODE
    {
        VI_CONNECT_MS_HS,          /* Connect only the high measure sense input */
        VI_CONNECT_MS_LS,          /* Connect only the low measure sense input */
        VI_CONNECT_MS_BOTH         /* Connect both high and low measure sense inputs */
    };

    enum VI_REMOTE_SENSE_MODE {
        VI_REMOTE_SENSE_NONE,     /* Disconnected high and low sides of the remote sense inputs of the port. */ 
        VI_REMOTE_SENSE_HS,       /* Connected high side and disconnected low side of the remote sense inputs of the port. */
        VI_REMOTE_SENSE_LS,       /* Connected low side and disconnected high side of the remote sense inputs of the port. */
        VI_REMOTE_SENSE_BOTH,     /* Connected high and low sides of the remote sense inputs of the port. */
        VI_REMOTE_SENSE_DEFAULT,  /* Remote sense inputs of the port set to the default mode of the instrument. */
    };

    enum VI_GUARD_MODE
    {
        VI_GUARD_FLOATING,         /* Guard is floating. */
        VI_GUARD_GROUNDED,         /* Guard is connected to ground. */
        VI_GUARD_DRIVEN            /* Guard is driven along with force voltage. */
    };

    enum VI_SWITCH_MODE
    {
        VI_SWITCH_AUTO,            /* Let the driver control the switch sequence. */
        VI_SWITCH_HOT              /* Switch relays under operating conditions */
    };

    enum VI_GATE_STATE
    {
        VI_GATE_ON,                /* Gate on */
        VI_GATE_OFF_LOZ,           /* Gate off, low-impedance mode */
        VI_GATE_OFF_HIZ            /* Gate off, high-impedance mode */
    };

    enum VI_GATE_MODE
    {
        VI_GATE_AUTO_OFF,          /* Gate off at critical event. */
        VI_GATE_NO_AUTO_OFF,       /* Don't gate off automatically. */
        VI_GATE_TRIGGERED          /* Trigger the gate to turn it on. */
    };

    enum VI_RIPPLE_CONNECT_PATH
    {
        VI_RIPPLE_TO_DUT,          /* DUT source */
        VI_RIPPLE_TO_DUT_DIFF,     /* DUT differential source */
        VI_RIPPLE_TO_ABUS,         /* Analog Bus source */
        VI_RIPPLE_TO_ABUS_DIFF,    /* Analog Bus differential source */
        VI_RIPPLE_SOURCE,          /* Internal generator for VIS16,VI1x */
        VI_RIPPLE_DISCONNECTED,    /* Ripple disconnected */
    };

    enum VI_RIPPLE_MODE
    {
        VI_RIPPLE_NONINVERTED,     /* The ripple signal is not inverted. */
        VI_RIPPLE_INVERTED         /* The ripple signal is inverted. */
    };

    enum VI_MEASURE_FILTER_MODE
    {
        VI_MEASURE_FILTER_V,       /* Voltage measure filter */
        VI_MEASURE_FILTER_I,       /* Current measure filter */
        VI_MEASURE_FILTER_V_I,     /* Voltage and current measure filter */
        VI_MEASURE_FILTER_OFF      /* Measure filter disabled */
    };

    enum VI_MEASURE_MODE
    {
        VI_MEASURE_AVERAGE,        /* Compute average on the fly. */
        VI_MEASURE_SAMPLES         /* Allow reading individual samples. */
    };

    enum VI_FILTER_TYPE
    {
        VI_FILTER_BYPASS,         /* filter is bypassed.     */
        VI_FILTER_LOW_PASS        /* Lowpass filter is selected.       */

    };

    enum VI_TRIGGER_TYPE
    {
        VI_TRIGGER_START,          /* Start upon trigger. */
        VI_TRIGGER_STEP,           /* Sample upon trigger. */
        VI_TRIGGER_GATE            /* Gate source upon trigger. */
    };

    enum VI_ALARM_ACTION
    {
        VI_ALARM_ACTION_ALTER_MASKING,   /* Change which alarms will be ignored, not ignored. */
        VI_ALARM_ACTION_GET_MASKING,     /* Query which alarms are being ignored vs not ignored. */
        VI_ALARM_ACTION_GET_CONDITION,   /* Query which enumerated conditions caused an alarm. */
        VI_ALARM_ACTION_GET_DLOG_STR,    /* Obtain an ASCII string that indicates which conditions caused an alarm. */
        VI_ALARM_ACTION_DISPLAY_REPORT   /* Display a report in the Dataviewer about the alarms that were detected. */
    };

    enum VI_ALARMS
    {
        VI_ALARM_NONE = 0,                  /* =      0, No alarm */
        VI_ALARM_CLAMP_MAX = 1,             /* =      1, Max clamp alarm */
        VI_ALARM_CLAMP_MIN = 2,             /* =      2, Min clamp alarm */
        VI_ALARM_CLAMP = 4,                 /* =      4, Any clamp alarm */
        VI_ALARM_DUTY_CYCLE = 8,            /* =      8, Duty cycle alarm */
        VI_ALARM_GATE = 16,                 /* =     16, Gate alarm */
        VI_ALARM_UNDERCURRENT = 32,         /* =     32, Undercurrent alarm */
        VI_ALARM_TEMP = 64,                 /* =     64, Temperature alarm */
        VI_ALARM_MEASURE_OVERFLOW = 128,    /* =    128, Measurement overflow alarm */
        VI_ALARM_MEASURE_UNDERFLOW = 256,   /* =    256, Measurement underflow alarm */
        VI_ALARM_TRANSIENT_HIGHLIMIT = 512, /* =    512, Transient High Limit Detect alarm */
        VI_ALARM_TRANSIENT_LOWLIMIT = 1024, /* =   1024, Transient Low Limit Detect alarm */
        VI_ALARM_KELVIN_LOW = 2048,         /* =   2048, Kelvin Connection Low Side alarm */
        VI_ALARM_KELVIN_HIGH = 4096,        /* =   4096, Kelvin Connection High Side alarm */
        VI_ALARM_TRIGGER = 8192,            /* =   8192, Trigger alarm */
        VI_ALARM_MEASURE_TRIGGER = 16384,   /* =  16384, Measure Trigger alarm */
        VI_ALARM_SOURCE_TRIGGER = 32768,    /* =  32768, Source Trigger alarm */
        VI_ALARM_OVERCURRENT = 65536,       /* =  65536, Overcurrent alarm */
        VI_ALARM_ALLBITS = 131071           /* = 131071, All bits */
    };

    // VI_ALARM_CLAMP is the union of VI_ALARM_CONDITION_CLAMP_MAX and VI_ALARM_CONDITION_CLAMP_MIN.
    // The enumerators of the two enums should not be value-overlapped.
    enum VI_ALARM_CONDITION_CLAMP_MAX
    {
        VI_ALARM_CONDITION_CLAMP_MAX_V = 1 << 0,  /* Clamp alarm due to Max Vclamp engaged */
        VI_ALARM_CONDITION_CLAMP_MAX_I = 1 << 1,  /* Clamp alarm due to Max Iclamp engaged */
    };

    enum VI_ALARM_CONDITION_CLAMP_MIN
    {
        VI_ALARM_CONDITION_CLAMP_MIN_V = 1 << 16,  /* Clamp alarm due to Min Vclamp engaged */
        VI_ALARM_CONDITION_CLAMP_MIN_I = 1 << 17,  /* Clamp alarm due to Min Iclamp engaged */
    };

//  enum VI_ALARM_CONDITION_DUTY_CYCLE
//  {
//      // VI_ALARM_CONDITION_DUTY_CYCLE_DETECTED = 1 << 0
//  };

    enum VI_ALARM_CONDITION_GATE
    {
        VI_ALARM_CONDITION_GATE_FW_DETECTED_OVERPOWER               = 1 << 0,  /* Gate alarm due to request would have caused an overpower violation */
        VI_ALARM_CONDITION_GATE_FW_DETECTED_NO_LOADBOARD            = 1 << 1,  /* Gate alarm due to request denied because loadboard is not detected */
        VI_ALARM_CONDITION_GATE_HV_AUTHORIZED_INACTIVE_BUT_REQUESTED= 1 << 2,  /* Gate alarm due to request denied because high voltage is not allowed */
        VI_ALARM_CONDITION_GATE_CHANNEL_THERMAL_EVENT               = 1 << 3,  /* Gate alarm due to thermal violation was detected */
        VI_ALARM_CONDITION_GATE_FW_INTERFACE_EVENT                  = 1 << 4,  /* Gate alarm due to request rejected by firmware */
        VI_ALARM_CONDITION_GATE_RAILS_NOT_AS_REQUESTED              = 1 << 5,  /* Gate alarm due to rails are not where they should be */
        VI_ALARM_CONDITION_GATE_RAIL_LIMIT_EVENT                    = 1 << 6,  /* Gate alarm due to requested rail value would exceed rail limit */
        VI_ALARM_CONDITION_GATE_HOT_SWITCH_EVENT                    = 1 << 7,  /* Gate alarm due to hot switch occurred */
        VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_OSCILLATION    = 1 << 8,  /* Gate alarm due to oscillation caused active settle failure */
        VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_CLAMP          = 1 << 9,  /* Gate alarm due to mode error (clamping) caused active settle failure */
        VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_RANGE          = 1 << 10, /* Gate alarm due to ADC saturation caused active settle failure */
        VI_ALARM_CONDITION_GATE_ACTIVE_SETTLE_FAILED_TIMEOUT        = 1 << 11, /* Gate alarm due to active settle timeout due to output not staying within expected range of final value */
        // VI_ALARM_CONDITION_GATE_MAX_BOARD_POWER_EXCEEDED            = 1 << 29,
        // VI_ALARM_CONDITION_GATE_MAX_CHANNEL_POWER_EXCEEDED          = 1 << 30,
        // VI_ALARM_CONDITION_GATE_CAL_NOT_VALID                       = 1 << 31,
    };

//  enum VI_ALARM_CONDITION_UNDERCURRENT
//  {
//      // VI_ALARM_CONDITION_UNDERCURRENT_DETECTED = 1 << 0
//  };

    enum VI_ALARM_CONDITION_TEMP
    {
        VI_ALARM_CONDITION_TEMP_DELTA_EXCEEDED_CAL_VALID_SPEC    = 1 << 0,  /* Temperature alarm due to temperature exceeds calibration validity zone */
        VI_ALARM_CONDITION_TEMP_SENSOR_MALFUNCTIONED             = 1 << 1,  /* Temperature alarm due to temperature sensor issue */
        VI_ALARM_CONDITION_TEMP_EXCEEDED_VALID_REGION            = 1 << 2,  /* Temperature alarm due to temperature exceeds valid operating region */
    };

    enum VI_ALARM_CONDITION_MEASURE_OVERFLOW
    {
        VI_ALARM_CONDITION_MEASURE_OVERFLOW_V     = 1 << 0,  /* Measure overflow alarm due to Voltage greater than maximum voltage measurement capability */
        VI_ALARM_CONDITION_MEASURE_OVERFLOW_I     = 1 << 1,  /* Measure overflow alarm due to Current greater than maximum current measurement capability */
        VI_ALARM_CONDITION_MEASURE_OVERFLOW_VDIFF = 1 << 2,  /* Measure overflow alarm due to Differential Voltage greater than maximum differential voltage capability */
    };

    enum VI_ALARM_CONDITION_MEASURE_UNDERFLOW
    {
        VI_ALARM_CONDITION_MEASURE_UNDERFLOW_V     = 1 << 0,  /* Measure underflow alarm due to Voltage less than minimum voltage measurement capability */
        VI_ALARM_CONDITION_MEASURE_UNDERFLOW_I     = 1 << 1,  /* Measure underflow alarm due to Current less than minimum current measurement capability */
        VI_ALARM_CONDITION_MEASURE_UNDERFLOW_VDIFF = 1 << 2,  /* Measure underflow alarm due to Differential Voltage less than minimum differential voltage measurement capability */
    };

//  enum VI_ALARM_CONDITION_TRANSIENT_HIGHLIMIT
//  {
//      // VI_ALARM_CONDITION_TRANSIENT_HIGHLIMIT_DETECTED = 1 << 0  /* Transient alarm due to transient value greater than the high limit */
//  };

//  enum VI_ALARM_CONDITION_TRANSIENT_LOWLIMIT
//  {
//      // VI_ALARM_CONDITION_TRANSIENT_LOWLIMIT_DETECTED = 1 << 0  /* Transient alarm due to transient value less than the low limit */
//  };

    enum VI_ALARM_CONDITION_KELVIN
    {
        VI_ALARM_CONDITION_KELVIN_LOW  = 1 << 0,  /* Kelvin alarm due to low side kelvin connection problem */
        VI_ALARM_CONDITION_KELVIN_HIGH = 1 << 1,  /* Kelvin alarm due to high side kelvin connection problem */
    };

    // VI_ALARM_TRIGGER is the union of VI_ALARM_CONDITION_MEASURE_TRIGGER and
    //    VI_ALARM_CONDITION_SOURCE_TRIGGER.
    // The enumerators of the two enums should not be value-overlapped.
    enum VI_ALARM_CONDITION_MEASURE_TRIGGER
    {
        VI_ALARM_CONDITION_MEASURE_TRIGGER_WHILE_ACQUIRING                      = 1 << 0,  /* Measure trigger alarm due to trigger received while acquisition was active */
        VI_ALARM_CONDITION_MEASURE_TRIGGER_CHANNEL_NOT_ARMED                    = 1 << 1,  /* Measure trigger alarm due to trigger received before arm event occurred */
        VI_ALARM_CONDITION_MEASURE_TRIGGER_NEGATIVE_TRIG_DELAY_NOT_COMPLETE     = 1 << 2,  /* Measure trigger alarm due to trigger received before negative trigger delay completed */
    };

    enum VI_ALARM_CONDITION_SOURCE_TRIGGER
    {
        VI_ALARM_CONDITION_SOURCE_TRIGGER_START_TRIG_WHILE_RUNNING     = 1 << 16,  /* Source trigger alarm due to start trigger received while waveform was running */
        VI_ALARM_CONDITION_SOURCE_TRIGGER_FREQ_TOO_HIGH                = 1 << 17,  /* Source trigger alarm due to step trigger received while waveform step was in progress */
        VI_ALARM_CONDITION_SOURCE_TRIGGER_CHANNEL_NOT_ARMED            = 1 << 18,  /* Source trigger alarm due to trigger received before arm event occurred */
    };

    enum VI_ALARM_CONDITION_OVERCURRENT
    {
        VI_ALARM_CONDITION_OVERCURRENT_DETECTED = 1 << 0  /* Overcurrent alarm due to overcurrent condition was detected */
    };

    enum VI_COMPENSATION_TYPE
    {
        VI_COMP_MIN_RISE_TIME,     /* Minimum rise time. */
        VI_COMP_MIN_SETTLING_TIME, /* Minimum settling time */
        VI_COMP_MIN_OVERSHOOT,     /* Minimum overshoot */
        VI_COMP_MIN_RESISTANCE     /* Minimum resistance */
    };

    enum VI_WAVEFORM_TYPE
    {
        VI_WAVEFORM_ARBITRARY, /* Arbitrary waveform type */
        VI_WAVEFORM_SINE,      /* Sine waveform type */
        VI_WAVEFORM_NULL_SINE, /* Null Sine waveform type (not used in VI) */
        VI_WAVEFORM_RAMP,      /* Ramp waveform type */
        VI_WAVEFORM_TRIANGLE   /* Triangle waveform type */
    };

    enum VI_RAILS_MODE
    {
        VI_RAILS_POSITIVE,     /* Positive rails connection. */
        VI_RAILS_NEGATIVE,     /* Negative rails connection. */
        VI_RAILS_BALANCED,     /* Balanced rails connection. */
        VI_RAILS_HIGH_CURRENT  /* High current rails connection. */
    };

    enum VI_SOURCE_TYPE
    {
        VI_SOURCE_VIS,             /* VIS (VI Source) mode for HDVI only */
        VI_SOURCE_PAS,             /* PAS (Precision Analog Source) mode for HDVI only */
        VI_SOURCE_LOAD_CONTINUITY, /* Continuity resistive load source circuitry for PD1x only */
        VI_SOURCE_LOAD_LEAKAGE     /* Leakage resistive load source circuitry for PD1x only */
    };

    enum VI_ACCURACY_MODE
    {
        VI_ACCURACY_HIGH,          /* high accuracy mode (slower) */
        VI_ACCURACY_LOW            /* lower accuracy mode (fast) for HDVI and PMVI<sub>x</sub> only */
    };

    enum VI_TEST_KELVIN_PATH {
        VI_TEST_KELVIN_HIGHLOW = 0,      /* Test kelvin with high side & low side connected */
        VI_TEST_KELVIN_HIGH = 1,         /* Test kelvin with only high side connected */
        VI_TEST_KELVIN_DEFAULT = -1,     /* Test kelvin with default path(s) specific to each instrument */
        VI_TEST_KELVIN_HIGHLOW_HIGH = -2 /* Test VI_TEST_KELVIN_HIGHLOW followed by VI_TEST_KELVIN_HIGH if necessary */
    };

    enum VI_CALIBRATION_MODE {
        VI_CALIBRATION_MODE_FV,  /* Focus Calibration of single-ended force voltage mode */
        VI_CALIBRATION_MODE_MV,  /* Focus Calibration of single-ended measure voltage mode */
        VI_CALIBRATION_MODE_MVD, /* Focus Calibration of differential measure voltage mode */
    };

    enum VI_CALIBRATION_TYPE {
        VI_CALIBRATION_CHECK,             /* Check triggers for Focus Calibration validity */
        VI_CALIBRATION_EXECUTE,           /* Force execution of the Focus Calibration */
        VI_CALIBRATION_CHECK_AND_EXECUTE, /* Check triggers for Focus Calibration validity and execute if triggered */
    };

    //--------------------------------------------------------------------------
    // Temporary for now
    typedef EnumS<VI_CONFIG_MODE>                VIConfigModeS;
    typedef EnumM<VI_CONFIG_MODE>                VIConfigModeM;
    typedef EnumS1D<VI_CONFIG_MODE>              VIConfigModeS1D;
    typedef EnumM1D<VI_CONFIG_MODE>              VIConfigModeM1D;

    typedef EnumS<VI_CONNECT_PATH>          VIConnectPathS;
    typedef EnumM<VI_CONNECT_PATH>          VIConnectPathM;
    typedef EnumM1D<VI_CONNECT_PATH>        VIConnectPathM1D;

    typedef EnumS<VI_CONNECT_MODE>          VIConnectModeS;
    typedef EnumM<VI_CONNECT_MODE>          VIConnectModeM;
    typedef EnumM1D<VI_CONNECT_MODE>        VIConnectModeM1D;

    typedef EnumS<VI_CONNECT_MS_MODE>       VIConnectMSModeS;
    typedef EnumM<VI_CONNECT_MS_MODE>       VIConnectMSModeM;
    typedef EnumM1D<VI_CONNECT_MS_MODE>     VIConnectMSModeM1D;

    typedef EnumS<VI_REMOTE_SENSE_MODE>     VIRemoteSenseModeS;
    typedef EnumM<VI_REMOTE_SENSE_MODE>     VIRemoteSenseModeM;
    typedef EnumM1D<VI_REMOTE_SENSE_MODE>   VIRemoteSenseModeM1D;

    typedef EnumS<VI_GUARD_MODE>            VIGuardModeS;
    typedef EnumM<VI_GUARD_MODE>            VIGuardModeM;
    typedef EnumM1D<VI_GUARD_MODE>          VIGuardModeM1D;

    typedef EnumS<VI_SWITCH_MODE>           VISwitchModeS;
    typedef EnumM<VI_SWITCH_MODE>           VISwitchModeM;
    typedef EnumM1D<VI_SWITCH_MODE>         VISwitchModeM1D;

    typedef EnumS<VI_GATE_STATE>            VIGateStateS;
    typedef EnumM<VI_GATE_STATE>            VIGateStateM;
    typedef EnumM1D<VI_GATE_STATE>          VIGateStateM1D;

    typedef EnumS<VI_GATE_MODE>             VIGateModeS;
    typedef EnumM<VI_GATE_MODE>             VIGateModeM;
    typedef EnumM1D<VI_GATE_MODE>           VIGateModeM1D;

    typedef EnumS<VI_RIPPLE_CONNECT_PATH>   VIRippleConnectPathS;
    typedef EnumM<VI_RIPPLE_CONNECT_PATH>   VIRippleConnectPathM;
    typedef EnumM1D<VI_RIPPLE_CONNECT_PATH> VIRippleConnectPathM1D;

    typedef EnumS<VI_RIPPLE_MODE>           VIRippleModeS;
    typedef EnumM<VI_RIPPLE_MODE>           VIRippleModeM;
    typedef EnumM1D<VI_RIPPLE_MODE>         VIRippleModeM1D;

    typedef EnumS<VI_MEASURE_MODE>          VIMeasureModeS;
    typedef EnumM<VI_MEASURE_MODE>          VIMeasureModeM;
    typedef EnumS1D<VI_MEASURE_MODE>        VIMeasureModeS1D;
    typedef EnumM1D<VI_MEASURE_MODE>        VIMeasureModeM1D;

    typedef EnumS<VI_MEASURE_FILTER_MODE>   VIMeasureFilterModeS;
    typedef EnumM<VI_MEASURE_FILTER_MODE>   VIMeasureFilterModeM;
    typedef EnumM1D<VI_MEASURE_FILTER_MODE> VIMeasureFilterModeM1D;

    typedef EnumS<VI_FILTER_TYPE>        	VIFilterTypeS;
    typedef EnumM<VI_FILTER_TYPE>   		VIFilterTypeM;
    typedef EnumM1D<VI_FILTER_TYPE> 		VIFilterTypeM1D;

    typedef EnumS<VI_TRIGGER_TYPE>          VITriggerTypeS;
    typedef EnumM<VI_TRIGGER_TYPE>          VITriggerTypeM;
    typedef EnumM1D<VI_TRIGGER_TYPE>        VITriggerTypeM1D;

    typedef EnumS<VI_ALARM_ACTION>          VIAlarmsActionS;
    typedef EnumM<VI_ALARM_ACTION>          VIAlarmsActionM;
    typedef EnumM1D<VI_ALARM_ACTION>        VIAlarmsActionM1D;

    typedef EnumS<VI_ALARMS>                VIAlarmsS;
    typedef EnumM<VI_ALARMS>                VIAlarmsM;
    typedef EnumM1D<VI_ALARMS>              VIAlarmsM1D;

    typedef EnumS<VI_COMPENSATION_TYPE>     VICompensationTypeS;
    typedef EnumM<VI_COMPENSATION_TYPE>     VICompensationTypeM;
    typedef EnumM1D<VI_COMPENSATION_TYPE>   VICompensationTypeM1D;

    typedef EnumS<VI_WAVEFORM_TYPE>         VIWaveformTypeS;
    typedef EnumM<VI_WAVEFORM_TYPE>         VIWaveformTypeM;
    typedef EnumM1D<VI_WAVEFORM_TYPE>       VIWaveformTypeM1D;

    typedef EnumS<VI_RAILS_MODE>     VIRailsModeS;
    typedef EnumM<VI_RAILS_MODE>     VIRailsModeM;
    typedef EnumM1D<VI_RAILS_MODE>   VIRailsModeM1D;

    typedef EnumS<VI_SOURCE_TYPE>           VISourceS;
    typedef EnumM<VI_SOURCE_TYPE>           VISourceM;
    typedef EnumM1D<VI_SOURCE_TYPE>         VISourceM1D;

    typedef EnumS<VI_ACCURACY_MODE>         VIAccuracyS;
    typedef EnumM<VI_ACCURACY_MODE>         VIAccuracyM;
    typedef EnumM1D<VI_ACCURACY_MODE>       VIAccuracyM1D;

    typedef EnumS<VI_TEST_KELVIN_PATH>      VITestKelvinPathS;

    typedef EnumS<VI_CALIBRATION_MODE> VICalibrationModeS;
    typedef EnumS<VI_CALIBRATION_TYPE> VICalibrationTypeS;




    struct VILeakageWavelet {
        FloatS    ForceV;      /* @brief   Force voltage value for the step */
                               /* Force voltage value for the current Leakage wavelet step.
                                             The force voltage can be either positive or negative value within the constraints of instrument.
                                             Only valid force voltage values are allowed. */
        FloatS    StepTime;    /* @brief   Step time before moving on to next step */
                               /* Total time for the current Leakage wavelet step in seconds.
                                             The step time must be large enough to accommodate the collection of NumSamples in the measurement. */
        FloatS    ILimit;      /* @brief   Current limit value (in terms of an absolute value, used for both positive and negative current limit) to check for the step */
                               /* The maximum absolute current limit to use for the current Leakage wavelet step.
                                             Setting this value to UTL_VOID will indicate disabling of current limit check for the current Leakage wavelet step. */
        BoolS     PeakDetect;  /* @brief   Enable/Disable of peak detection for the step */
                               /* Setting this value to True will enable the peak current monitoring during the duration of the current Leakage wavelet step.
                                             The peak current monitoring operates independent to the NumSamples collection (one can be defined without the other).
                                             The user can identify the peak current across the entire leakage sequence execution, by setting this flag to True for all the sequence wavelet steps. */
        UnsignedS NumSamples;  /* @brief   Number of measurement to record for the current Leakage wavelet step */
                               /* Number of measurement samples to be collected during the current Leakage wavelet step.
                                             The NumSamples collection operates independent to peak current monitoring (One can be defined without the other).
                                             Setting this value to zero will disable any sample collection during the current Leakage wavelet step. */

        // Default constructor
        VILeakageWavelet();
        // Constructor for creation of Leakage Wavelet with all member values
        VILeakageWavelet(const FloatS &ForceV, const FloatS &StepTime, const FloatS &ILimit, const BoolS &PeakDetect, const UnsignedS &NumSamples);
    };

    // Returns the leakage current, force voltage and time values measured
    //     at the time when current limit check defined in the wavelet is exceeded.
    // Returns an InvalidMeasureValue for pins who have not exceeded the defined current limit check.
    // Also returns current, voltage, and time of peak current detection during the sequence execution.
    // Use TestResult to identify pins who have exceeded the defined current limits (identified with TM_FAIL)
    struct VILeakageResultStruct {
        TMResultM1D TestResult;          /* @brief   Leakage current limit pass/fail test result */
                                         /* Returns leakage current limit result information.
                                                       Return value will be TM_PASS, if the current limit in the wavelet is not exceeded.
                                                       Return value will be TM_FAIL, if the current limit in the wavelet is exceeded.
                                                       Return value will be TM_NOTEST, if pin has not participated in a leakage current limit check measurement.
                                                       Return value will be TM_TIMEOUT, if a timeout condition is detected during last sequenced leakage measurement. */
        FloatM1D LeakageCurrent;         /* @brief   Leakage current at the time current limit is exceeded */
                                         /* Valid only when TestResult value is TM_FAIL.
                                                       Returns the leakage current value detected at the time when current limit in the wavelet is exceeded.
                                                       Used with ForcedVoltage and LeakageTime for complete information. */
        FloatM1D ForcedVoltage;          /* @brief   Forced Voltage at the time current limit is exceeded */
                                         /* Valid only when TestResult value is TM_FAIL.
                                                       Returns the forced voltage value at which the current limit in the wavelet is exceeded.
                                                       Used with LeakageCurrent and LeakageTime for complete information. */
        FloatM1D LeakageTime;            /* @brief   Time value at which current limit is exceeded */
                                         /* Valid only when TestResult value is TM_FAIL.
                                                       Returns the relative time value from start of sequence at which the current limit in the wavelet is exceeded.
                                                       Used with LeakageCurrent and ForcedVoltage for complete information. */
        FloatM1D PeakCurrent;            /* @brief   Peak current measured */
                                         /* Valid only when peak current detection is enabled for at least one leakage wavelet step.
                                                       Returns the peak current value measured across all wavelet steps where peak current detection is enabled.
                                                       Used with PeakCurrentVoltage and PeakCurrentTime for complete information. */
        FloatM1D PeakCurrentVoltage;     /* @brief   Voltage at the Peak current */
                                         /* Valid only when peak current detection is enabled for at least one leakage wavelet step.
                                                       Returns the force voltage value at which peak current value got measured.
                                                       Used with PeakCurrent and PeakCurrentTime for complete information. */
        FloatM1D PeakCurrentTime;        /* @brief   Time at the Peak current */
                                         /* Valid only when peak current detection is enabled for at least one leakage wavelet step.
                                                       Returns the relative time value from start of sequence at which peak current value got measured.
                                                       Used with PeakCurrent and PeakCurrentVoltage for complete information. */

        // Default constructor for returning Results using ReadLeakageResults() API
        VILeakageResultStruct();
        // Constructor for creating simulated VILeakageResultStruct result
        VILeakageResultStruct(const UnsignedS& NumPins, const TMResultM &simTestResult,
                              const FloatM &SimLeakageCurrent, const FloatM &SimForcedVoltage, const FloatM &SimLeakageTime,
                              const FloatM &SimPeakCurrent,  const FloatM &SimPeakCurrentVoltage, const FloatM &SimPeakCurrentTime);
        // Constructor for creating per-pin simulated VILeakageResultStruct result
        VILeakageResultStruct(const TMResultM1D &SimTestResult,
                              const FloatM1D &SimLeakageCurrent, const FloatM1D &SimForcedVoltage, const FloatM1D &SimLeakageTime,
                              const FloatM1D &SimPeakCurrent,  const FloatM1D &SimPeakCurrentVoltage, const FloatM1D &SimPeakCurrentTime);
    };

    // Contains the test status and measured voltages results of the ::TestKelvin() "VI.TestKelvin()" API.
    struct VITestKelvinResultStruct {
        TMResultM1D TestResultHigh;   /* @brief   DUT high side kelvin connection quality. */
                                      /* Returns the DUT high side kelvin connection quality.
                                                    <br>#TM_PASS indicates that the DUT high side kelvin connection is good.
                                                    <br>#TM_FAIL indicates that the DUT high side kelvin connection has a problem.
                                                    <br>#TM_NOTEST indicates that the DUT high side kelvin connection state is not tested or undetermined. */
        TMResultM1D TestResultLow;    /* @brief   DUT low side kelvin connection quality. */
                                      /* Returns the DUT low side kelvin connection quality.
                                                    <br>#TM_PASS indicates that the DUT low side kelvin connection good.
                                                    <br>#TM_FAIL indicates that the DUT low side kelvin connection has a problem.
                                                    <br>#TM_NOTEST indicates that the DUT low side kelvin connection state is not tested or undetermined. */
        FloatM2D MeasureVoltage;      /* @brief   List of test kelvin measured voltages per test kelvin path. */
                                      /* Returns the test kelvin measured voltages for each valid test kelvin path.
                                                    <br>MeasureVoltage[TestKelvinPath] contains the measured voltage values for the test kelvin path.
                                                    <br>If ::TestKelvin() "VI.TestKelvin()" did not perform the test for a test kelvin path, #UTL_VOID_VALUE is returned as measured voltage value. */
        // Default constructor
        VITestKelvinResultStruct();
    };


    // Struct returned by ::GetCalibrationRow() "VI.GetCalibrationRow()" statement.
    // Struct contains the CalibrationRow parameters defined with the ::AddCalibrationRow() "VI.AddCalibrationRow()" statement.
    struct VICalibrationRow {
        PinML              Pins;               /* @brief   Pins to focus calibrate. */
                                               /* The Pins to focus calibrate. */
        PinML              RefPins;            /* @brief   Reference Pins of differential pins to focus calibrate. */
                                               /* The Reference Pins of differential pin pair {Pins, RefPins} to focus calibrate. */
        VICalibrationModeS Mode;               /* @brief   Focus Calibration Mode. */
                                               /* The Calibration Mode to focus calibrate. */
        FloatS             ValueMin;           /* @brief   Minimun limit of the value to focus calibrate. */
                                               /* The Minimun limit of the value to focus calibrate. */
        FloatS             ValueMax;           /* @brief   Maximun limit of the value to focus calibrate. */
                                               /* The Maximun limit of the value to focus calibrate. */
        BoolS     TriggerOnLotChange;          /* @brief   Trigger Focus Calibration on Lot ID change. */
                                               /* The Trigger to focus calibrate on Lot ID change. */
        FloatS    TriggerOnThermalDrift;       /* @brief   Trigger Focus Calibration on Thermal Drift. */
                                               /* The Trigger in Celsius to focus calibrate if the current temperature is more than the specified distance from the last calibrated temperature. */
        UnsignedS TriggerOnExpirationDuration; /* @brief   Trigger Focus Calibration on Expiration Duration. */
                                               /* The Trigger in second to focus calibrate on time Expiration Duration. */
        FloatS    TriggerOnDeviation;          /* @brief   Trigger Focus Calibration on Value Deviation. */
                                               /* The Trigger to focus calibrate on symmetrical Value Deviation. */
        UnsignedS TriggerOnCallCount;          /* @brief   Trigger Focus Calibration on the number of call to the ::SetActiveCalibration() "VI.SetActiveCalibration()" statement. */
                                               /* The Trigger to focus calibrate upon each multiple of N calls to the ::SetActiveCalibration() "VI.SetActiveCalibration()" statement with CalTypes #VI_CALIBRATION_EXECUTE or #VI_CALIBRATION_CHECK_AND_EXECUTE. */

        // Default constructor with all variables defaulted to UTL_VOID.
        VICalibrationRow();
    };


class UTL_VI
{

public:


    static  void    Initialize          (const PinML& Pins);

    // Config


    static  void        SetConfig (const PinML& Pins, const FloatM& MaxV, const FloatM& MaxI, const VIConfigModeM& Config);
    static  void        SetConfig (const PinML& Pins, const FloatM& MaxV, const FloatM& MaxI);

    static  void        SetConfig (const PinML& Pins, const VIConfigModeS& ConfigMode, const FloatS& MaxI, const FloatS& MaxV, const FloatS& MinI = UTL_VOID, const FloatS& MinV = UTL_VOID, const FloatS& ChanLimitI = UTL_VOID, const FloatS& ChanLimitV = UTL_VOID);


    static  void SetConfigIndependent (const PinML& Pins);


    static  FloatM	GetConfigV       (const PinM&  Pin);

    static  FloatM1D	GetConfigV       (const PinML& Pins);


    static void GetConfigV (const PinM& Pin, FloatM& MaxV, FloatM& MinV, FloatM& ChanLimitV);
    
    static void GetConfigV (const PinML& Pins, FloatM1D& MaxV, FloatM1D& MinV, FloatM1D& ChanLimitV);


    static  FloatM	GetConfigI (const PinM&  Pin);

    static  FloatM1D	GetConfigI (const PinML& Pins);

    
    static void GetConfigI (const PinM& Pin, FloatM& MaxI, FloatM& MinI, FloatM& ChanLimitI);

    static void GetConfigI (const PinML& Pins, FloatM1D& MaxI, FloatM1D& MinI, FloatM1D& ChanLimitI);


    static  VIConfigModeM   GetConfigMode  (const PinM&   Pin);

    static  VIConfigModeM1D GetConfigMode  (const PinML&  Pins);


    static  void    EnableDynamicGanging (const PinML& pins);


    static  void    DisableDynamicGanging (const PinML& pins);


    static  BoolM    GetDynamicGangingEnable(const PinM&  Pin);
    static  BoolM1D  GetDynamicGangingEnable(const PinML& Pins);



    // Connect Execute

    static  void    Connect         (const PinML& Pins, const VIConnectPathM&   Path, const VIConnectModeM&   Mode);

    static  void    Connect         (const PinML& Pins, const VIConnectPathM1D& Path, const VIConnectModeM1D& Mode);


    static  void    Disconnect      (const PinML& Pins, bool instrToMatrix);
    static  void    Disconnect      (const PinML& Pins);


    static  void    ConnectDZ       (const PinML& Pins, const VIConnectModeM&   Mode);

    static  void    ConnectDZ       (const PinML& Pins, const VIConnectModeM1D& Mode);


    static  void    ConnectMS       (const PinML& Pins);

    static  void    ConnectMS       (const PinML& Pins, const VIConnectMSModeM& Mode);

    static  void    ConnectMS       (const PinML& Pins, const VIConnectMSModeM1D& Mode);


    static  void    DisconnectMS    (const PinML& Pins);


    static  void    SetRemoteSenseMode (const PinML& Pins, const VIRemoteSenseModeM& Mode);

    static  void    SetRemoteSenseMode (const PinML& Pins, const VIRemoteSenseModeM1D& Mode);


    static  VIRemoteSenseModeM    GetRemoteSenseMode (const PinM&  Pin);

    static  VIRemoteSenseModeM1D  GetRemoteSenseMode (const PinML& Pins);


    static  void    SetGuardDisconnectMode     (const PinML& Pins, const VIGuardModeM&     Mode);

    static  void    SetGuardDisconnectMode     (const PinML& Pins, const VIGuardModeM1D&   Mode);


    static  void    SetSwitchMode   (const PinML& Pins, const VISwitchModeM&   Mode);

    static  void    SetSwitchMode   (const PinML& Pins, const VISwitchModeM1D& Mode);


    static  void    Gate            (const PinML& Pins, const VIGateStateM&    State);

    static  void    Gate            (const PinML& Pins, const VIGateStateM1D&  State);


    static  void    SetGateMode     (const PinML& Pins, const VIGateModeM&     Mode);

    static  void    SetGateMode     (const PinML& Pins, const VIGateModeM1D&   Mode);


    static  void    SetGateTime     (const PinML& Pins, const FloatM&          Time);

    static  void    SetGateTime     (const PinML& Pins, const FloatM1D&        Time);




    static  void    ConnectMeasureTrigger   (const PinML& Pins, const VITriggerTypeS& Type, const StringS& SyncRef);


    static  void    DisconnectMeasureTrigger(const PinML& Pins, const VITriggerTypeS& Type);


    static  void    ConnectSourceTrigger    (const PinML& Pins, const VITriggerTypeS& Type, const StringS& SyncRef);


    static  void    DisconnectSourceTrigger (const PinML& Pins, const VITriggerTypeS& Type);



    // Connect Get

    static  VIConnectPathM   GetConnectPath     (const PinM&  Pin);

    static  VIConnectPathM1D GetConnectPath     (const PinML& Pins);


    static  VIConnectModeM   GetConnectMode     (const PinM&  Pin);

    static  VIConnectModeM1D GetConnectMode     (const PinML& Pins);


    static  VIConnectModeM   GetConnectDZMode   (const PinM&  Pin);

    static  VIConnectModeM1D GetConnectDZMode   (const PinML& Pins);


    static  ConnectStateM    GetMSState         (const PinM&  Pin);

    static  ConnectStateM1D  GetMSState         (const PinML& Pins);


    static  VIConnectMSModeM   GetConnectMSMode   (const PinM&  Pin);

    static  VIConnectMSModeM1D GetConnectMSMode   (const PinML& Pins);


    static  VIGuardModeM1D    GetGuardDisconnectMode        (const PinML& Pins);

    static  VIGuardModeM      GetGuardDisconnectMode        (const PinM&  Pin);


    static  VISwitchModeM    GetSwitchMode      (const PinM&  Pin);

    static  VISwitchModeM1D  GetSwitchMode      (const PinML& Pins);


    static  VIGateStateM     GetGateState       (const PinM&  Pin);

    static  VIGateStateM1D   GetGateState       (const PinML& Pins);


    static  VIGateModeM1D    GetGateMode        (const PinML& Pins);

    static  VIGateModeM      GetGateMode        (const PinM&  Pin);


    static  FloatM           GetGateTime        (const PinM&  Pin);

    static  FloatM1D         GetGateTime        (const PinML& Pins);



    static  ConnectStateM    GetMeasureTriggerConnectState (const PinM&  Pin,  const VITriggerTypeS& Type);

    static  ConnectStateM1D  GetMeasureTriggerConnectState (const PinML& Pins, const VITriggerTypeS& Type);


    static  StringS          GetMeasureTriggerSyncRef      (const PinM&  Pin,  const VITriggerTypeS& Type);

    static  StringS1D        GetMeasureTriggerSyncRef      (const PinML& Pins, const VITriggerTypeS& Type);


    static void SetMeasureTriggerDelay(PinML const &Pins, FloatM const &Delay);
    static void SetMeasureTriggerDelay(PinML const &Pins, FloatM1D const &Delay);


    static FloatM GetMeasureTriggerDelay(PinM const &Pin);
    static FloatM1D GetMeasureTriggerDelay(PinML const &Pins);


    static  ConnectStateM    GetSourceTriggerConnectState  (const PinM&  Pin,  const VITriggerTypeS& Type);

    static  ConnectStateM1D  GetSourceTriggerConnectState  (const PinML& Pins, const VITriggerTypeS& Type);


    static  StringS          GetSourceTriggerSyncRef       (const PinM&  Pin,  const VITriggerTypeS& Type);

    static  StringS1D        GetSourceTriggerSyncRef       (const PinML& Pins, const VITriggerTypeS& Type);



    // Clamps Execute

    static  BoolM   SetClampsI  (const PinM&  Pin,  const FloatM&   Iclamp);

    static  BoolM1D SetClampsI  (const PinML& Pins, const FloatM&   Iclamp);
    static  BoolM1D SetClampsI  (const PinML& Pins, const FloatM1D& Iclamp);
    static  BoolM   SetClampsI  (const PinM&  Pin,  const FloatM&   Isrc, const FloatM&   Isnk);
    static  BoolM1D SetClampsI  (const PinML& Pins, const FloatM&   Isrc, const FloatM&   Isnk);
    static  BoolM1D SetClampsI  (const PinML& Pins, const FloatM1D& Isrc, const FloatM1D& Isnk);


	static  BoolM   SetClampsV  (const PinM&  Pin,  const FloatM&   Vmax, const FloatM&   Vmin);
    static  BoolM1D SetClampsV  (const PinML& Pins, const FloatM&   Vmax, const FloatM&   Vmin);
    static  BoolM1D SetClampsV  (const PinML& Pins, const FloatM1D& Vmax, const FloatM1D& Vmin);

    // Clamps Get

    static  FloatM      GetClampImax    (const PinM&  Pin);
    static  FloatM1D    GetClampImax    (const PinML& Pins);


    static  FloatM      GetClampImin    (const PinM&  Pin);
    static  FloatM1D    GetClampImin    (const PinML& Pins);


    static  FloatM      GetClampVmax    (const PinM&  Pin);
    static  FloatM1D    GetClampVmax    (const PinML& Pins);


    static  FloatM      GetClampVmin    (const PinM&  Pin);
    static  FloatM1D    GetClampVmin    (const PinML& Pins);


    // Force Execute

    static  void    ForceV   (const PinML& Pins, const FloatM&   Vforce);
    static  void    ForceV   (const PinML& Pins, const FloatM1D& Vforce);
    static  void    ForceV   (const PinML& Pins, const FloatM&   Vforce, const FloatM&   Vrange);
    static  void    ForceV   (const PinML& Pins, const FloatM1D& Vforce, const FloatM1D& Vrange);


    static  void    ForceI   (const PinML& Pins, const FloatM&   Iforce);
    static  void    ForceI   (const PinML& Pins, const FloatM1D& Iforce);
    static  void 	ForceI   (const PinML& Pins, const FloatM&   Iforce, const FloatM&   Irange);
    static  void    ForceI   (const PinML& Pins, const FloatM1D& Iforce, const FloatM1D& Irange);


    static  BoolM      Force    (const PinM&  Pins, const VIForceTypeS& ForceType, const FloatM&   ForceValue, const FloatM&   ForceRange, const FloatM&   ClampValue);
    static  BoolM1D    Force 	(const PinML& Pins, const VIForceTypeS& ForceType, const FloatM&   ForceValue, const FloatM&   ForceRange, const FloatM&   ClampValue);
    static  BoolM1D    Force    (const PinML& Pins, const VIForceTypeS& ForceType, const FloatM1D& ForceValue, const FloatM1D& ForceRange, const FloatM1D& ClampValue);

    static  BoolM      Force    (const PinM&  Pins, const VIForceTypeS& ForceType, const FloatM&   ForceValue, const FloatM&   ForceRange, const FloatM&   ClampMaxValue, const FloatM&   ClampMinValue);
    static  BoolM1D    Force    (const PinML& Pins, const VIForceTypeS& ForceType, const FloatM&   ForceValue, const FloatM&   ForceRange, const FloatM&   ClampMaxValue, const FloatM&   ClampMinValue);
    static  BoolM1D    Force    (const PinML& Pins, const VIForceTypeS& ForceType, const FloatM1D& ForceValue, const FloatM1D& ForceRange, const FloatM1D& ClampMaxValue, const FloatM1D& ClampMinValue);

    static  BoolM      Force    (const PinM&  Pins, const VIForceTypeS& ForceType, const FloatM&   ForceValue, const FloatM&   ForceRange, const FloatM&   MeasureRange, const FloatM&   ClampMaxValue, const FloatM&   ClampMinValue, const VIForceControlS& ForceControl);
    static  BoolM1D    Force    (const PinML& Pins, const VIForceTypeS& ForceType, const FloatM&   ForceValue, const FloatM&   ForceRange, const FloatM&   MeasureRange, const FloatM&   ClampMaxValue, const FloatM&   ClampMinValue, const VIForceControlS& ForceControl);
    static  BoolM1D    Force    (const PinML& Pins, const VIForceTypeS& ForceType, const FloatM1D& ForceValue, const FloatM1D& ForceRange, const FloatM1D& MeasureRange, const FloatM1D& ClampMaxValue, const FloatM1D& ClampMinValue, const VIForceControlS& ForceControl);


    // Force Get

    static  FloatM      GetForceV       (const PinM&  Pin);
    static  FloatM1D    GetForceV       (const PinML& Pins);


    static  FloatM      GetForceVRange  (const PinM&  Pin);
    static  FloatM1D    GetForceVRange  (const PinML& Pins);


    static  FloatM      GetForceI       (const PinM&  Pin);
    static  FloatM1D    GetForceI       (const PinML& Pins);


    static  FloatM      GetForceIRange  (const PinM&  Pin);
    static  FloatM1D    GetForceIRange  (const PinML& Pins);


    static  VIForceTypeM    GetForceType(const PinM&  Pin);
    static  VIForceTypeM1D  GetForceType(const PinML& Pins);


    // Measure Execute

    static  void    InitializeMeasure   (const PinML& Pins);


    static  void    SetInvalidMeasureValue (const PinML& Pins, const FloatM&   Value);
    static  void    SetInvalidMeasureValue (const PinML& Pins, const FloatM1D& Value);


    static  void    SetMeasureVRange    (const PinML& Pins, const FloatM&   Vrange);
    static  void    SetMeasureVRange    (const PinML& Pins, const FloatM1D& Vrange);
    static  void    SetMeasureVRange    (const PinML& Pins, const PinML& RefPins, const FloatM&   Vrange);
    static  void    SetMeasureVRange    (const PinML& Pins, const PinML& RefPins, const FloatM1D& Vrange);


    static  void    SetMeasureIRange    (const PinML& Pins, const FloatM&   Irange);
    static  void    SetMeasureIRange    (const PinML& Pins, const FloatM1D& Irange);


    static  void    SetMeasureSamples   (const PinML& Pins, const UnsignedM&   Samples);
    static  void    SetMeasureSamples   (const PinML& Pins, const UnsignedM1D& Samples);


    static  void    SetSamplesAverageCount   (const PinML& Pins, const UnsignedM&   Count);
    static  void    SetSamplesAverageCount   (const PinML& Pins, const UnsignedM1D& Count);



    static  void    SetMeasureDelay     (const PinML& Pins, const FloatM&   Delay);
    static  void    SetMeasureDelay     (const PinML& Pins, const FloatM1D& Delay);
    static  void    SetMeasureDelay     (const PinML& Pins, const FloatM&   Delay,  const FloatM& MinDelay);
    static  void    SetMeasureDelay     (const PinML& Pins, const FloatM& Delay,  const FloatM1D& MinDelay);
    static  void    SetMeasureDelay     (const PinML& Pins, const FloatM1D& Delay,  const FloatM& MinDelay);
    static  void    SetMeasureDelay     (const PinML& Pins, const FloatM1D& Delay,  const FloatM1D& MinDelay);



    static  void    SetMeasureDelay     (const PinML& Pins, const FloatM&   Delay, const FloatM&   MinDelay, const VIMeasureTypeS& MeasType);
    static  void    SetMeasureDelay     (const PinML& Pins, const FloatM&   Delay, const FloatM1D& MinDelay, const VIMeasureTypeS& MeasType);
    static  void    SetMeasureDelay     (const PinML& Pins, const FloatM1D& Delay, const FloatM&   MinDelay, const VIMeasureTypeS& MeasType);
    static  void    SetMeasureDelay     (const PinML& Pins, const FloatM1D& Delay, const FloatM1D& MinDelay, const VIMeasureTypeS& MeasType);


    static  void    SetMeasureFilter	(const PinML& Pins, const VIFilterTypeS& Type, const FloatM&   Frequency);
    static  void    SetMeasureFilter	(const PinML& Pins, const VIFilterTypeS& Type, const FloatM1D& Frequency);


    static  void    SetMeasureMethod	( const MeasureMethodS&   Method);


    static  void    ClearMeasurements   (const PinML& Pins);


    static  void    StartMeasure        (const PinML& Pins,
                                         const VIMeasureTypeS& MeasureType,
                                         const VIMeasureModeM& MeasureMode);
    static  void    StartMeasure        (const PinML& Pins,
                                         const VIMeasureTypeS& Type,
                                         const VIMeasureModeM1D& MeasureMode);
    static  void    StartMeasure        (const PinML& Pins,
                                         const VIMeasureTypeS& Type,
                                         const VIMeasureModeM& MeasureMode,
                                         const FloatM& Range,
                                         const UnsignedM& Samples,
                                         const FloatM& Delay);
    static  void    StartMeasure        (const PinML& Pins,
                                         const VIMeasureTypeS& Type,
                                         const VIMeasureModeM1D& MeasureMode,
                                         const FloatM1D& Range,
                                         const UnsignedM1D& Samples,
                                         const FloatM1D& Delay);
    static  void    StartMeasure        (const PinML& Pins,
                                         const VIMeasureTypeS& Type,
                                         const VIMeasureModeM& MeasureMode,
                                         const FloatM& Range,
                                         const UnsignedM& Samples,
                                         const FloatM& Delay,
                                         const UnsignedM& SamplesAverageCount);
    static  void    StartMeasure        (const PinML& Pins,
                                         const VIMeasureTypeS& Type,
                                         const VIMeasureModeM1D& MeasureMode,
                                         const FloatM1D& Range,
                                         const UnsignedM1D& Samples,
                                         const FloatM1D& Delay,
                                         const UnsignedM1D& SamplesAverageCount);


    static  void    StartMeasureDiff    (const PinML& Pins,
                                         const PinML& RefPins,
                                         const VIMeasureTypeS& Type,
                                         const VIMeasureModeM& MeasureMode);
    static  void    StartMeasureDiff    (const PinML& Pins,
                                         const PinML& RefPins,
                                         const VIMeasureTypeS& Type,
                                         const VIMeasureModeM1D& MeasureMode);
    static  void    StartMeasureDiff    (const PinML& Pins,
                                         const PinML& RefPins,
                                         const VIMeasureTypeS& Type,
                                         const VIMeasureModeM& MeasureMode,
                                         const FloatM& Range,
                                         const UnsignedM& Samples,
                                         const FloatM& Delay);
    static  void    StartMeasureDiff    (const PinML& Pins,
                                         const PinML& RefPins,
                                         const VIMeasureTypeS& Type,
                                         const VIMeasureModeM1D& MeasureMode,
                                         const FloatM1D& Range,
                                         const UnsignedM1D& Samples,
                                         const FloatM1D& Delay);
    static  void    StartMeasureDiff    (const PinML& Pins,
                                         const PinML& RefPins,
                                         const VIMeasureTypeS& Type,
                                         const VIMeasureModeM& MeasureMode,
                                         const FloatM& Range,
                                         const UnsignedM& Samples,
                                         const FloatM& Delay,
                                         const UnsignedM& SamplesAverageCount);
    static  void    StartMeasureDiff    (const PinML& Pins,
                                         const PinML& RefPins,
                                         const VIMeasureTypeS& Type,
                                         const VIMeasureModeM1D& MeasureMode,
                                         const FloatM1D& Range,
                                         const UnsignedM1D& Samples,
                                         const FloatM1D& Delay,
                                         const UnsignedM1D& SamplesAverageCount);

    // Measure Get

    static  FloatM      GetInvalidMeasureValue (const PinM&  Pin);
    static  FloatM1D    GetInvalidMeasureValue (const PinML& Pins);


    static  FloatM      GetMeasureVRange    (const PinM&  Pin);
    static  FloatM1D    GetMeasureVRange    (const PinML& Pins);


    static  FloatM      GetMeasureIRange    (const PinM&  Pin);
    static  FloatM1D    GetMeasureIRange    (const PinML& Pins);


    static  UnsignedM   GetMeasureSamples   (const PinM&  Pin);
    static  UnsignedM1D GetMeasureSamples   (const PinML& Pins);


    static  UnsignedM   GetSamplesAverageCount   (const PinM&  Pin);
    static  UnsignedM1D GetSamplesAverageCount   (const PinML& Pins);



    static  FloatM      GetMeasureDelay     (const PinM&  Pin);
    static  FloatM1D    GetMeasureDelay     (const PinML& Pins );
    static  FloatM      GetMeasureDelay     (const PinM&  Pin, bool isMinDelay);
    static  FloatM1D    GetMeasureDelay     (const PinML& Pins, bool isMinDelay );


    static  VIFilterTypeM    GetMeasureFilterType (const PinM& Pin);
    static  VIFilterTypeM1D  GetMeasureFilterType (const PinML& Pins);


	static  FloatM  	GetMeasureFilterFrequency (const PinM& Pin);
    static  FloatM1D  	GetMeasureFilterFrequency (const PinML& Pins);


    static  VIMeasureTypeM   GetMeasureType (const PinM& Pin);
    static  VIMeasureTypeM1D GetMeasureType (const PinML& Pins);


    static  VIMeasureModeM   GetMeasureMode (const PinM&  Pin);
    static  VIMeasureModeM1D GetMeasureMode (const PinML& Pins);


    static  MeasureMethodS  GetMeasureMethod  ( void );


    static  const PinML&       GetMeasureRefPins   (void);

    // Measure Read

    static  void    MeasureVAverage     (const PinM&  Pin,  FloatM& Result,   const FloatM&   SimulatedValue);
    static  void    MeasureVAverage     (const PinML& Pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    static  void    MeasureVAverage     (const PinML& Pins, FloatM1D& Result, const FloatM1D& SimulatedValue);


    static  void    MeasureVSamples     (const PinM&  Pin,  FloatM1D& Result, const FloatM&   SimulatedValue);
    static  void    MeasureVSamples     (const PinM&  Pin,  FloatM1D& Result, const FloatM1D& SimulatedValue);
    static  void    MeasureVSamples     (const PinML& Pins, FloatM2D& Result, const FloatM&   SimulatedValue);
    static  void    MeasureVSamples     (const PinML& Pins, FloatM2D& Result, const FloatM2D& SimulatedValue);


    static  void    MeasureVdiffAverage (const PinM&  Pin,  const PinM&  RefPins, FloatM& Result,   const FloatM&   SimulatedValue);
    static  void    MeasureVdiffAverage (const PinML& Pins, const PinML& RefPins, FloatM1D& Result, const FloatM&   SimulatedValue);
    static  void    MeasureVdiffAverage (const PinML& Pins, const PinML& RefPins, FloatM1D& Result, const FloatM1D& SimulatedValue);


    static  void    MeasureVdiffSamples (const PinM&  Pin,  const PinM&  RefPins, FloatM1D& Result, const FloatM&   SimulatedValue);
    static  void    MeasureVdiffSamples (const PinM&  Pin,  const PinM&  RefPins, FloatM1D& Result, const FloatM1D& SimulatedValue);
    static  void    MeasureVdiffSamples (const PinML& Pins, const PinML& RefPins, FloatM2D& Result, const FloatM&   SimulatedValue);
    static  void    MeasureVdiffSamples (const PinML& Pins, const PinML& RefPins, FloatM2D& Result, const FloatM2D& SimulatedValue);


    static  void    MeasureIAverage     (const PinM&  Pin,  FloatM& Result,   const FloatM&   SimulatedValue);
    static  void    MeasureIAverage     (const PinML& Pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    static  void    MeasureIAverage     (const PinML& Pins, FloatM1D& Result, const FloatM1D& SimulatedValue);


    static  void    MeasureISamples     (const PinM&  Pin,  FloatM1D& Result, const FloatM&   SimulatedValue);
    static  void    MeasureISamples     (const PinM&  Pin,  FloatM1D& Result, const FloatM1D& SimulatedValue);
    static  void    MeasureISamples     (const PinML& Pins, FloatM2D& Result, const FloatM&   SimulatedValue);
    static  void    MeasureISamples     (const PinML& Pins, FloatM2D& Result, const FloatM2D& SimulatedValue);


    static  void    ReadMeasureAverage  (const PinM&  Pin,  FloatM& Result,   const FloatM&   SimulatedValue);
    static  void    ReadMeasureAverage  (const PinML& Pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    static  void    ReadMeasureAverage  (const PinML& Pins, FloatM1D& Result, const FloatM1D& SimulatedValue);


    static  void      ReadMeasureGanged   (const PinML& Pins, FloatM& Result, const FloatM&   SimulatedValue);


    static  void    ReadMeasureSamples  (const PinM&  Pin,  FloatM1D& Result, const FloatM&   SimulatedValue);
    static  void    ReadMeasureSamples  (const PinM&  Pin,  FloatM1D& Result, const FloatM1D& SimulatedValue);
    static  void    ReadMeasureSamples  (const PinML& Pins, FloatM2D& Result, const FloatM&   SimulatedValue);
    static  void    ReadMeasureSamples  (const PinML& Pins, FloatM2D& Result, const FloatM2D& SimulatedValue);


    static  void ReadMeasureCount    (const PinM&  Pin,  UnsignedM& Result,   const UnsignedM&   SimulatedValue);
    static  void ReadMeasureCount    (const PinML& Pins, UnsignedM1D& Result, const UnsignedM&   SimulatedValue);
    static  void ReadMeasureCount    (const PinML& Pins, UnsignedM1D& Result, const UnsignedM1D& SimulatedValue);


    static  void    ReadMeasureWaveform  (const PinM&  Pin,  FloatS& DataSampleRate, FloatM1D& Waveform, const FloatM&   SimulatedWaveform);
    static  void    ReadMeasureWaveform  (const PinM&  Pin,  FloatS& DataSampleRate, FloatM1D& Waveform, const FloatM1D& SimulatedWaveform);
    static  void    ReadMeasureWaveform  (const PinML& Pins, FloatS& DataSampleRate, FloatM2D& Waveform, const FloatM&   SimulatedWaveform);
    static  void    ReadMeasureWaveform  (const PinML& Pins, FloatS& DataSampleRate, FloatM2D& Waveform, const FloatM1D& SimulatedWaveform);
    static  void    ReadMeasureWaveform  (const PinML& Pins, FloatS& DataSampleRate, FloatM2D& Waveform, const FloatM2D& SimulatedWaveform);


    static  void ReadMeasureWaveformCount    (const PinM&  Pin,  UnsignedM& Result,   const UnsignedM&   SimulatedValue);
    static  void ReadMeasureWaveformCount    (const PinML& Pins, UnsignedM1D& Result, const UnsignedM&   SimulatedValue);
    static  void ReadMeasureWaveformCount    (const PinML& Pins, UnsignedM1D& Result, const UnsignedM1D& SimulatedValue);



    static void ReadLeakageResults (const PinML& Pins, VILeakageResultStruct& Results, const VILeakageResultStruct& SimulatedValue);



    // Ripple Execute

    static  void   ConnectRipple    (const PinML& Pins, const VIRippleConnectPathM&   Path, const VIRippleModeM&   Mode);
    static  void   ConnectRipple    (const PinML& Pins, const VIRippleConnectPathM1D& Path, const VIRippleModeM1D& Mode);


    static  void   DisconnectRipple (const PinML& Pins);


    static  void   SetRippleGain    (const PinML& Pins, const FloatM&   Gain);
    static  void   SetRippleGain    (const PinML& Pins, const FloatM1D& Gain);

    // Ripple Get

    static  VIRippleConnectPathM   GetRippleConnectPath (const PinM&  Pin);
    static  VIRippleConnectPathM1D GetRippleConnectPath (const PinML& Pins);


    static  VIRippleModeM          GetRippleMode 		(const PinM&  Pin);
    static  VIRippleModeM1D        GetRippleMode 	    (const PinML& Pins);


    static  FloatM                 GetRippleGain        (const PinM&  Pin);
    static  FloatM1D               GetRippleGain        (const PinML& Pins);


    // Compensation Execute

    static  void    SetDefaultBandwidth (const PinML& Pins);


    static  void    SetBandwidthV       (const PinML& Pins, const VICompensationTypeM&   CompensationType, const FloatM&   Cload);
    static  void    SetBandwidthV       (const PinML& Pins, const VICompensationTypeM1D& CompensationType, const FloatM1D& Cload);


    static BoolM GetAmmeterCompensationState (const PinM& Pins);
    static BoolM1D GetAmmeterCompensationState (const PinML& Pins);


    static void SetAmmeterCompensation (const PinML& Pins, const BoolM& State);
    static void SetAmmeterCompensation (const PinML& Pins, const BoolM1D& State);


    static  void    SetBandwidth        (const PinML& Pins, const FloatM&   Frequency);
    static  void    SetBandwidth        (const PinML& Pins, const FloatM1D& Frequency);


    static  void    SetBandwidthFactors (const PinML& Pins, const FloatM&   T1, const FloatM&   T2, const FloatM&   Gain);
    static  void    SetBandwidthFactors (const PinML& Pins, const FloatM1D& T1, const FloatM1D& T2, const FloatM1D& Gain);


    static  void    GetBandwidthFactors (const PinML& Pins,       FloatM1D& T1,       FloatM1D& T2,       FloatM1D& Gain);

    // Compensation Get

    static  VICompensationTypeM     GetCompensationVType    (const PinM&  Pin);
    static  VICompensationTypeM1D   GetCompensationVType    (const PinML& Pins);


    static  FloatM                  GetCompensationVCload   (const PinM&  Pin);
    static  FloatM1D                GetCompensationVCload   (const PinML& Pins);


    static  FloatM                  GetBandwidth            (const PinM&  Pin);
    static  FloatM1D                GetBandwidth            (const PinML& Pins);



    // Waveform Execute
    /////////////////////////////////////////////////////////////////////////////////////////////
    //  WAVEFORM BASED METHODS - The set interfaces must support "M" arguments that pertain to
    //  settings which are in common to all pins defined in the waveform. The get interfaces must
    //  support returning "M" settings which pertain to the waveform as a whole once again.
    /////////////////////////////////////////////////////////////////////////////////////////////


    static void DefineWaveform(
        const StringS& Waveform,
        const PinML& Pins);
    static void DefineWaveform(
        const StringS& Waveform,
        const PinML& Pins,
        const VIForceTypeS& ForceType);


    static void DefineSineWaveform(
        const StringS& Waveform,
        const PinML& Pins,
        const FloatM& Amplitude,
        const FloatM& Offset,
        const FloatM& Frequency,
        const FloatM& Phase,
        const UnsignedM& Samples);
    static void DefineSineWaveform(
        const StringS& Waveform,
        const PinML& Pins,
        const FloatM& Amplitude,
        const FloatM& Offset,
        const FloatM& Frequency,
        const FloatM& Phase,
        const UnsignedM& Samples,
        const VIForceTypeS& ForceType);


    static void DefineRampWaveform(
        const StringS& Waveform,
        const PinML& Pins,
        const FloatM& StartLevel,
        const FloatM& StopLevel,
        const UnsignedM& Samples);
    static void DefineRampWaveform(
        const StringS& Waveform,
        const PinML& Pins,
        const FloatM& StartLevel,
        const FloatM& StopLevel,
        const UnsignedM& Samples,
        const VIForceTypeS& ForceType);


    static void DefineTriangleWaveform(
        const StringS& Waveform,
        const PinML& Pins,
        const FloatM& StartLevel,
        const FloatM& PeakLevel,
        const UnsignedM& Samples);
    static void DefineTriangleWaveform(
        const StringS& Waveform,
        const PinML& Pins,
        const FloatM& StartLevel,
        const FloatM& PeakLevel,
        const UnsignedM& Samples,
        const VIForceTypeS& ForceType);


    static VIWaveformTypeS GetWaveformType(const StringS& Waveform);


    static VIForceTypeS GetWaveformForceType(const StringS& Waveform);


    static UnsignedM GetWaveformSamples(const StringS& Waveform);


    static void SetWaveformSampleRate(const StringS& Waveform, const FloatM& SampleRate);


    static FloatM1D GetWaveformSampleRate(const StringS& Waveform, const PinML& Pins);


    static void SetWaveformRange(const StringS& Waveform, const FloatM& Range);


    static FloatM1D GetWaveformRange(const StringS& Waveform, const PinML& Pins);


    static void SetWaveformLoopCount(const StringS& Waveform, const UnsignedM& Count);


    static UnsignedM GetWaveformLoopCount(const StringS& Waveform);

    // Access to sine waveform specific data

    static FloatM GetSineWaveformAmplitude(const StringS& Waveform);


    static FloatM GetSineWaveformOffset(const StringS& Waveform);


    static FloatM GetSineWaveformPhase(const StringS& Waveform);


    static FloatM GetSineWaveformFrequency(const StringS& Waveform);

    // Access to ramp waveform specific data

    static FloatM GetRampWaveformStartLevel(const StringS& Waveform);


    static FloatM GetRampWaveformStopLevel(const StringS& Waveform);

    // Access to triangle waveform specific data

    static FloatM GetTriangleWaveformStartLevel(const StringS& Waveform);


    static FloatM GetTriangleWaveformPeakLevel(const StringS& Waveform);


    static void LoadWaveform(const StringS& Waveform);
    static void LoadWaveform(const StringS& Waveform, const FloatS1D& Data);
    static void LoadWaveform(const StringS& Waveform, const FloatM1D& Data);


    static void SelectWaveform(const StringS& Waveform, const PinML& Pins);
    static void SelectWaveform(
        const StringS& Waveform,
        const PinML& Pins,
        const UnsignedM& Offset,
        const UnsignedM& Samples);


    static void PrepareWaveform();


    static void StartWaveform(const PinML& Pins);


    static void StopWaveform(const PinML& Pins);


    static void DeleteWaveform(const StringS& Waveform);


    static void DeleteAllWaveforms();


    static StringS1D GetWaveformNames(const PinM& Pin);




    static  void    SetTransientLimits (const PinML& pins, const VIMeasureTypeS& VIMode,
    								const VITransientStatusS& LimMode,
    								const FloatM& HighLimit, const FloatM& LowLimit );
    static  void    SetTransientLimits (const PinML& pins, const VIMeasureTypeS& VIMode,
    								const VITransientStatusS& LimMode,
    								const FloatM1D& HighLimit, const FloatM1D& LowLimit );


    static  void    EnableTransientDetect (const PinML& pins);


    static  void    DisableTransientDetect (const PinML& pins);


    static  BoolM    GetTransientEnable(const PinM&  Pin);
    static  BoolM1D  GetTransientEnable(const PinML& Pins);


    static  VITransientStatusM   GetTransientMode (const PinM& Pin);
	static  VITransientStatusM1D GetTransientMode (const PinML& Pins);


    static  VIMeasureTypeM   GetTransientType (const PinM& Pin);
	static  VIMeasureTypeM1D GetTransientType (const PinML& Pins);


    static  FloatM   GetTransientHighLimit (const PinM& Pin);
	static  FloatM1D GetTransientHighLimit (const PinML& Pins);


    static  FloatM   GetTransientLowLimit (const PinM& Pin);
    static  FloatM1D GetTransientLowLimit (const PinML& Pins);





    static void DefineSequence (const StringS& Sequence, const PinML& Pins);


    static void AddWavelet (const StringS& Sequence, const VILeakageWavelet& Settings);


    static void EndSequence (const StringS& Sequence);


    static void DeleteSequence (const StringS& Sequence);


    static void DeleteAllSequences ();


    static StringS1D GetSequenceNames (const PinM& Pin);


    static UnsignedS GetWaveletCount (const StringS& Sequence);


    static void GetWaveletSettings (const StringS& Sequence, const UnsignedS& Index, VILeakageWavelet& Settings);





    static void StartSequence (const StringS& Sequence, const PinML& Pins);


    static void StopSequence (const PinML& Pins);




    // Miscellaneous Execute

    static  void    SetTimeout      (const FloatS& time);


    static  void 	EnableAutomaticRails (const PinML& Pins);


    static  void    SetRailsV       (const PinML& Pins, const FloatM&   Vmax, const FloatM&   Vmin);
    static  void    SetRailsV       (const PinML& Pins, const FloatM1D& Vmax, const FloatM1D& Vmin);
    static  void    SetRailsV       (const PinML& Pins, const FloatM&   Vmax, const FloatM&   Vmin, const VIRailsModeM& RailsMode);
    static  void    SetRailsV       (const PinML& Pins, const FloatM1D& Vmax, const FloatM1D& Vmin, const VIRailsModeM1D& RailsMode);


    static  BoolM   Wait            (const PinM&  Pin);
    static  BoolM1D Wait            (const PinML& Pins);


    static  BoolM   WaitForCharge   (const PinM&  Pin);
    static  BoolM1D WaitForCharge   (const PinML& Pins);


    static  FloatS      GetTimeout  (void);


    static  void    SetChargeWaitThreshold      (const PinML& Pins, const FloatM& threshold);
    static  void    SetChargeWaitThreshold      (const PinML& Pins, const FloatM1D& threshold);


    static  FloatM      GetChargeWaitThreshold  (const PinM&  Pin);
    static  FloatM1D    GetChargeWaitThreshold  (const PinML&  Pins);


    static  BoolM    SetKelvinAlarmThreshold      (const PinM& Pins,  const FloatM& Vthreshold);
    static  BoolM1D  SetKelvinAlarmThreshold      (const PinML& Pins, const FloatM& Vthreshold);
    static  BoolM1D  SetKelvinAlarmThreshold      (const PinML& Pins, const FloatM1D& Vthreshold);


    static  FloatM      GetKelvinAlarmThreshold  (const PinM&  Pin);
    static  FloatM1D    GetKelvinAlarmThreshold  (const PinML&  Pins);


    static void TestKelvin(const PinML& pins, VITestKelvinResultStruct& Results, const FloatM2D& SimulatedMeasureVoltage = UTL_VOID, const FloatM1D& Iforce = UTL_VOID, const FloatM1D& Rload = UTL_VOID, const FloatS& SettlingDelay = UTL_VOID, const VITestKelvinPathS& TestKelvinPath = VI_TEST_KELVIN_DEFAULT);


    static void GetTestKelvinLimits(const PinML &Pins, FloatM2D &LowLimit, FloatM2D &HighLimit, const FloatM1D &Iforce = UTL_VOID, const FloatM1D &Rload = UTL_VOID, const VITestKelvinPathS &TestKelvinPath = VI_TEST_KELVIN_DEFAULT);


    static  IntM   		ReadAlarms  (const PinM&  Pin);
    static  IntM1D 		ReadAlarms  (const PinML& Pins);
    static  IntM   		ReadAlarms  (const PinM&  Pin, const IntS alarmsToClear);
    static  IntM1D 		ReadAlarms  (const PinML& Pins, const IntS alarmsToClear);


    static  FloatM 	ReadDutyCycleCredit (const PinM&  Pin);
    static  FloatM1D	ReadDutyCycleCredit (const PinML& Pins);


    static  FloatM      GetRailVmax (const PinM&  Pin);
    static  FloatM1D    GetRailVmax (const PinML& Pins);


    static  FloatM      GetRailVmin (const PinM&  Pin);
    static  FloatM1D    GetRailVmin (const PinML& Pins);


    static  VIRailsModeM    GetRailsMode(const PinM&  Pin);
    static  VIRailsModeM1D  GetRailsMode(const PinML& Pins);


    static  BoolM    GetAutoRailsState(const PinM&  Pin);
    static  BoolM1D  GetAutoRailsState(const PinML& Pins);


    static  void        SetSource (const PinML& Pins, const VISourceS& Source);


    static  VISourceM   GetSource (const PinM&  Pin);
    static  VISourceM1D GetSource (const PinML& Pins);


    static  void          SetAccuracy (const PinML& Pins, const VIAccuracyS& Accuracy);


    static  VIAccuracyM   GetAccuracy (const PinM&  Pin);
    static  VIAccuracyM1D GetAccuracy (const PinML& Pins);


    static  FloatM    ReadOutputResistance (const PinM&  Pin);
    static  FloatM1D  ReadOutputResistance (const PinML& Pins);


    static  void        GetConstraints(const PinML& Pins, VI_CONSTR Property, IntS1D&      MaxConstraint, IntS1D&      MinConstraint);
    static  void        GetConstraints(const PinML& Pins, VI_CONSTR Property, UnsignedS1D& MaxConstraint, UnsignedS1D& MinConstraint);
    static  void        GetConstraints(const PinML& Pins, VI_CONSTR Property, FloatS1D&    MaxConstraint, FloatS1D&    MinConstraint);


    static UnsignedM   GetAlarmMask(const PinM& Pins);
    static UnsignedM1D GetAlarmMask(const PinML& Pins);


    // for VI_ALARM_ACTION_ALTER_MASKING and VI_ALARM_ACTION_GET_MASKING
    static void ManageAlarms(const PinM& Pin,   const VIAlarmsActionS& Action, UnsignedM& AlarmMask,   UnsignedM& AlarmUnmask);
    static void ManageAlarms(const PinML& Pins, const VIAlarmsActionS& Action, UnsignedM1D& AlarmMask, UnsignedM1D& AlarmUnmask);

    // for VI_ALARM_ACTION_GET_CONDITION
    static void ManageAlarms(const PinM& Pin,   const VIAlarmsActionS& Action, const IntM& AlarmType,   UnsignedM& AlarmConditions);
    static void ManageAlarms(const PinML& Pins, const VIAlarmsActionS& Action, const IntM1D& AlarmType, UnsignedM1D& AlarmConditions);

    // for VI_ALARM_ACTION_GET_DLOG_STR
    static void ManageAlarms(const PinM& Pin,   const VIAlarmsActionS& Action, const IntM& AlarmType,   StringM& AlarmDlog);
    static void ManageAlarms(const PinML& Pins, const VIAlarmsActionS& Action, const IntM1D& AlarmType, StringM1D& AlarmDlog);

    // for VI_ALARM_ACTION_DISPLAY_REPORT
    static void ManageAlarms(const PinM& Pin,   const VIAlarmsActionS& Action, const UnsignedS& TestId = UTL_VOID);
    static void ManageAlarms(const PinML& Pins, const VIAlarmsActionS& Action, const UnsignedS& TestId = UTL_VOID);





    static void DefineCalibration (const StringS &CalibrationContext, const PinM &DMMPin);


    static void AddCalibrationRow(const StringS &CalibrationContext, const PinML &Pins, const VICalibrationModeS &Mode, const FloatS &ValueMin, const FloatS &ValueMax, const BoolS &TriggerOnLotChange = UTL_VOID, const FloatS &TriggerOnThermalDrift = UTL_VOID, const UnsignedS &TriggerOnExpirationDuration = UTL_VOID, const FloatS &TriggerOnDeviation = UTL_VOID, const UnsignedS &TriggerOnCallCount = UTL_VOID);
    static void AddCalibrationRow(const StringS &CalibrationContext, const PinML &Pins, const PinML &RefPins, const VICalibrationModeS &Mode, const FloatS &ValueMin, const FloatS &ValueMax, const BoolS &TriggerOnLotChange = UTL_VOID, const FloatS &TriggerOnThermalDrift = UTL_VOID, const UnsignedS &TriggerOnExpirationDuration = UTL_VOID, const FloatS &TriggerOnDeviation = UTL_VOID, const UnsignedS &TriggerOnCallCount = UTL_VOID);


    static void EndCalibration (const StringS &CalibrationContext);


    static void DeleteCalibration (const StringS &CalibrationContext);


    static bool IsCalibrationValid (const StringS &CalibrationContext);


    static TMResultM SetActiveCalibration (const StringS &CalibrationContext, const VICalibrationTypeS &CalType = VI_CALIBRATION_CHECK_AND_EXECUTE);


    static void SetStandardCalibration ();


    static StringM GetActiveCalibration ();


    static StringS1D GetCalibrationNames ();


    static PinM GetCalibrationDMMPin (const StringS &CalibrationContext);


    static UnsignedS GetCalibrationRowCount (const StringS &CalibrationContext);


    static void GetCalibrationRow (const StringS &CalibrationContext, const UnsignedS &Index, VICalibrationRow &CalibrationRow);


    UTL_VI( void );
    ~UTL_VI();

    friend class UTL_VIDIAG;

    //this is used to return the ref Pin to the user.  Its written in the differential measure function.
    static const PinML& GetCurrentRefPins()  {return CurrentRefPins; }

    private:
    static void SetCurrentRefPins( const PinML& RefPins) {    CurrentRefPins =  RefPins;   }
    static PinML CurrentRefPins;
};//class UTL_VI

extern  UTL_VI VI;      /* Instantiated class for the "VI.*" API calls */

}   // namespace UTL

