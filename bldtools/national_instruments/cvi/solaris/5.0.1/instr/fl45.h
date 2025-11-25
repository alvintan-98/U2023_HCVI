/****************************************************************************
 *                       Fluke 45 Digitial Multimeter                           
 *---------------------------------------------------------------------------
 *   Copyright (c) National Instruments 1998.  All Rights Reserved.         
 *---------------------------------------------------------------------------
 *                                                                          
 * Title:    FL45.h                                        
 * Purpose:  Fluke 45 Digitial Multimeter                                       
 *           instrument driver declarations.                                
 *                                                                          
 ****************************************************************************/

#ifndef __FL45_HEADER
#define __FL45_HEADER

#include <ivi.h>
#include <ividmm.h>

#if defined(__cplusplus) || defined(__cplusplus__)
extern "C" {
#endif

/****************************************************************************
 *----------------- Instrument Driver Revision Information -----------------*
 ****************************************************************************/
#define FL45_MAJOR_VERSION         1     /* Instrument driver major version */
#define FL45_MINOR_VERSION       100     /* Instrument driver minor version */

/**************************************************************************** 
 *------------------------------ Useful Macros -----------------------------* 
 ****************************************************************************/

    /* Defined values for maxTime parameter to the Measure, Read, and Fetch functions */
#define FL45_VAL_MAX_TIME_INFINITE      IVIDMM_VAL_MAX_TIME_INFINITE
#define FL45_VAL_MAX_TIME_IMMEDIATE     IVIDMM_VAL_MAX_TIME_IMMEDIATE

/**************************************************************************** 
 *---------------------------- Attribute Defines ---------------------------* 
 ****************************************************************************/

    /*- IVI Inherent Instrument Attributes ---------------------------------*/    

        /* User Options */
#define FL45_ATTR_RANGE_CHECK                   IVI_ATTR_RANGE_CHECK                    /* ViBoolean */
#define FL45_ATTR_QUERY_INSTR_STATUS            IVI_ATTR_QUERY_INSTR_STATUS             /* ViBoolean */
#define FL45_ATTR_CACHE                         IVI_ATTR_CACHE                          /* ViBoolean */
#define FL45_ATTR_SIMULATE                      IVI_ATTR_SIMULATE                       /* ViBoolean */
#define FL45_ATTR_RECORD_COERCIONS              IVI_ATTR_RECORD_COERCIONS               /* ViBoolean */

        /* Instrument Capabilities */
#define FL45_ATTR_NUM_CHANNELS                  IVI_ATTR_NUM_CHANNELS                   /* ViInt32,  read-only */
#define FL45_ATTR_SPECIFIC_PREFIX               IVI_ATTR_SPECIFIC_PREFIX                /* ViString, read-only */

        /* Version Info */
#define FL45_ATTR_DRIVER_MAJOR_VERSION          IVI_ATTR_DRIVER_MAJOR_VERSION           /* ViInt32,  read-only */
#define FL45_ATTR_DRIVER_MINOR_VERSION          IVI_ATTR_DRIVER_MINOR_VERSION           /* ViInt32,  read-only */
#define FL45_ATTR_DRIVER_REVISION               IVI_ATTR_DRIVER_REVISION                /* ViString, read-only */
#define FL45_ATTR_ENGINE_MAJOR_VERSION          IVI_ATTR_ENGINE_MAJOR_VERSION           /* ViInt32,  read-only */
#define FL45_ATTR_ENGINE_MINOR_VERSION          IVI_ATTR_ENGINE_MINOR_VERSION           /* ViInt32,  read-only */
#define FL45_ATTR_ENGINE_REVISION               IVI_ATTR_ENGINE_REVISION                /* ViString, read-only */

        /* Error Info */
#define FL45_ATTR_PRIMARY_ERROR                 IVI_ATTR_PRIMARY_ERROR                  /* ViInt32   */
#define FL45_ATTR_SECONDARY_ERROR               IVI_ATTR_SECONDARY_ERROR                /* ViInt32   */
#define FL45_ATTR_ERROR_ELABORATION             IVI_ATTR_ERROR_ELABORATION              /* ViString  */

        /* Advanced Session I/O */
#define FL45_ATTR_VISA_RM_SESSION               IVI_ATTR_VISA_RM_SESSION                /* ViSession, read-only */
#define FL45_ATTR_IO_SESSION                    IVI_ATTR_IO_SESSION                     /* ViSession, read-only */
#define FL45_ATTR_DEFER_UPDATE                  IVI_ATTR_DEFER_UPDATE                   /* ViBoolean */
#define FL45_ATTR_RETURN_DEFERRED_VALUES        IVI_ATTR_RETURN_DEFERRED_VALUES         /* ViBoolean */
    
    /*- Instrument-Specific Attributes -------------------------------------*/

    /*- Basic Instrument Operation -----------------------------------------*/

#define FL45_ATTR_FUNCTION                      IVIDMM_ATTR_FUNCTION                    /* ViInt32   */
#define FL45_ATTR_RANGE                         IVIDMM_ATTR_RANGE                       /* ViReal64  */
#define FL45_ATTR_RESOLUTION                    IVIDMM_ATTR_RESOLUTION                  /* ViReal64  */
#define FL45_ATTR_TRIGGER_SOURCE                IVIDMM_ATTR_TRIGGER_SOURCE              /* ViInt32   */
#define FL45_ATTR_TRIGGER_DELAY                 IVIDMM_ATTR_TRIGGER_DELAY               /* ViReal64  */
#define FL45_ATTR_AC_MIN_FREQ                   IVIDMM_ATTR_AC_MIN_FREQ                 /* ViReal64  */
#define FL45_ATTR_AC_MAX_FREQ                   IVIDMM_ATTR_AC_MAX_FREQ                 /* ViReal64  */
#define FL45_ATTR_APERTURE_TIME                 IVIDMM_ATTR_APERTURE_TIME               /* ViReal64, read-only */
#define FL45_ATTR_APERTURE_TIME_UNITS           IVIDMM_ATTR_APERTURE_TIME_UNITS         /* ViInt32,  read-only */
                                                                            
    /*- Miscellaneous  -----------------------------------------------------*/

#define FL45_ATTR_AUTO_RANGE_VALUE              IVIDMM_ATTR_AUTO_RANGE_VALUE            /* ViReal64, read-only  */

#define FL45_ATTR_ID_QUERY_RESPONSE             (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 1L)    /* ViString, read-only  */
#define FL45_ATTR_DB_REF                        (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 2L)    /* ViInt32  */
#define FL45_ATTR_DB_MODE                       (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 3L)    /* ViInt32  */
#define FL45_ATTR_HOLD_ENABLE                   (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 4L)    /* ViBoolean*/
#define FL45_ATTR_HOLD_THRESHOLD                (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 5L)    /* ViInt32  */
#define FL45_ATTR_COMPARE_ENABLE                (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 6L)    /* ViBoolean*/
#define FL45_ATTR_COMPARE_HIGH                  (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 7L)    /* ViReal64, write-only */
#define FL45_ATTR_COMPARE_LOW                   (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 8L)    /* ViReal64, write-only */
#define FL45_ATTR_MIN_MAX_MODE                  (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 9L)    /* ViInt32  */
#define FL45_ATTR_MIN_MAX_MAX                   (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 10L)   /* ViReal64, write-only */
#define FL45_ATTR_MIN_MAX_MIN                   (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 11L)   /* ViReal64, write-only */
#define FL45_ATTR_RELATIVE_ENABLE               (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 12L)   /* ViBoolean*/
#define FL45_ATTR_RELATIVE_BASE                 (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 13L)   /* ViReal64 */
#define FL45_ATTR_SECONDARY_FUNCTION            (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 14L)   /* ViInt32  */
#define FL45_ATTR_SECONDARY_AUTO_RANGE_VALUE    (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 15L)   /* ViReal64, read-only  */
    
/**************************************************************************** 
 *------------------------ Attribute Value Defines -------------------------* 
 ****************************************************************************/

    /*- Defined values for attribute FL45_ATTR_FUNCTION -*/

#define FL45_VAL_DC_VOLTS              IVIDMM_VAL_DC_VOLTS    
#define FL45_VAL_AC_VOLTS              IVIDMM_VAL_AC_VOLTS    
#define FL45_VAL_DC_CURRENT            IVIDMM_VAL_DC_CURRENT  
#define FL45_VAL_AC_CURRENT            IVIDMM_VAL_AC_CURRENT  
#define FL45_VAL_2_WIRE_RES            IVIDMM_VAL_2_WIRE_RES  
#define FL45_VAL_DIODE                 IVIDMM_VAL_DIODE                
#define FL45_VAL_CONTINUITY            IVIDMM_VAL_CONTINUITY           
#define FL45_VAL_FREQ                  IVIDMM_VAL_FREQ                 
#define FL45_VAL_AC_PLUS_DC_VOLTS      IVIDMM_VAL_AC_PLUS_DC_VOLTS     
#define FL45_VAL_AC_PLUS_DC_CURRENT    IVIDMM_VAL_AC_PLUS_DC_CURRENT   

    /*- Defined values for attribute FL45_ATTR_SECONDARY_FUNCTION -*/    
#define FL45_VAL_NONE                  (IVIDMM_VAL_FUNC_SPECIFIC_EXT_BASE + 1L)   

    /*- Defined values for attribute FL45_ATTR_RANGE -*/
        
#define FL45_VAL_AUTO_RANGE_ON         IVIDMM_VAL_AUTO_RANGE_ON            
#define FL45_VAL_AUTO_RANGE_OFF        IVIDMM_VAL_AUTO_RANGE_OFF           

    /*- Defined values for attribute FL45_ATTR_RESOLUTION -*/

#define FL45_VAL_4_DIGITS              IVIDMM_VAL_4_DIGITS   
#define FL45_VAL_5_DIGITS              IVIDMM_VAL_5_DIGITS   
#define FL45_VAL_5_5_DIGITS            IVIDMM_VAL_5_5_DIGITS 

    /*- Defined values for attribute FL45_ATTR_TRIGGER_SOURCE -*/

#define FL45_VAL_IMMEDIATE             IVIDMM_VAL_IMMEDIATE
#define FL45_VAL_EXTERNAL              IVIDMM_VAL_EXTERNAL 
#define FL45_VAL_SW_TRIG_FUNC          IVIDMM_VAL_SW_TRIG_FUNC 
#define FL45_VAL_GPIB_GET              IVIDMM_VAL_GPIB_GET      

    /*- Defined values for attribute FL45_ATTR_TRIGGER_DELAY -*/
    
#define FL45_VAL_AUTO_DELAY_ON         IVIDMM_VAL_AUTO_DELAY_ON    

    /*- Defined values for attribute FL45_ATTR_APERTURE_TIME_UNITS -*/
    
#define FL45_VAL_SECONDS               IVIDMM_VAL_SECONDS          

    /* Defined values for attribute FL45_ATTR_DBREF -*/
    
#define FL45_VAL_2_OHMS                 2
#define FL45_VAL_4_OHMS                 4
#define FL45_VAL_8_OHMS                 8
#define FL45_VAL_16_OHMS                16
#define FL45_VAL_50_OHMS                50
#define FL45_VAL_75_OHMS                75
#define FL45_VAL_93_OHMS                93
#define FL45_VAL_110_OHMS               110
#define FL45_VAL_124_OHMS               124
#define FL45_VAL_125_OHMS               125
#define FL45_VAL_135_OHMS               135
#define FL45_VAL_150_OHMS               150
#define FL45_VAL_250_OHMS               250
#define FL45_VAL_300_OHMS               300
#define FL45_VAL_500_OHMS               500
#define FL45_VAL_600_OHMS               600
#define FL45_VAL_800_OHMS               800
#define FL45_VAL_900_OHMS               900
#define FL45_VAL_1000_OHMS              1000
#define FL45_VAL_1200_OHMS              1200
#define FL45_VAL_8000_OHMS              8000

    /* Defined values for attribute FL45_ATTR_DB_MODE -*/
    
#define FL45_VAL_DB_OFF                 0
#define FL45_VAL_DB_NORMAL              1
#define FL45_VAL_DB_POWER               2

    /* Defined values for attribute FL45_ATTR_MIN_MAX_MODE -*/
    
#define FL45_VAL_MIN_MAX_MODE_OFF       0
#define FL45_VAL_MIN_MODE               1
#define FL45_VAL_MAX_MODE               2

    /* Defined values for attribute FL45_ATTR_HOLD_THRESHOLD -*/
    
#define FL45_VAL_HOLD_VERY_STABLE       0
#define FL45_VAL_HOLD_STABLE            1
#define FL45_VAL_HOLD_NOISY             2

    /* Defined return values for the FL45_CompareReading function -*/
    
#define FL45_VAL_COMPARE_HI             0
#define FL45_VAL_COMPARE_LO             1
#define FL45_VAL_COMPARE_PASS           2
#define FL45_VAL_COMPARE_NO_MEASUREMENT 3


/**************************************************************************** 
 *---------------- Instrument Driver Function Declarations -----------------* 
 ****************************************************************************/

    /*- Init and Close Functions -------------------------------------------*/
    
ViStatus _VI_FUNC  FL45_init (ViRsrc resourceName, ViBoolean IDQuery,
                              ViBoolean resetDevice, ViSession *vi);
ViStatus _VI_FUNC  FL45_InitWithOptions (ViRsrc resourceName, ViBoolean IDQuery,
                                         ViBoolean resetDevice, ViString optionString, 
                                         ViSession *newVi);
ViStatus _VI_FUNC  FL45_close (ViSession vi);   

    /*- Locking Functions --------------------------------------------------*/
    
ViStatus _VI_FUNC  FL45_LockSession (ViSession vi, ViBoolean *callerHasLock);   
ViStatus _VI_FUNC  FL45_UnlockSession (ViSession vi, ViBoolean *callerHasLock);


    /*- Basic Instrument Operation -----------------------------------------*/
    
ViStatus _VI_FUNC  FL45_Configure (ViSession vi, ViInt32 measFunction, 
                                   ViReal64 range, ViReal64 resolution, 
                                   ViReal64 acMinFreq, ViReal64 acMaxFreq);
ViStatus _VI_FUNC  FL45_ConfigureWithSecondary (ViSession vi, ViInt32 measFunction,
                                                ViReal64 range,
                                                ViInt32 secondMeasFunction,
                                                ViReal64 resolution, 
                                                ViReal64 acMinFreq,
                                                ViReal64 acMaxFreq);
ViStatus _VI_FUNC  FL45_ConfigureTrigger (ViSession vi, ViInt32 triggerSource,
                                          ViReal64 triggerDelay);
ViStatus _VI_FUNC  FL45_Measure (ViSession vi, ViInt32 measFunction, 
                                 ViInt32 maxTime, ViReal64 *reading);
ViStatus _VI_FUNC  FL45_Read (ViSession vi, ViInt32 maxTime, ViReal64 *reading);
ViStatus _VI_FUNC  FL45_Fetch (ViSession vi, ViInt32 maxTime, ViReal64 *reading);
ViStatus _VI_FUNC  FL45_FetchSecondary (ViSession vi, ViInt32 maxTime, 
                                        ViReal64 *readingRef);
ViStatus _VI_FUNC  FL45_Abort (ViSession vi);
ViStatus _VI_FUNC  FL45_Initiate (ViSession vi);
ViStatus _VI_FUNC  FL45_SendSWTrigger (ViSession vi);
ViStatus _VI_FUNC  FL45_IsOverRange (ViSession vi,
                                     ViReal64 measurementValue,
                                     ViBoolean *isOverRange);

    /*- Function Modifiers -------------------------------------------------*/

ViStatus _VI_FUNC FL45_ConfigureCompare (ViSession vi, ViBoolean compareEnable,
                                         ViReal64 lowValue, ViReal64 highValue);
ViStatus _VI_FUNC FL45_FetchCompare (ViSession instrumentHandle, ViInt32 maximumTimems,
                                     ViInt32 *comparisonResult);

ViStatus _VI_FUNC FL45_ConfigureDecibel (ViSession vi, ViInt32 decibelMode,
                                         ViInt32 decibelReferenceImpedance);

ViStatus _VI_FUNC FL45_ConfigureHold (ViSession vi, ViBoolean holdEnable,
                                      ViInt32 holdThreshold);
ViStatus _VI_FUNC FL45_Hold (ViSession vi);

ViStatus _VI_FUNC FL45_ConfigureMinMax (ViSession vi, ViInt32 minMaxMode,
                                        ViReal64 minimumValue, ViReal64 maximumValue);
ViStatus _VI_FUNC FL45_FetchMinMax (ViSession instrumentHandle, ViInt32 maximumTimems,
                                    ViReal64 *minimumReading, ViReal64 *maximumReading);

ViStatus _VI_FUNC FL45_ConfigureRelative (ViSession vi, ViBoolean relativeEnable,
                                          ViReal64 relativeBaseValue);

    /*- Instrument Information ---------------------------------------------*/

ViStatus _VI_FUNC  FL45_CalculateAccuracy (ViSession vi, 
                                           ViReal64 frequencyOfInterest, 
                                           ViReal64 *readingMultiplier, 
                                           ViReal64 *offset);
    
    /*- Error Functions ----------------------------------------------------*/

ViStatus _VI_FUNC  FL45_error_query (ViSession vi, ViInt32 *errorCode,
                                     ViChar errorMessage[]);
ViStatus _VI_FUNC  FL45_GetErrorInfo (ViSession vi, ViStatus *primaryError, 
                                      ViStatus *secondaryError, 
                                      ViChar errorElaboration[256]);
ViStatus _VI_FUNC  FL45_ClearErrorInfo (ViSession vi);
ViStatus _VI_FUNC  FL45_error_message (ViSession vi, ViStatus errorCode,
                                       ViChar errorMessage[256]);

    /*- Utility Functions --------------------------------------------------*/

ViStatus _VI_FUNC  FL45_reset (ViSession vi);
ViStatus _VI_FUNC  FL45_self_test (ViSession vi, ViInt16 *selfTestResult,
                                   ViChar selfTestMessage[]);
ViStatus _VI_FUNC  FL45_revision_query (ViSession vi, 
                                        ViChar instrumentDriverRevision[],
                                        ViChar firmwareRevision[]);
ViStatus _VI_FUNC  FL45_WriteInstrData (ViSession vi, ViConstString writeBuffer); 
ViStatus _VI_FUNC  FL45_ReadInstrData  (ViSession vi, ViInt32 numBytes, 
                                        ViChar rdBuf[], ViInt32 *bytesRead);

    /*- Set, Get, and Check Attribute Functions ----------------------------*/
    
ViStatus _VI_FUNC  FL45_GetAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 *value);
ViStatus _VI_FUNC  FL45_GetAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 *value);
ViStatus _VI_FUNC  FL45_GetAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 bufSize, ViChar value[]); 
ViStatus _VI_FUNC  FL45_GetAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession *value);
ViStatus _VI_FUNC  FL45_GetAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean *value);

