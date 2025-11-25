/*****************************************************************************
 *                             I V I - S C O P E                             *
 *---------------------------------------------------------------------------*
 *    Copyright (c) National Instruments 1998.  All Rights Reserved.         *
 *---------------------------------------------------------------------------*
 *                                                                           *
 * Title:       iviscope.h                                                   * 
 * Purpose:     IviScope Class declarations for the Fundamental and Extended * 
 *              Capabilities.                                                * 
 *                                                                           *
 *****************************************************************************/

#ifndef __IVISCOPE_HEADER
#define __IVISCOPE_HEADER

#include <ivi.h>

#if defined(__cplusplus) || defined(__cplusplus__)
extern "C" {
#endif

/****************************************************************************
 *----------------- Instrument Driver Revision Information -----------------*
 ****************************************************************************/

#define IVISCOPE_MAJOR_VERSION                  1
#define IVISCOPE_MINOR_VERSION                  0

/****************************************************************************
 *------------------------------ Useful Macros -----------------------------*
 ****************************************************************************/

    /* Defined values for maxTime parameter to the waveform acquisition and measurement functions */
#define IVISCOPE_VAL_MAX_TIME_INFINITE          IVI_VAL_MAX_TIME_INFINITE
#define IVISCOPE_VAL_MAX_TIME_IMMEDIATE         IVI_VAL_MAX_TIME_IMMEDIATE

    /* Defined values for the status parameter of the IviScope_AcquisitionStatus function */
#define IVISCOPE_VAL_ACQ_COMPLETE               1
#define IVISCOPE_VAL_ACQ_IN_PROGRESS            0
#define IVISCOPE_VAL_ACQ_STATUS_UNKNOWN         -1

    /* 
        Values used in waveforms to indicate empty elements: 
        IVISCOPE_VAL_INVALID_WFM_VOLTAGE is returned;
        compare if a value is > IVISCOPE_VAL_MAX_VALID_WFM_VOLTAGE. 
    */
#define IVISCOPE_VAL_MAX_VALID_WFM_VOLTAGE          1.0E+300
#define IVISCOPE_VAL_INVALID_WFM_VOLTAGE            1.0E+301

    /* Defined values for the measurementFunction parameter of the IviScope_ReadWaveformMeasurment function */
#define IVISCOPE_VAL_RISE_TIME                          0      
#define IVISCOPE_VAL_FALL_TIME                          1      
#define IVISCOPE_VAL_FREQUENCY                          2
#define IVISCOPE_VAL_PERIOD                             3   
#define IVISCOPE_VAL_VOLTAGE_RMS                        4
#define IVISCOPE_VAL_VOLTAGE_PEAK_TO_PEAK               5
#define IVISCOPE_VAL_VOLTAGE_MAX                        6           
#define IVISCOPE_VAL_VOLTAGE_MIN                        7
#define IVISCOPE_VAL_VOLTAGE_HIGH                       8           
#define IVISCOPE_VAL_VOLTAGE_LOW                        9
#define IVISCOPE_VAL_VOLTAGE_AVERAGE                    10
#define IVISCOPE_VAL_WIDTH_NEG                          11
#define IVISCOPE_VAL_WIDTH_POS                          12
#define IVISCOPE_VAL_DUTY_CYCLE_NEG                     13
#define IVISCOPE_VAL_DUTY_CYCLE_POS                     14
#define IVISCOPE_VAL_AMPLITUDE                          15  
#define IVISCOPE_VAL_VOLTAGE_CYCLE_RMS                  16
#define IVISCOPE_VAL_VOLTAGE_CYCLE_AVERAGE              17
#define IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE   1000

/****************************************************************************
 *-------------------- IviScope Class Attribute Defines --------------------*
 ****************************************************************************/

    /*- IVI Inherent Attributes --------------------------------------------*/

#define IVISCOPE_ATTR_CACHE                     IVI_ATTR_CACHE                      /* ViBoolean */ 
#define IVISCOPE_ATTR_DEFER_UPDATE              IVI_ATTR_DEFER_UPDATE               /* ViBoolean */
#define IVISCOPE_ATTR_RETURN_DEFERRED_VALUES    IVI_ATTR_RETURN_DEFERRED_VALUES     /* ViBoolean */
#define IVISCOPE_ATTR_SIMULATE                  IVI_ATTR_SIMULATE                   /* ViBoolean */
#define IVISCOPE_ATTR_SPY                       IVI_ATTR_SPY                        /* ViBoolean */
#define IVISCOPE_ATTR_RANGE_CHECK               IVI_ATTR_RANGE_CHECK                /* ViBoolean */
#define IVISCOPE_ATTR_USE_SPECIFIC_SIMULATION   IVI_ATTR_USE_SPECIFIC_SIMULATION    /* ViBoolean, hidden */
#define IVISCOPE_ATTR_INTERCHANGE_CHECK         IVI_ATTR_INTERCHANGE_CHECK          /* ViBoolean */
#define IVISCOPE_ATTR_PRIMARY_ERROR             IVI_ATTR_PRIMARY_ERROR              /* ViStatus  */
#define IVISCOPE_ATTR_SECONDARY_ERROR           IVI_ATTR_SECONDARY_ERROR            /* ViStatus  */
#define IVISCOPE_ATTR_ERROR_ELABORATION         IVI_ATTR_ERROR_DESCRIPTION          /* ViStirng  */
#define IVISCOPE_ATTR_NUM_CHANNELS              IVI_ATTR_NUM_CHANNELS               /* ViInt32, Read-only   */
#define IVISCOPE_ATTR_GROUP_CAPABILITIES        IVI_ATTR_GROUP_CAPABILITIES         /* ViString  */
#define IVISCOPE_ATTR_FUNCTION_CAPABILITIES     IVI_ATTR_FUNCTION_CAPABILITIES      /* ViString  */
#define IVISCOPE_ATTR_ATTRIBUTE_CAPABILITIES    IVI_ATTR_ATTRIBUTE_CAPABILITIES     /* ViString  */
#define IVISCOPE_ATTR_ENGINE_MAJOR_VERSION      IVI_ATTR_ENGINE_MAJOR_VERSION       /* ViInt32   */
#define IVISCOPE_ATTR_ENGINE_MINOR_VERSION      IVI_ATTR_ENGINE_MINOR_VERSION       /* ViInt32   */
#define IVISCOPE_ATTR_CLASS_MAJOR_VERSION       IVI_ATTR_CLASS_MAJOR_VERSION        /* ViInt32   */
#define IVISCOPE_ATTR_CLASS_MINOR_VERSION       IVI_ATTR_CLASS_MINOR_VERSION        /* ViInt32   */
#define IVISCOPE_ATTR_CLASS_REVISION            IVI_ATTR_CLASS_REVISION             /* ViString  */
#define IVISCOPE_ATTR_DRIVER_MAJOR_VERSION      IVI_ATTR_DRIVER_MAJOR_VERSION       /* ViInt32   */
#define IVISCOPE_ATTR_DRIVER_MINOR_VERSION      IVI_ATTR_DRIVER_MINOR_VERSION       /* ViInt32   */
#define IVISCOPE_ATTR_DRIVER_REVISION           IVI_ATTR_DRIVER_REVISION            /* ViString  */
#define IVISCOPE_ATTR_QUERY_INSTR_STATUS        IVI_ATTR_QUERY_INSTR_STATUS         /* ViBoolean */

    /*- IviScope Fundamental Attributes -------------------------------------*/

    /*- Vertical Subsystem -*/
#define IVISCOPE_ATTR_VERTICAL_RANGE            (IVI_CLASS_PUBLIC_ATTR_BASE  + 1L)   /* ViReal64,  Multi-Channel */
#define IVISCOPE_ATTR_VERTICAL_OFFSET           (IVI_CLASS_PUBLIC_ATTR_BASE  + 2L)   /* ViReal64,  Multi-Channel */
#define IVISCOPE_ATTR_VERTICAL_COUPLING         (IVI_CLASS_PUBLIC_ATTR_BASE  + 3L)   /* ViInt32,   Multi-Channel */
#define IVISCOPE_ATTR_PROBE_ATTENUATION         (IVI_CLASS_PUBLIC_ATTR_BASE  + 4L)   /* ViReal64,  Multi-Channel */
#define IVISCOPE_ATTR_CHANNEL_ENABLED           (IVI_CLASS_PUBLIC_ATTR_BASE  + 5L)   /* ViBoolean, Multi-Channel */
#define IVISCOPE_ATTR_BANDWIDTH                 (IVI_CLASS_PUBLIC_ATTR_BASE  + 6L)   /* ViReal64,  Multi-Channel */
    
    /*- Horizontal Subsystem -*/
#define IVISCOPE_ATTR_HORZ_TIME_PER_RECORD      (IVI_CLASS_PUBLIC_ATTR_BASE  + 7L)   /* ViReal64  */
#define IVISCOPE_ATTR_HORZ_RECORD_LENGTH        (IVI_CLASS_PUBLIC_ATTR_BASE  + 8L)   /* ViInt32, Read-only  */
#define IVISCOPE_ATTR_HORZ_MIN_NUM_PTS          (IVI_CLASS_PUBLIC_ATTR_BASE  + 9L)   /* ViInt32   */
#define IVISCOPE_ATTR_HORZ_SAMPLE_RATE          (IVI_CLASS_PUBLIC_ATTR_BASE  + 10L)  /* ViReal64, Read-only */
#define IVISCOPE_ATTR_HORZ_RECORD_REF_POSITION  (IVI_CLASS_PUBLIC_ATTR_BASE  + 11L)  /* ViReal64 in percentage of record length  */

    /*- Triggering Subsystem -*/
#define IVISCOPE_ATTR_TRIGGER_TYPE              (IVI_CLASS_PUBLIC_ATTR_BASE  + 12L)  /* ViInt32   */
#define IVISCOPE_ATTR_TRIGGER_SOURCE            (IVI_CLASS_PUBLIC_ATTR_BASE  + 13L)  /* ViString  */
#define IVISCOPE_ATTR_TRIGGER_DELAY_TIME        (IVI_CLASS_PUBLIC_ATTR_BASE  + 15L)  /* ViReal64  */
#define IVISCOPE_ATTR_TRIGGER_HOLDOFF           (IVI_CLASS_PUBLIC_ATTR_BASE  + 16L)  /* ViReal64  */

    /*- Edge Triggering Attributes -*/
#define IVISCOPE_ATTR_TRIGGER_LEVEL             (IVI_CLASS_PUBLIC_ATTR_BASE  + 17L)  /* ViReal64  */
#define IVISCOPE_ATTR_TRIGGER_SLOPE             (IVI_CLASS_PUBLIC_ATTR_BASE  + 18L)  /* ViInt32   */
#define IVISCOPE_ATTR_TRIGGER_COUPLING          (IVI_CLASS_PUBLIC_ATTR_BASE  + 14L)  /* ViInt32   */
    
    /*- Attributes used for waveform interpolation -*/
#define IVISCOPE_ATTR_INTERPOLATION             (IVI_CLASS_PUBLIC_ATTR_BASE  + 19L)  /* ViInt32   */

    /*- IviScope Extended Attributes ----------------------------------------*/

    /*- IviScopeTVTrigger Extension Group -*/
#define IVISCOPE_ATTR_TV_TRIGGER_SIGNAL_TYPE    (IVI_CLASS_PUBLIC_ATTR_BASE + 201L) /* ViInt32   */
#define IVISCOPE_ATTR_TV_TRIGGER_FIELD          (IVI_CLASS_PUBLIC_ATTR_BASE + 202L) /* ViInt32   */
#define IVISCOPE_ATTR_TV_TRIGGER_LINE           (IVI_CLASS_PUBLIC_ATTR_BASE + 203L) /* ViInt32   */
#define IVISCOPE_ATTR_TV_TRIGGER_POLARITY       (IVI_CLASS_PUBLIC_ATTR_BASE + 204L) /* ViInt32   */

    /*- IviScopeRuntTrigger Extension Group -*/
#define IVISCOPE_ATTR_RUNT_HIGH_THRESHOLD       (IVI_CLASS_PUBLIC_ATTR_BASE + 301L) /* ViReal64  */
#define IVISCOPE_ATTR_RUNT_LOW_THRESHOLD        (IVI_CLASS_PUBLIC_ATTR_BASE + 302L) /* ViReal64  */
#define IVISCOPE_ATTR_RUNT_POLARITY             (IVI_CLASS_PUBLIC_ATTR_BASE + 303L) /* ViInt32   */

    /*- IviScopeGlitchTrigger Extension Group -*/
#define IVISCOPE_ATTR_GLITCH_WIDTH              (IVI_CLASS_PUBLIC_ATTR_BASE + 401L) /* ViReal64  */
#define IVISCOPE_ATTR_GLITCH_POLARITY           (IVI_CLASS_PUBLIC_ATTR_BASE + 402L) /* ViInt32   */

    /*- IviScopeWidthTrigger Extension Group -*/
#define IVISCOPE_ATTR_WIDTH_LOW_THRESHOLD       (IVI_CLASS_PUBLIC_ATTR_BASE + 501L) /* ViReal64  */
#define IVISCOPE_ATTR_WIDTH_HIGH_THRESHOLD      (IVI_CLASS_PUBLIC_ATTR_BASE + 502L) /* ViReal64  */
#define IVISCOPE_ATTR_WIDTH_POLARITY            (IVI_CLASS_PUBLIC_ATTR_BASE + 503L) /* ViInt32   */
#define IVISCOPE_ATTR_WIDTH_CONDITION           (IVI_CLASS_PUBLIC_ATTR_BASE + 504L) /* ViInt32   */

    /*- IviScopeWaveformMeas Extension Group -*/
#define IVISCOPE_ATTR_MEAS_HIGH_REF             (IVI_CLASS_PUBLIC_ATTR_BASE + 607L) /* ViReal64, Percentage */
#define IVISCOPE_ATTR_MEAS_LOW_REF              (IVI_CLASS_PUBLIC_ATTR_BASE + 608L) /* ViReal64, Percentage */
#define IVISCOPE_ATTR_MEAS_MID_REF              (IVI_CLASS_PUBLIC_ATTR_BASE + 609L) /* ViReal64, Percentage */

    /*- IviScope Miscellaneous Extensions -*/
#define IVISCOPE_ATTR_ACQUISITION_TYPE          (IVI_CLASS_PUBLIC_ATTR_BASE + 101L) /* ViInt32    */
#define IVISCOPE_ATTR_TRIGGER_MODIFIER          (IVI_CLASS_PUBLIC_ATTR_BASE + 102L) /* ViInt32   */
#define IVISCOPE_ATTR_INPUT_IMPEDANCE           (IVI_CLASS_PUBLIC_ATTR_BASE + 103L) /* ViReal64  */
#define IVISCOPE_ATTR_NUM_AVERAGES              (IVI_CLASS_PUBLIC_ATTR_BASE + 104L) /* ViInt32   */
#define IVISCOPE_ATTR_NUM_ENVELOPES             (IVI_CLASS_PUBLIC_ATTR_BASE + 105L) /* ViInt32   */
#define IVISCOPE_ATTR_SAMPLE_MODE               (IVI_CLASS_PUBLIC_ATTR_BASE + 106L) /* ViInt32, R/O  */
#define IVISCOPE_ATTR_INITIATE_CONTINUOUS       (IVI_CLASS_PUBLIC_ATTR_BASE + 107L) /* ViBoolean */
#define IVISCOPE_ATTR_PROBE_SENSE_VALUE         (IVI_CLASS_PUBLIC_ATTR_BASE + 108L) /* ViReal64, R/O */

/*****************************************************************************
 *---------------- IviScope Class Attribute Value Defines -------------------*
 *****************************************************************************/

    /*- Defined values for IVISCOPE_ATTR_VERTICAL_COUPLING -*/
#define IVISCOPE_VAL_AC                         0
#define IVISCOPE_VAL_DC                         1
#define IVISCOPE_VAL_GND                        2
#define IVISCOPE_VAL_VERTICAL_COUPLING_CLASS_EXT_BASE    100
#define IVISCOPE_VAL_VERTICAL_COUPLING_SPECIFIC_EXT_BASE 1000

    /*- Defined values for IVISCOPE_ATTR_TRIGGER_TYPE -*/
#define IVISCOPE_VAL_EDGE                              1
#define IVISCOPE_VAL_TRIGGER_TYPE_CLASS_EXT_BASE     100
#define IVISCOPE_VAL_TRIGGER_TYPE_SPECIFIC_EXT_BASE 1000

    /*- Defined extended values for IVISCOPE_ATTR_TRIGGER_TYPE -*/
#define IVISCOPE_VAL_WIDTH                      (IVISCOPE_VAL_TRIGGER_TYPE_CLASS_EXT_BASE + 1)
#define IVISCOPE_VAL_RUNT                       (IVISCOPE_VAL_TRIGGER_TYPE_CLASS_EXT_BASE + 2)
#define IVISCOPE_VAL_GLITCH                     (IVISCOPE_VAL_TRIGGER_TYPE_CLASS_EXT_BASE + 3)
#define IVISCOPE_VAL_STATE                      (IVISCOPE_VAL_TRIGGER_TYPE_CLASS_EXT_BASE + 4)
#define IVISCOPE_VAL_PATTERN                    (IVISCOPE_VAL_TRIGGER_TYPE_CLASS_EXT_BASE + 5)
#define IVISCOPE_VAL_TV                         (IVISCOPE_VAL_TRIGGER_TYPE_CLASS_EXT_BASE + 6)

    /*- Defined values for IVISCOPE_ATTR_TRIGGER_SLOPE -*/
#define IVISCOPE_VAL_POSITIVE                   1
#define IVISCOPE_VAL_NEGATIVE                   0

    /*- Defined values for IVISCOPE_ATTR_TRIGGER_SOURCE -*/
#define IVISCOPE_VAL_IMMEDIATE                  "VAL_IMMEDIATE"
#define IVISCOPE_VAL_EXTERNAL                   "VAL_EXTERNAL"
#define IVISCOPE_VAL_SW_TRIG_FUNC               "VAL_SW_TRIG_FUNC"
#define IVISCOPE_VAL_AC_LINE                    "VAL_AC_LINE"
    /*  
        In addition to the above defines, IVISCOPE_ATTR_TRIGGER_SOURCE takes any defined 
        channel name or string representation of a channel number 
    */

    /*- Defined extended values for IVISCOPE_ATTR_PROBE_ATTENUATION -*/
#define IVISCOPE_VAL_PROBE_SENSE_ON             -1

    /*- Defined extended values for IVISCOPE_ATTR_TRIGGER_SOURCE -*/
#define IVISCOPE_VAL_GPIB_GET                   "VAL_GPIB_GET"
#define IVISCOPE_VAL_TTL0                       "VAL_TTL0"
#define IVISCOPE_VAL_TTL1                       "VAL_TTL1"
#define IVISCOPE_VAL_TTL2                       "VAL_TTL2"
#define IVISCOPE_VAL_TTL3                       "VAL_TTL3"
#define IVISCOPE_VAL_TTL4                       "VAL_TTL4"
#define IVISCOPE_VAL_TTL5                       "VAL_TTL5"
#define IVISCOPE_VAL_TTL6                       "VAL_TTL6"
#define IVISCOPE_VAL_TTL7                       "VAL_TTL7"
#define IVISCOPE_VAL_ECL0                       "VAL_ECL0"
#define IVISCOPE_VAL_ECL1                       "VAL_ECL1"
#define IVISCOPE_VAL_PXI_STAR                   "VAL_PXI_STAR"
#define IVISCOPE_VAL_RTSI_0                     "VAL_RTSI_0"
#define IVISCOPE_VAL_RTSI_1                     "VAL_RTSI_1"
#define IVISCOPE_VAL_RTSI_2                     "VAL_RTSI_2"
#define IVISCOPE_VAL_RTSI_3                     "VAL_RTSI_3"
#define IVISCOPE_VAL_RTSI_4                     "VAL_RTSI_4"
#define IVISCOPE_VAL_RTSI_5                     "VAL_RTSI_5"
#define IVISCOPE_VAL_RTSI_6                     "VAL_RTSI_6"

    /*- Defined values for IVISCOPE_ATTR_TRIGGER_COUPLING -*/
/* #define IVISCOPE_VAL_AC                      DEFINED ABOVE */
/* #define IVISCOPE_VAL_DC                      DEFINED ABOVE */
#define IVISCOPE_VAL_TRIGGER_COUPLING_CLASS_EXT_BASE    100
#define IVISCOPE_VAL_TRIGGER_COUPLING_SPECIFIC_EXT_BASE 1000

    /*- Defined values for IVISCOPE_ATTR_INTERPOLATION -*/
#define IVISCOPE_VAL_NO_INTERPOLATION           1  
#define IVISCOPE_VAL_SINE_X                     2  /* default */
#define IVISCOPE_VAL_LINEAR                     3
#define IVISCOPE_VAL_INTERPOLATION_CLASS_EXT_BASE       100
#define IVISCOPE_VAL_INTERPOLATION_SPECIFIC_EXT_BASE    1000
    
    /*- Defined values for IVISCOPE_ATTR_TV_TRIGGER_SIGNAL_TYPE -*/
#define IVISCOPE_VAL_NTSC                       1
#define IVISCOPE_VAL_PAL                        2
#define IVISCOPE_VAL_SECAM                      3
#define IVISCOPE_VAL_TV_SIGNAL_TYPE_CLASS_EXT_BASE      100
#define IVISCOPE_VAL_TV_SIGNAL_TYPE_SPECIFIC_EXT_BASE   1000

    /*- Defined values for extended attribute IVISCOPE_ATTR_TV_TRIGGER_FIELD -*/
#define IVISCOPE_VAL_TV_FIELD1                  1
#define IVISCOPE_VAL_TV_FIELD2                  2
#define IVISCOPE_VAL_TV_ANY_FIELD               -1
#define IVISCOPE_VAL_TV_TRIGGER_FIELD_CLASS_EXT_BASE     100
#define IVISCOPE_VAL_TV_TRIGGER_FIELD_SPECIFIC_EXT_BASE  1000

    /*- Defined values for IVISCOPE_ATTR_TV_POLARITY -*/
#define IVISCOPE_VAL_TV_POSITIVE                1
#define IVISCOPE_VAL_TV_NEGATIVE                2

    /*- Defined values for IVISCOPE_ATTR_RUNT_POLARITY -*/
#define IVISCOPE_VAL_RUNT_POSITIVE              1
#define IVISCOPE_VAL_RUNT_NEGATIVE              2
#define IVISCOPE_VAL_RUNT_EITHER                3

    /*- Defined values for IVISCOPE_ATTR_GLITCH_POLARITY -*/
#define IVISCOPE_VAL_GLITCH_POSITIVE            1
#define IVISCOPE_VAL_GLITCH_NEGATIVE            2
#define IVISCOPE_VAL_GLITCH_EITHER              3

    /*- Defined values for IVISCOPE_ATTR_WIDTH_POLARITY -*/
#define IVISCOPE_VAL_WIDTH_POSITIVE             1
#define IVISCOPE_VAL_WIDTH_NEGATIVE             2
    
    /*- Defined values for IVISCOPE_ATTR_WIDTH_CONDITION -*/
#define IVISCOPE_VAL_WIDTH_WITHIN               1
#define IVISCOPE_VAL_WIDTH_OUTSIDE              2

    /*- Defined values for IVISCOPE_ATTR_ACQUISITION_TYPE -*/
#define IVISCOPE_VAL_NORMAL                     0   /* default -*/
#define IVISCOPE_VAL_PEAK_DETECT                1   
#define IVISCOPE_VAL_HI_RES                     2   
#define IVISCOPE_VAL_ENVELOPE                   3   
#define IVISCOPE_VAL_AVERAGE                    4
#define IVISCOPE_VAL_ACQ_TYPE_CLASS_EXT_BASE    100
#define IVISCOPE_VAL_ACQ_TYPE_SPECIFIC_EXT_BASE 1000

    /* 
        Defined value for IVISCOPE_ATTR_NUM_AVERAGES and 
        IVISCOPE_ATTR_NUM_ENVELOPES 
    */
#define IVISCOPE_VAL_INFINITE                   -1
    
    /*- Defined values for extended attribute IVISCOPE_ATTR_TRIGGER_MODIFIER -*/
#define IVISCOPE_VAL_NO_TRIGGER_MOD             1  /* default -*/
#define IVISCOPE_VAL_AUTO                       2
#define IVISCOPE_VAL_AUTO_LEVEL                 3
#define IVISCOPE_TRIGGER_MOD_CLASS_EXT_BASE     100
#define IVISCOPE_TRIGGER_MOD_SPECIFIC_EXT_BASE  1000

    /*- Defined values for extended attribute IVISCOPE_ATTR_INPUT_IMPEDANCE  -*/
#define IVISCOPE_VAL_50_OHMS                    50.0    /* default */
#define IVISCOPE_VAL_75_OHMS                    75.0
#define IVISCOPE_VAL_1_MEG_OHM                  1000000.0

    /*- Defined values for extended attribute IVISCOPE_ATTR_SAMPLE_MODE  */
#define IVISCOPE_VAL_REAL_TIME                  0
#define IVISCOPE_VAL_EQUIVALENT_TIME            1

/*****************************************************************************
 *-------- IviScope Class Instrument Driver Function Declarations -----------*
 *****************************************************************************/

    /*- Required VXIplug&play Functions -*/
ViStatus _VI_FUNC IviScope_init (ViChar logicalName[], ViBoolean IDQuery,
                                 ViBoolean resetDevice, ViPSession vi);
ViStatus _VI_FUNC IviScope_close (ViSession vi);
ViStatus _VI_FUNC IviScope_reset (ViSession vi);
ViStatus _VI_FUNC IviScope_self_test (ViSession vi, ViPInt16 selfTestResult,
                                      ViChar selfTestMessage[]);
ViStatus _VI_FUNC IviScope_error_query (ViSession vi, ViPInt32 errorCode, 
                                        ViChar errorMessage[]);
ViStatus _VI_FUNC IviScope_error_message (ViSession vi, ViStatus statusCode, 
                                          ViChar message[]);
ViStatus _VI_FUNC IviScope_revision_query (ViSession vi, ViChar driverRev[], 
                                           ViChar instrRev[]);

    /*- Required IVI Functions -*/
ViStatus _VI_FUNC IviScope_IviInit (ViChar logicalName[], ViBoolean IDQuery,
                                    ViBoolean resetDevice, ViSession vi);
ViStatus _VI_FUNC IviScope_IviClose (ViSession vi);

    /*- IviScope Fundamental Capabilities -*/
ViStatus _VI_FUNC IviScope_ConfigureVertical (ViSession vi, ViConstString channel,
                                              ViReal64 range, ViReal64 offset,
                                              ViInt32 coupling, ViReal64 probeAttenuation,
                                              ViBoolean enabled);
ViStatus _VI_FUNC IviScope_ConfigureChanCharacteristics (ViSession vi,
                                                         ViConstString channel,
                                                         ViReal64 inputImpedance,
                                                         ViReal64 bandwidth);
ViStatus _VI_FUNC IviScope_AutoProbeSenseValue (ViSession vi,
                                                ViConstString channel,
                                                ViReal64 *autoProbeSenseValue);
ViStatus _VI_FUNC IviScope_ConfigureHorizontal (ViSession vi, ViReal64 timePerRecord,
                                                ViInt32 minimumRecordLength,
                                                ViReal64 triggerPosition);
ViStatus _VI_FUNC IviScope_ActualRecordLength (ViSession vi, ViInt32 *actualRecordLength);
ViStatus _VI_FUNC IviScope_ConfigureTriggerSource (ViSession vi, ViConstString triggerSource,
                                                   ViInt32 triggerType, ViReal64 triggerDelay,
                                                   ViReal64 holdoff);
ViStatus _VI_FUNC IviScope_ConfigureEdgeTrigger (ViSession vi, ViReal64 level,
                                                 ViInt32 triggerCoupling, ViInt32 slope);
ViStatus _VI_FUNC IviScope_ConfigureAcquisition (ViSession vi, ViInt32 acquisitionType);
ViStatus _VI_FUNC IviScope_ReadWaveform (ViSession vi, ViConstString channel, ViInt32 waveformSize,
                                         ViInt32 maxTime, ViReal64 waveform[], ViPInt32 actualPoints,
                                         ViPReal64 initialX, ViPReal64 xIncrement);
ViStatus _VI_FUNC IviScope_Abort (ViSession vi);
ViStatus _VI_FUNC IviScope_InitiateAcquisition (ViSession vi);
ViStatus _VI_FUNC IviScope_AcquisitionStatus (ViSession vi, ViInt32 *status);
ViStatus _VI_FUNC IviScope_FetchWaveform (ViSession vi, ViConstString channel, ViInt32 waveformSize,
                                          ViReal64 waveform[], ViPInt32 actualPoints,
                                          ViPReal64 initialX, ViPReal64 xIncrement);
ViStatus _VI_FUNC IviScope_SendSWTrigger (ViSession vi);

    /*- IviScopeAcquisition Extension Group -*/
ViStatus _VI_FUNC IviScope_ConfigureNumAverages (ViSession vi, ViInt32 numberOfAverages);
ViStatus _VI_FUNC IviScope_ConfigureNumEnvelopes (ViSession vi, ViInt32 numberOfEnvelopes);
ViStatus _VI_FUNC IviScope_ConfigureInterpolation (ViSession vi, ViInt32 interpolation);
ViStatus _VI_FUNC IviScope_SampleMode (ViSession vi, ViInt32 *sampleMode);

    /*- IviScopeTVTrigger Extension Group -*/
ViStatus _VI_FUNC IviScope_ConfigureTVTrigger (ViSession vi, ViInt32 TVSignalType, 
                                               ViInt32 TVField, ViInt32 TVLine, ViInt32 TVPolarity);

    /*- IviScopeRuntTrigger Extension Group -*/
ViStatus _VI_FUNC IviScope_ConfigureRuntTrigger (ViSession vi, ViReal64 runtLowThreshold,
                                                 ViReal64 runtHighThreshold, ViInt32 runtPolarity);

    /*- IviScopeGlitchTrigger Extension Group -*/
ViStatus _VI_FUNC IviScope_ConfigureGlitchTrigger (ViSession vi, ViReal64 level,
                                                   ViReal64 glitchWidth, ViInt32 glitchPolarity);

    /*- IviScopeWidthTrigger Extension Group -*/
ViStatus _VI_FUNC IviScope_ConfigureWidthTrigger (ViSession vi, ViReal64 level,
                                                  ViReal64 widthLowThreshold, ViReal64 widthHighThreshold,
                                                  ViInt32 widthPolarity, ViInt32 widthCondition);

    /*- IviScopeWaveformMeas Extension Group -*/
ViStatus _VI_FUNC IviScope_ConfigureStdRefLevels (ViSession vi, ViReal64 lowRef, ViReal64 midRef, ViReal64 highRef);
ViStatus _VI_FUNC IviScope_ReadWaveformMeasurement (ViSession vi, ViConstString channel, 
                                                    ViInt32 measurementFunction, ViInt32 maxTime, 
                                                    ViPReal64 measurement);
ViStatus _VI_FUNC IviScope_FetchWaveformMeasurement(ViSession vi, ViConstString channel, 
                                                    ViInt32 measurementFunction, 
                                                    ViPReal64 measurement);
ViStatus _VI_FUNC IviScope_AutoSetup (ViSession vi);

    /*- Used when IVISCOPE_ATTR_ACQUISTION_TYPE is IVISCOPE_VAL_PEAK_DETECT or IVISCOPE_VAL_ENVELOPE -*/
ViStatus _VI_FUNC IviScope_ReadMinMaxWaveform (ViSession vi, ViConstString channel, 
                                               ViInt32 waveformSize, ViInt32 maxTime,
                                               ViReal64 minWaveform[], ViReal64 maxWaveform[], 
                                               ViPInt32 actualPoints, ViPReal64 initialX, 
                                               ViPReal64 xIncrement);

    /*- Used when IVISCOPE_ATTR_ACQUISTION_TYPE is IVISCOPE_VAL_PEAK_DETECT or IVISCOPE_VAL_ENVELOPE -*/
ViStatus _VI_FUNC IviScope_FetchMinMaxWaveform (ViSession vi, ViConstString channel, 
                                                ViInt32 waveformSize, ViReal64 minWaveform[], 
                                                ViReal64 maxWaveform[], ViPInt32 actualPoints, 
                                                ViPReal64 initialX, ViPReal64 xIncrement);
    
    /*- Typesafe IviScope_SetAttribute<type> and IviScope_GetAttribute<type> -*/
    /*- Set, Get, and Check Attribute Functions -*/
ViStatus  _VI_FUNC  IviScope_GetAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attributeId, ViInt32 *value);
ViStatus  _VI_FUNC  IviScope_SetAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attributeId, ViInt32 value);
ViStatus  _VI_FUNC  IviScope_CheckAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attributeId, ViInt32 value);

