/****************************************************************************
 *                              I V I - D M M                               
 *---------------------------------------------------------------------------
 *    Copyright (c) National Instruments 1998.  All Rights Reserved.        
 *---------------------------------------------------------------------------
 *                                                                          
 * Title:       ividmm.h                                                    
 * Purpose:     IviDmm Class declarations for the Fundamental and Extended  
 *              IviDmm Capabilities.                                        
 *                                                                          
 ****************************************************************************/

#ifndef IVIDMM_HEADER
#define IVIDMM_HEADER

#include <ivi.h>

#if defined(__cplusplus) || defined(__cplusplus__)
extern "C" {
#endif

/****************************************************************************
 *----------------- Instrument Driver Revision Information -----------------*
 ****************************************************************************/

#define IVIDMM_MAJOR_VERSION   1
#define IVIDMM_MINOR_VERSION   0

/****************************************************************************
 *------------------------------ Useful Macros -----------------------------*
 ****************************************************************************/

    /* Defined values for maxTime parameter to the Measure, Read, and Fetch functions */
#define IVIDMM_VAL_MAX_TIME_INFINITE            IVI_VAL_MAX_TIME_INFINITE
#define IVIDMM_VAL_MAX_TIME_IMMEDIATE           IVI_VAL_MAX_TIME_IMMEDIATE

    /* 
        Values used to indicate that a reading is overrange.
        When an overrange situation is encountered IVIDMM_VAL_OVER_RANGE_READING 
        is returned as the measured value.  
        You compare if a measured value is >  IVIDMM_VAL_MAX_VALID_READING to 
        see if an overrange condition has been encountered.
    */  
#define IVIDMM_VAL_OVER_RANGE_READING               1.0E+301
#define IVIDMM_VAL_MAX_VALID_READING                1.0E+300

/****************************************************************************
 *--------------------- IviDmm Class Attribute Defines ---------------------*
 ****************************************************************************/

    /*- IVI Inherent Attributes --------------------------------------------*/
                                                                            
#define IVIDMM_ATTR_CACHE                       IVI_ATTR_CACHE                      /* ViBoolean */
#define IVIDMM_ATTR_RANGE_CHECK                 IVI_ATTR_RANGE_CHECK                /* ViBoolean */
#define IVIDMM_ATTR_QUERY_INSTR_STATUS          IVI_ATTR_QUERY_INSTR_STATUS         /* ViBoolean */
#define IVIDMM_ATTR_INTERCHANGE_CHECK           IVI_ATTR_INTERCHANGE_CHECK          /* ViBoolean */

#define IVIDMM_ATTR_SIMULATE                    IVI_ATTR_SIMULATE                   /* ViBoolean */
#define IVIDMM_ATTR_USE_SPECIFIC_SIMULATION     IVI_ATTR_USE_SPECIFIC_SIMULATION    /* ViBoolean, Class-driver only*/
#define IVIDMM_ATTR_TRACE                       IVI_ATTR_TRACE                      /* ViBoolean */

#define IVIDMM_ATTR_DEFER_UPDATE                IVI_ATTR_DEFER_UPDATE               /* ViBoolean */
#define IVIDMM_ATTR_RETURN_DEFERRED_VALUES      IVI_ATTR_RETURN_DEFERRED_VALUES     /* ViBoolean */

#define IVIDMM_ATTR_PRIMARY_ERROR               IVI_ATTR_PRIMARY_ERROR              /* ViInt32   */
#define IVIDMM_ATTR_SECONDARY_ERROR             IVI_ATTR_SECONDARY_ERROR            /* ViInt32   */
#define IVIDMM_ATTR_ERROR_ELABORATION           IVI_ATTR_ERROR_ELABORATION          /* ViString  */

#define IVIDMM_ATTR_NUM_CHANNELS                IVI_ATTR_NUM_CHANNELS               /* ViInt32   */

#define IVIDMM_ATTR_GROUP_CAPABILITIES          IVI_ATTR_GROUP_CAPABILITIES         /* ViString  */
#define IVIDMM_ATTR_FUNCTION_CAPABILITIES       IVI_ATTR_FUNCTION_CAPABILITIES      /* ViString  */
#define IVIDMM_ATTR_ATTRIBUTE_CAPABILITIES      IVI_ATTR_ATTRIBUTE_CAPABILITIES     /* ViString  */

#define IVIDMM_ATTR_ENGINE_MAJOR_VERSION        IVI_ATTR_ENGINE_MAJOR_VERSION       /* ViInt32   */
#define IVIDMM_ATTR_ENGINE_MINOR_VERSION        IVI_ATTR_ENGINE_MINOR_VERSION       /* ViInt32   */
#define IVIDMM_ATTR_DRIVER_MAJOR_VERSION        IVI_ATTR_DRIVER_MAJOR_VERSION       /* ViInt32   */
#define IVIDMM_ATTR_DRIVER_MINOR_VERSION        IVI_ATTR_DRIVER_MINOR_VERSION       /* ViInt32   */
#define IVIDMM_ATTR_CLASS_MAJOR_VERSION         IVI_ATTR_CLASS_MAJOR_VERSION        /* ViInt32   */
#define IVIDMM_ATTR_CLASS_MINOR_VERSION         IVI_ATTR_CLASS_MINOR_VERSION        /* ViInt32   */

#define IVIDMM_ATTR_CLASS_REVISION              IVI_ATTR_CLASS_REVISION             /* ViString  */
#define IVIDMM_ATTR_DRIVER_REVISION             IVI_ATTR_DRIVER_REVISION            /* ViString  */

    /*- IviDmm Fundamental Attributes --------------------------------------*/

#define IVIDMM_ATTR_FUNCTION                    (IVI_CLASS_PUBLIC_ATTR_BASE + 1L)   /* ViInt32   */
#define IVIDMM_ATTR_RANGE                       (IVI_CLASS_PUBLIC_ATTR_BASE + 2L)   /* ViReal64  */
#define IVIDMM_ATTR_RESOLUTION                  (IVI_CLASS_PUBLIC_ATTR_BASE + 3L)   /* ViReal64  */
#define IVIDMM_ATTR_TRIGGER_SOURCE              (IVI_CLASS_PUBLIC_ATTR_BASE + 4L)   /* ViInt32   */
#define IVIDMM_ATTR_TRIGGER_DELAY               (IVI_CLASS_PUBLIC_ATTR_BASE + 5L)   /* ViReal64  */
#define IVIDMM_ATTR_AC_MIN_FREQ                 (IVI_CLASS_PUBLIC_ATTR_BASE + 6L)   /* ViReal64  */
#define IVIDMM_ATTR_AC_MAX_FREQ                 (IVI_CLASS_PUBLIC_ATTR_BASE + 7L)   /* ViReal64  */

    /*- IviDmm Extended Attributes -----------------------------------------*/

    /*- IviDmmMultiPoint Extension Group -*/
#define IVIDMM_ATTR_SAMPLE_COUNT                (IVI_CLASS_PUBLIC_ATTR_BASE + 301L) /* ViInt32   */
#define IVIDMM_ATTR_SAMPLE_TRIGGER              (IVI_CLASS_PUBLIC_ATTR_BASE + 302L) /* ViInt32   */
#define IVIDMM_ATTR_SAMPLE_INTERVAL             (IVI_CLASS_PUBLIC_ATTR_BASE + 303L) /* ViReal64  */
#define IVIDMM_ATTR_TRIGGER_COUNT               (IVI_CLASS_PUBLIC_ATTR_BASE + 304L) /* ViInt32   */
#define IVIDMM_ATTR_MEAS_COMPLETE_DEST          (IVI_CLASS_PUBLIC_ATTR_BASE + 305L) /* ViInt32   */

    /*- IviDmmDeviceInfo Extension Group -*/
#define IVIDMM_ATTR_APERTURE_TIME               (IVI_CLASS_PUBLIC_ATTR_BASE + 321L) /* ViReal64 read only */
#define IVIDMM_ATTR_APERTURE_TIME_UNITS         (IVI_CLASS_PUBLIC_ATTR_BASE + 322L) /* ViInt32  read only */

    /*- IviDmm Miscellaneous Extensions -*/
#define IVIDMM_ATTR_AUTO_RANGE_VALUE            (IVI_CLASS_PUBLIC_ATTR_BASE + 331L) /* ViReal64 read only */
#define IVIDMM_ATTR_AUTO_ZERO                   (IVI_CLASS_PUBLIC_ATTR_BASE + 332L) /* ViInt32   */
#define IVIDMM_ATTR_POWERLINE_FREQ              (IVI_CLASS_PUBLIC_ATTR_BASE + 333L) /* ViReal64  */
#define IVIDMM_ATTR_TRIGGER_SLOPE               (IVI_CLASS_PUBLIC_ATTR_BASE + 334L) /* ViInt32   */

/****************************************************************************
 *----------------- IviDmm Class Attribute Value Defines -------------------*
 ****************************************************************************/

    /*- Defined values for attribute IVIDMM_ATTR_FUNCTION ------------------*/

#define IVIDMM_VAL_DC_VOLTS                     1
#define IVIDMM_VAL_AC_VOLTS                     2
#define IVIDMM_VAL_DC_CURRENT                   3
#define IVIDMM_VAL_AC_CURRENT                   4
#define IVIDMM_VAL_2_WIRE_RES                   5
#define IVIDMM_VAL_FUNC_CLASS_EXT_BASE          100
#define IVIDMM_VAL_FUNC_SPECIFIC_EXT_BASE       1000

    /*- Defined values for attribute IVIDMM_ATTR_RESOLUTION ----------------*/

#define IVIDMM_VAL_3_5_DIGITS                   3.5
#define IVIDMM_VAL_4_DIGITS                     4.0
#define IVIDMM_VAL_4_5_DIGITS                   4.5
#define IVIDMM_VAL_5_DIGITS                     5.0
#define IVIDMM_VAL_5_5_DIGITS                   5.5
#define IVIDMM_VAL_6_DIGITS                     6.0
#define IVIDMM_VAL_6_5_DIGITS                   6.5
#define IVIDMM_VAL_7_DIGITS                     7.0
#define IVIDMM_VAL_7_5_DIGITS                   7.5

    /*- Defined values for attribute IVIDMM_ATTR_TRIGGER_SOURCE ------------*/

#define IVIDMM_VAL_IMMEDIATE                        1
#define IVIDMM_VAL_EXTERNAL                         2
#define IVIDMM_VAL_SW_TRIG_FUNC                     3
#define IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE    100
#define IVIDMM_VAL_TRIGGER_SOURCE_SPECIFIC_EXT_BASE 1000

    /*- Defined extended values for attribute IVIDMM_ATTR_FUNCTION ---------*/
    
#define IVIDMM_VAL_4_WIRE_RES                   (IVIDMM_VAL_FUNC_CLASS_EXT_BASE + 1)
#define IVIDMM_VAL_DIODE                        (IVIDMM_VAL_FUNC_CLASS_EXT_BASE + 2)
#define IVIDMM_VAL_CONTINUITY                   (IVIDMM_VAL_FUNC_CLASS_EXT_BASE + 3)
#define IVIDMM_VAL_FREQ                         (IVIDMM_VAL_FUNC_CLASS_EXT_BASE + 4)
#define IVIDMM_VAL_PERIOD                       (IVIDMM_VAL_FUNC_CLASS_EXT_BASE + 5)
#define IVIDMM_VAL_AC_PLUS_DC_VOLTS             (IVIDMM_VAL_FUNC_CLASS_EXT_BASE + 6)
#define IVIDMM_VAL_AC_PLUS_DC_CURRENT           (IVIDMM_VAL_FUNC_CLASS_EXT_BASE + 7)
#define IVIDMM_VAL_TEMP_C                       (IVIDMM_VAL_FUNC_CLASS_EXT_BASE + 8)
#define IVIDMM_VAL_TEMP_F                       (IVIDMM_VAL_FUNC_CLASS_EXT_BASE + 9)
#define IVIDMM_VAL_SIEMENS                      (IVIDMM_VAL_FUNC_CLASS_EXT_BASE + 10)
#define IVIDMM_VAL_COULOMBS                     (IVIDMM_VAL_FUNC_CLASS_EXT_BASE + 11)

    /*- Defined extended values for attribute IVIDMM_ATTR_RANGE ------------*/
    
#define IVIDMM_VAL_AUTO_RANGE_ON                -1.0
#define IVIDMM_VAL_AUTO_RANGE_OFF               -2.0
#define IVIDMM_VAL_AUTO_RANGE_ONCE              -3.0

    /*- Defined extended values for attribute IVIDMM_ATTR_TRIGGER_SOURCE ---*/
    
#define IVIDMM_VAL_GPIB_GET                     (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 1)
#define IVIDMM_VAL_TTL0                         (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 11)
#define IVIDMM_VAL_TTL1                         (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 12)
#define IVIDMM_VAL_TTL2                         (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 13)
#define IVIDMM_VAL_TTL3                         (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 14)
#define IVIDMM_VAL_TTL4                         (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 15)
#define IVIDMM_VAL_TTL5                         (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 16)
#define IVIDMM_VAL_TTL6                         (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 17)
#define IVIDMM_VAL_TTL7                         (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 18)
#define IVIDMM_VAL_ECL0                         (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 19)
#define IVIDMM_VAL_ECL1                         (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 20)
#define IVIDMM_VAL_PXI_STAR                     (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 31)
#define IVIDMM_VAL_RTSI_0                       (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 40)
#define IVIDMM_VAL_RTSI_1                       (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 41)
#define IVIDMM_VAL_RTSI_2                       (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 42)
#define IVIDMM_VAL_RTSI_3                       (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 43)
#define IVIDMM_VAL_RTSI_4                       (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 44)
#define IVIDMM_VAL_RTSI_5                       (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 45)
#define IVIDMM_VAL_RTSI_6                       (IVIDMM_VAL_TRIGGER_SOURCE_CLASS_EXT_BASE + 46)

    /*- Defined values for extended attribute IVIDMM_ATTR_AUTO_ZER0 --------*/
    
#define IVIDMM_VAL_AUTO_ZERO_OFF                0
#define IVIDMM_VAL_AUTO_ZERO_ON                 1
#define IVIDMM_VAL_AUTO_ZERO_ONCE               2

    /*- Defined values for extended attribute IVIDMM_ATTR_POWERLINE_FREQ ---*/
    
#define IVIDMM_VAL_50_HERTZ                     IVI_VAL_50_HERTZ
#define IVIDMM_VAL_60_HERTZ                     IVI_VAL_60_HERTZ
#define IVIDMM_VAL_400_HERTZ                    IVI_VAL_400_HERTZ

    /* Defined value for extended attribute IVIDMM_ATTR_SAMPLE_TRIGGER -----*/
    
/* #define IVIDMM_VAL_IMMEDIATE                 DEFINED ABOVE */
/* #define IVIDMM_VAL_EXTERNAL                  DEFINED ABOVE */
/* #define IVIDMM_VAL_GPIB_GET                  DEFINED ABOVE */
#define IVIDMM_VAL_INTERVAL                     10
/* #define IVIDMM_VAL_TTL0                      DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL1                      DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL2                      DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL3                      DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL4                      DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL5                      DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL6                      DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL7                      DEFINED ABOVE */
/* #define IVIDMM_VAL_ECL0                      DEFINED ABOVE */
/* #define IVIDMM_VAL_ECL1                      DEFINED ABOVE */
/* #define IVIDMM_VAL_PXI_STAR                  DEFINED ABOVE */

    /*- Defined values for extended attribute IVIDMM_ATTR_TRIGGER_DELAY -------*/
    
#define IVIDMM_VAL_AUTO_DELAY_ON                -1.0
#define IVIDMM_VAL_AUTO_DELAY_OFF               -2.0

    /*- Defined values for extended attribute IVIDMM_ATTR_TRIGGER_SLOPE -------*/
    
#define IVIDMM_VAL_POS                          0
#define IVIDMM_VAL_NEG                          1

    /*- Defined values for extended attribute IVIDMM_ATTR_APERTURE_TIME_UNITS -*/
    
#define IVIDMM_VAL_SECONDS                      0
#define IVIDMM_VAL_POWER_LINE_CYCLES            1

    /*- Defined values for extended attribute IVIDMM_ATTR_MEAS_COMPLETE_DEST --*/
    
#define IVIDMM_VAL_NONE                         -1
/* #define IVIDMM_VAL_EXTERNAL                  DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL0                      DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL1                      DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL2                      DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL3                      DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL4                      DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL5                      DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL6                      DEFINED ABOVE */
/* #define IVIDMM_VAL_TTL7                      DEFINED ABOVE */
/* #define IVIDMM_VAL_ECL0                      DEFINED ABOVE */
/* #define IVIDMM_VAL_ECL1                      DEFINED ABOVE */
/* #define IVIDMM_VAL_PXI_STAR                  DEFINED ABOVE */

/****************************************************************************
 *--------- IviDmm Class Instrument Driver Function Declarations -----------*
 ****************************************************************************/

    /*- Required VXIplug&play Functions ------------------------------------*/
    
ViStatus _VI_FUNC   IviDmm_init                (ViChar instrName[], ViBoolean IDQuery,
                                                ViBoolean resetDevice, ViSession *vi);
ViStatus _VI_FUNC   IviDmm_close               (ViSession vi);
ViStatus _VI_FUNC   IviDmm_reset               (ViSession vi);
ViStatus _VI_FUNC   IviDmm_self_test           (ViSession vi, ViPInt16 selfTestResult,
                                                ViChar selfTestMessage[]);
ViStatus _VI_FUNC   IviDmm_error_query         (ViSession vi, ViInt32 *errorCode, 
                                                ViChar errorMessage[]);
ViStatus _VI_FUNC   IviDmm_error_message       (ViSession vi, ViStatus statusCode, 
                                                ViChar message[]);
ViStatus _VI_FUNC   IviDmm_revision_query      (ViSession vi, ViChar driverRev[], 
                                                ViChar instrRev[]);

    /*- Required IVI Functions ---------------------------------------------*/

ViStatus _VI_FUNC   IviDmm_IviInit             (ViChar instrName[], ViBoolean IDQuery,
                                                ViBoolean resetDevice, ViSession vi);
ViStatus _VI_FUNC   IviDmm_IviClose            (ViSession vi);

    /*- Set, Get, and Check Attribute Functions -*/
ViStatus  _VI_FUNC IviDmm_GetAttributeViInt32       (ViSession vi, ViConstString channelName, ViAttr attributeId, ViInt32 *value);
ViStatus  _VI_FUNC IviDmm_SetAttributeViInt32       (ViSession vi, ViConstString channelName, ViAttr attributeId, ViInt32 value);
ViStatus  _VI_FUNC IviDmm_CheckAttributeViInt32     (ViSession vi, ViConstString channelName, ViAttr attributeId, ViInt32 value);

ViStatus  _VI_FUNC IviDmm_GetAttributeViReal64      (ViSession vi, ViConstString channelName, ViAttr attributeId, ViReal64 *value);
ViStatus  _VI_FUNC IviDmm_SetAttributeViReal64      (ViSession vi, ViConstString channelName, ViAttr attributeId, ViReal64 value);
ViStatus  _VI_FUNC IviDmm_CheckAttributeViReal64    (ViSession vi, ViConstString channelName, ViAttr attributeId, ViReal64 value);

ViStatus  _VI_FUNC IviDmm_GetAttributeViString      (ViSession vi, ViConstString channelName, ViAttr attributeId, ViInt32 bufSize, ViChar value[]);
ViStatus  _VI_FUNC IviDmm_SetAttributeViString      (ViSession vi, ViConstString channelName, ViAttr attributeId, ViConstString value);
ViStatus  _VI_FUNC IviDmm_CheckAttributeViString    (ViSession vi, ViConstString channelName, ViAttr attributeId, ViConstString value); 

ViStatus  _VI_FUNC IviDmm_GetAttributeViBoolean     (ViSession vi, ViConstString channelName, ViAttr attributeId, ViBoolean *value);
ViStatus  _VI_FUNC IviDmm_SetAttributeViBoolean     (ViSession vi, ViConstString channelName, ViAttr attributeId, ViBoolean value);
ViStatus  _VI_FUNC IviDmm_CheckAttributeViBoolean   (ViSession vi, ViConstString channelName, ViAttr attributeId, ViBoolean value);

ViStatus  _VI_FUNC IviDmm_GetAttributeViSession     (ViSession vi, ViConstString channelName, ViAttr attributeId, ViSession *value);
ViStatus  _VI_FUNC IviDmm_SetAttributeViSession     (ViSession vi, ViConstString channelName, ViAttr attributeId, ViSession value);
ViStatus  _VI_FUNC IviDmm_CheckAttributeViSession   (ViSession vi, ViConstString channelName, ViAttr attributeId, ViSession value);

    /*- Lock and Unlock Functions -*/
ViStatus  _VI_FUNC IviDmm_LockSession               (ViSession vi, ViBoolean *callerHasLock);
ViStatus  _VI_FUNC IviDmm_UnlockSession             (ViSession vi, ViBoolean *callerHasLock);

    /*- Error Information Functions -*/
ViStatus  _VI_FUNC IviDmm_GetErrorInfo              (ViSession vi, ViStatus *primaryError, ViStatus *secondaryError, ViChar errorElaboration[IVI_MAX_MESSAGE_BUF_SIZE]);
ViStatus  _VI_FUNC IviDmm_ClearErrorInfo            (ViSession vi);


    /*- IviDmm Class Fundamental Functions ---------------------------------*/
    
ViStatus _VI_FUNC   IviDmm_Configure           (ViSession vi, ViInt32 measFunction, ViReal64 range, 
                                                ViReal64 resolution, ViReal64 acMinFreq, ViReal64 acMaxFreq);
ViStatus _VI_FUNC   IviDmm_ConfigureTrigger    (ViSession vi, ViInt32 triggerSource, ViReal64 triggerDelay);
ViStatus _VI_FUNC   IviDmm_Measure             (ViSession vi, ViInt32 measFunction, 
                                                ViInt32 maxTime, ViReal64 *reading);
ViStatus _VI_FUNC   IviDmm_Read                (ViSession vi, ViInt32 maxTime, ViReal64 *reading);
ViStatus _VI_FUNC   IviDmm_Fetch               (ViSession vi, ViInt32 maxTime, ViReal64 *reading);
ViStatus _VI_FUNC   IviDmm_Abort               (ViSession vi);
ViStatus _VI_FUNC   IviDmm_Initiate            (ViSession vi);
ViStatus _VI_FUNC   IviDmm_SendSWTrigger       (ViSession vi);

    /*- IviDmm Class Extended Functions ------------------------------------*/
    
ViStatus _VI_FUNC   IviDmm_CalculateAccuracy   (ViSession vi, ViReal64 freqOfInterest, 
                                                ViReal64 *readingMultiplier, ViReal64 *offset);
ViStatus _VI_FUNC   IviDmm_ConfigureMultiPoint (ViSession vi, ViInt32 triggerCount, 
                                                ViInt32 sampleCount, ViInt32 sampleTrigger, ViReal64 sampleInterval);
ViStatus _VI_FUNC   IviDmm_MeasureMultiPoint   (ViSession vi, ViInt32 measFunction, 
                                                ViInt32 maxTime, ViInt32 arraySize, 
                                                ViReal64 readingArray[], ViInt32 *actualPts);
ViStatus _VI_FUNC   IviDmm_ReadMultiPoint      (ViSession vi, ViInt32 maxTime, ViInt32 arraySize, 
                                                ViReal64 readingArray[], ViInt32 *actualPts);
ViStatus _VI_FUNC   IviDmm_FetchMultiPoint     (ViSession vi, ViInt32 maxTime, ViInt32 arraySize, 
                                                ViReal64 readingArray[], ViInt32 *actualPts);
                                                

/****************************************************************************
 *----------------- IviDmm Class Error And Completion Codes ----------------*
 ****************************************************************************/

#define IVIDMM_WARN_OVER_RANGE                              (IVI_CLASS_WARN_BASE  + 1)

#define IVIDMM_ERROR_ACCURACY_UNKNOWN                       (IVI_CLASS_ERROR_BASE + 1)
#define IVIDMM_ERROR_ACCURACY_UNKNOWN_WHILE_AUTORANGING     (IVI_CLASS_ERROR_BASE + 2)
#define IVIDMM_ERROR_MAX_TIME_EXCEEDED                      (IVI_CLASS_ERROR_BASE + 3)

#define IVIDMM_WRNMSG_OVER_RANGE                            "Over range."

#define IVIDMM_ERRMSG_MAX_TIME_EXCEEDED                     "Max Time exceeded before "\
                                                            "the operation completed."
#define IVIDMM_ERRMSG_ACCURACY_UNKNOWN                      "The accuracy is unknown "\
                                                            "or not specified."
#define IVIDMM_ERRMSG_ACCURACY_UNKNOWN_WHILE_AUTORANGING    "The accuracy could not "\
                                                            "be determined while the "\
                                                            "DMM was autoranging." 

#define IVIDMM_ERROR_CODES_AND_MSGS                                                         \
        {IVIDMM_WARN_OVER_RANGE,                            IVIDMM_WRNMSG_OVER_RANGE},          \
        {IVIDMM_ERROR_MAX_TIME_EXCEEDED,                    IVIDMM_ERRMSG_MAX_TIME_EXCEEDED},   \
        {IVIDMM_ERROR_ACCURACY_UNKNOWN,                     IVIDMM_ERRMSG_ACCURACY_UNKNOWN},    \
        {IVIDMM_ERROR_ACCURACY_UNKNOWN_WHILE_AUTORANGING,   IVIDMM_ERRMSG_ACCURACY_UNKNOWN_WHILE_AUTORANGING}

/****************************************************************************
 *---------------------------- End Include File ----------------------------*
 ****************************************************************************/

#if defined(__cplusplus) || defined(__cplusplus__)
}                                                    
#endif

#endif /* IVIDMM_HEADER */