ViStatus _VI_FUNC  FL45_SetAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 value);
ViStatus _VI_FUNC  FL45_SetAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 value);
ViStatus _VI_FUNC  FL45_SetAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViConstString value); 
ViStatus _VI_FUNC  FL45_SetAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession value);
ViStatus _VI_FUNC  FL45_SetAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean value);

ViStatus _VI_FUNC  FL45_CheckAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 value);
ViStatus _VI_FUNC  FL45_CheckAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 value);
ViStatus _VI_FUNC  FL45_CheckAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViConstString value); 
ViStatus _VI_FUNC  FL45_CheckAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession value);
ViStatus _VI_FUNC  FL45_CheckAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean value);

    /*********************************************************
        Functions reserved for class driver use only.
        End-users should not call these functions.  
     *********************************************************/
ViStatus _VI_FUNC  FL45_IviInit (ViRsrc resourceName, ViBoolean IDQuery, 
                                 ViBoolean reset, ViSession vi);
ViStatus _VI_FUNC  FL45_IviClose (ViSession vi);   

                                         
/****************************************************************************
 *------------------------ Error And Completion Codes ----------------------*
 ****************************************************************************/

#define FL45_WARN_OVER_RANGE                           IVIDMM_WARN_OVER_RANGE
#define FL45_ERROR_ACCURACY_UNKNOWN                    IVIDMM_ERROR_ACCURACY_UNKNOWN                    
#define FL45_ERROR_ACCURACY_UNKNOWN_WHILE_AUTORANGING  IVIDMM_ERROR_ACCURACY_UNKNOWN_WHILE_AUTORANGING  
#define FL45_ERROR_MAX_TIME_EXCEEDED                   IVIDMM_ERROR_MAX_TIME_EXCEEDED                  

/**************************************************************************** 
 *---------------------------- End Include File ----------------------------* 
 ****************************************************************************/
#if defined(__cplusplus) || defined(__cplusplus__)
}
#endif
#endif /* __FL45_HEADER */