ViStatus  _VI_FUNC  IviScope_GetAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attributeId, ViReal64 *value);
ViStatus  _VI_FUNC  IviScope_SetAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attributeId, ViReal64 value);
ViStatus  _VI_FUNC  IviScope_CheckAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attributeId, ViReal64 value);

ViStatus  _VI_FUNC  IviScope_GetAttributeViString (ViSession vi, ViConstString channelName, ViAttr attributeId, ViInt32 bufSize, ViChar value[]);
ViStatus  _VI_FUNC  IviScope_SetAttributeViString (ViSession vi, ViConstString channelName, ViAttr attributeId, ViConstString value);
ViStatus  _VI_FUNC  IviScope_CheckAttributeViString (ViSession vi, ViConstString channelName, ViAttr attributeId, ViConstString value); 

ViStatus  _VI_FUNC  IviScope_GetAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attributeId, ViSession *value);
ViStatus  _VI_FUNC  IviScope_SetAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attributeId, ViSession value);
ViStatus  _VI_FUNC  IviScope_CheckAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attributeId, ViSession value);

ViStatus  _VI_FUNC  IviScope_GetAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attributeId, ViBoolean *value);
ViStatus  _VI_FUNC  IviScope_SetAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attributeId, ViBoolean value);
ViStatus  _VI_FUNC  IviScope_CheckAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attributeId, ViBoolean value);

    /*- Lock and Unlock Functions -*/
ViStatus  _VI_FUNC IviScope_LockSession (ViSession vi, ViBoolean *callerHasLock);
ViStatus  _VI_FUNC IviScope_UnlockSession (ViSession vi, ViBoolean *callerHasLock);

    /*- Error Information Functions -*/
ViStatus  _VI_FUNC IviScope_GetErrorInfo (ViSession vi, ViStatus *primaryError, ViStatus *secondaryError, ViChar errorElaboration[IVI_MAX_MESSAGE_BUF_SIZE]);
ViStatus  _VI_FUNC IviScope_ClearErrorInfo (ViSession vi);

/*****************************************************************************
 *---------------- IviScope Class Error And Completion Codes ----------------*
 *****************************************************************************/

#define IVISCOPE_WARN_INVALID_WFM_ELEMENT              (IVI_CLASS_WARN_BASE+0x0001L)

#define IVISCOPE_ERROR_CHANNEL_NOT_ENABLED             (IVI_CLASS_ERROR_BASE+0x0001L) 
#define IVISCOPE_ERROR_UNABLE_TO_PERFORM_MEASUREMENT   (IVI_CLASS_ERROR_BASE+0x0002L)        
#define IVISCOPE_ERROR_MAX_TIME_EXCEEDED               (IVI_CLASS_ERROR_BASE+0x0003L)        

#define IVISCOPE_ERRMSG_CHANNEL_NOT_ENABLED            "Specified channel is not enabled." 
#define IVISCOPE_ERRMSG_UNABLE_TO_PERFORM_MEASUREMENT  "Unable to perform desired measurement operation."        
#define IVISCOPE_ERRMSG_MAX_TIME_EXCEEDED              "Maximum time exceeded before the operation completed."        
#define IVISCOPE_WARNMSG_INVALID_WFM_ELEMENT           "One of the elements in the waveform array is invalid."

#define IVISCOPE_ERROR_CODES_AND_MSGS \
        {IVISCOPE_ERROR_CHANNEL_NOT_ENABLED,           IVISCOPE_ERRMSG_CHANNEL_NOT_ENABLED}, \
        {IVISCOPE_ERROR_UNABLE_TO_PERFORM_MEASUREMENT, IVISCOPE_ERRMSG_UNABLE_TO_PERFORM_MEASUREMENT}, \
        {IVISCOPE_ERROR_MAX_TIME_EXCEEDED,             IVISCOPE_ERRMSG_MAX_TIME_EXCEEDED}, \
        {IVISCOPE_WARN_INVALID_WFM_ELEMENT,            IVISCOPE_WARNMSG_INVALID_WFM_ELEMENT}


/*****************************************************************************
 *---------------------------- End Include File -----------------------------*
 *****************************************************************************/

#if defined(__cplusplus) || defined(__cplusplus__)
}
#endif

#endif /* __IVISCOPE_HEADER */
