/******************************************************************************
 *                            I V I - F G E N
 *
 *-----------------------------------------------------------------------------
 *    Copytight (c) National Instruments 1998.  All Rights Reserved.
 *-----------------------------------------------------------------------------
 *
 * Title:       ivifgen.h
 * Purpose:     IviFgen Class declarations for the Fundamental and Extended
 *              IviFgen Capabilities.
 *
 ******************************************************************************/
 
#ifndef IVIFGEN_HEADER
#define IVIFGEN_HEADER

#include <ivi.h>

#if defined(__cplusplus) || defined(__cpluplus__)
extern "C" {
#endif

/******************************************************************************
 *------------------ Instrument Driver Revision Information ------------------*
 ******************************************************************************/

#define IVIFGEN_MAJOR_VERSION   1
#define IVIFGEN_MINOR_VERSION   2

/******************************************************************************
 *------------------------------- Useful Macros ------------------------------*
 ******************************************************************************/

/******************************************************************************
 *---------------------- IviFgen Class Attribute Defines ---------------------*
 ******************************************************************************/

   /*- IVI Inherent Attributes -----------------------------------------------*/
   
#define IVIFGEN_ATTR_CACHE                      IVI_ATTR_CACHE                      /* (ViBoolean) */
#define IVIFGEN_ATTR_RANGE_CHECK                IVI_ATTR_RANGE_CHECK                /* (ViBoolean) */
#define IVIFGEN_ATTR_QUERY_INSTR_STATUS         IVI_ATTR_QUERY_INSTR_STATUS         /* (ViBoolean) */
#define IVIFGEN_ATTR_INTERCHANGE_CHECK          IVI_ATTR_INTERCHANGE_CHECK          /* (ViBoolean) */

#define IVIFGEN_ATTR_SIMULATE                   IVI_ATTR_SIMULATE                   /* (ViBoolean) */
#define IVIFGEN_ATTR_USE_SPECIFIC_SIMULATION    IVI_ATTR_USE_SPECIFIC_SIMULATION    /* (ViBoolean, hidden ) */
#define IVIFGEN_ATTR_TRACE                      IVI_ATTR_TRACE                      /* (ViBoolean) */

#define IVIFGEN_ATTR_DEFER_UPDATE               IVI_ATTR_DEFER_UPDATE               /* (ViBoolean) */
#define IVIFGEN_ATTR_RETURN_DEFERRED_VALUES     IVI_ATTR_RETURN_DEFERRED_VALUES     /* (ViBoolean) */

#define IVIFGEN_ATTR_PRIMARY_ERROR              IVI_ATTR_PRIMARY_ERROR              /* (ViInt32)   */
#define IVIFGEN_ATTR_SECONDARY_ERROR            IVI_ATTR_SECONDARY_ERROR            /* (ViInt32)   */
#define IVIFGEN_ATTR_ERROR_ELABORATION          IVI_ATTR_ERROR_ELABORATION          /* (ViString)  */

#define IVIFGEN_ATTR_NUM_CHANNELS               IVI_ATTR_NUM_CHANNELS               /* (ViInt32, Read-only)   */

#define IVIFGEN_ATTR_GROUP_CAPABILITIES         IVI_ATTR_GROUP_CAPABILITIES         /* (ViString)  */
#define IVIFGEN_ATTR_FUNCTION_CAPABILITIES      IVI_ATTR_FUNCTION_CAPABILITIES      /* (ViString)  */
#define IVIFGEN_ATTR_ATTRIBUTE_CAPABILITIES     IVI_ATTR_ATTRIBUTE_CAPABILITIES     /* (ViString)  */

#define IVIFGEN_ATTR_ENGINE_MAJOR_VERSION       IVI_ATTR_ENGINE_MAJOR_VERSION       /* (ViInt32)   */
#define IVIFGEN_ATTR_ENGINE_MINOR_VERSION       IVI_ATTR_ENGINE_MINOR_VERSION       /* (ViInt32)   */
#define IVIFGEN_ATTR_DRIVER_MAJOR_VERSION       IVI_ATTR_DRIVER_MAJOR_VERSION       /* (ViInt32)   */
#define IVIFGEN_ATTR_DRIVER_MINOR_VERSION       IVI_ATTR_DRIVER_MINOR_VERSION       /* (ViInt32)   */
#define IVIFGEN_ATTR_CLASS_MAJOR_VERSION        IVI_ATTR_CLASS_MAJOR_VERSION        /* (ViInt32)   */
#define IVIFGEN_ATTR_CLASS_MINOR_VERSION        IVI_ATTR_CLASS_MINOR_VERSION        /* (ViInt32)   */

#define IVIFGEN_ATTR_CLASS_REVISION             IVI_ATTR_CLASS_REVISION             /* (ViInt32)   */
#define IVIFGEN_ATTR_DRIVER_REVISION            IVI_ATTR_DRIVER_REVISION            /* (ViInt32)   */

   /*- IviFgen Fundamental Attributes ----------------------------------------*/

#define IVIFGEN_ATTR_OUTPUT_MODE                (IVI_CLASS_PUBLIC_ATTR_BASE + 1L)   /* (ViBoolean) */
#define IVIFGEN_ATTR_REF_CLOCK_SOURCE           (IVI_CLASS_PUBLIC_ATTR_BASE + 2L)   /* (ViInt32)   */
#define IVIFGEN_ATTR_OUTPUT_ENABLED             (IVI_CLASS_PUBLIC_ATTR_BASE + 3L)   /* (ViBoolean,  Multi-Channel) */
#define IVIFGEN_ATTR_OUTPUT_IMPEDANCE           (IVI_CLASS_PUBLIC_ATTR_BASE + 4L)   /* (ViReal64,  Multi-Channel)  */

   /*- IviFgen Extended Attributes -------------------------------------------*/

      /*- IviFgenStdFunc Extended Attributes ---------------------------------*/

#define IVIFGEN_ATTR_FUNC_WAVEFORM              (IVI_CLASS_PUBLIC_ATTR_BASE + 101L)  /* (ViInt32,  Multi-Channel)   */
#define IVIFGEN_ATTR_FUNC_AMPLITUDE             (IVI_CLASS_PUBLIC_ATTR_BASE + 102L)  /* (ViReal64,  Multi-Channel)  */
#define IVIFGEN_ATTR_FUNC_DC_OFFSET             (IVI_CLASS_PUBLIC_ATTR_BASE + 103L)  /* (ViReal64,  Multi-Channel)  */
#define IVIFGEN_ATTR_FUNC_FREQUENCY             (IVI_CLASS_PUBLIC_ATTR_BASE + 104L)  /* (ViReal64,  Multi-Channel)  */
#define IVIFGEN_ATTR_FUNC_START_PHASE           (IVI_CLASS_PUBLIC_ATTR_BASE + 105L)  /* (ViReal64,  Multi-Channel)  */
#define IVIFGEN_ATTR_FUNC_DUTY_CYCLE_HIGH       (IVI_CLASS_PUBLIC_ATTR_BASE + 106L)  /* (ViReal64,  Multi-Channel)  */

      /*- IviFgenArb Extended Attributes -------------------------------------*/

#define IVIFGEN_ATTR_ARB_WAVEFORM_HANDLE        (IVI_CLASS_PUBLIC_ATTR_BASE + 201L)  /* (ViInt32,  Multi-Channel)   */
#define IVIFGEN_ATTR_ARB_GAIN                   (IVI_CLASS_PUBLIC_ATTR_BASE + 202L)  /* (ViReal64, Multi-Channel)  */
#define IVIFGEN_ATTR_ARB_OFFSET                 (IVI_CLASS_PUBLIC_ATTR_BASE + 203L)  /* (ViReal64, Multi-Channel)  */
#define IVIFGEN_ATTR_ARB_SAMPLE_RATE            (IVI_CLASS_PUBLIC_ATTR_BASE + 204L)  /* (ViReal64)  */

#define IVIFGEN_ATTR_MAX_NUM_WAVEFORMS          (IVI_CLASS_PUBLIC_ATTR_BASE + 205L)  /* (ViInt32, Read-only)   */
#define IVIFGEN_ATTR_WAVEFORM_QUANTUM           (IVI_CLASS_PUBLIC_ATTR_BASE + 206L)  /* (ViInt32, Read-only)   */
#define IVIFGEN_ATTR_MIN_WAVEFORM_SIZE          (IVI_CLASS_PUBLIC_ATTR_BASE + 207L)  /* (ViInt32, Read-only)   */
#define IVIFGEN_ATTR_MAX_WAVEFORM_SIZE          (IVI_CLASS_PUBLIC_ATTR_BASE + 208L)  /* (ViInt32, Read-only)   */

      /*- IviFgenSeq Extended Attributes -------------------------------------*/
      
#define IVIFGEN_ATTR_ARB_SEQUENCE_HANDLE        (IVI_CLASS_PUBLIC_ATTR_BASE + 211L)  /* (ViInt32, Multi-Channel)   */
#define IVIFGEN_ATTR_MAX_NUM_SEQUENCES          (IVI_CLASS_PUBLIC_ATTR_BASE + 212L)  /* (ViInt32, Read-only)   */
#define IVIFGEN_ATTR_MIN_SEQUENCE_LENGTH        (IVI_CLASS_PUBLIC_ATTR_BASE + 213L)
#define IVIFGEN_ATTR_MAX_SEQUENCE_LENGTH        (IVI_CLASS_PUBLIC_ATTR_BASE + 214L)  /* (ViInt32, Read-only)   */
#define IVIFGEN_ATTR_MAX_LOOP_COUNT             (IVI_CLASS_PUBLIC_ATTR_BASE + 215L)  /* (ViInt32, Read-only)   */

      /*- IviFgenTrigger Extended Attributes ---------------------------------*/

#define IVIFGEN_ATTR_CYCLE_COUNT                (IVI_CLASS_PUBLIC_ATTR_BASE + 301L)  /* (ViInt32, Multi-Channel)   */  
#define IVIFGEN_ATTR_TRIGGER_SOURCE             (IVI_CLASS_PUBLIC_ATTR_BASE + 302L)  /* (ViInt32, Multi-Channel)   */

      /*- IviFgenModulateAM Extended Attributes ------------------------------*/

#define IVIFGEN_ATTR_AM_ENABLED                 (IVI_CLASS_PUBLIC_ATTR_BASE + 401L)  /* (ViBoolean, Multi-Channel) */
#define IVIFGEN_ATTR_AM_SOURCE                  (IVI_CLASS_PUBLIC_ATTR_BASE + 402L)  /* (ViInt32, Multi-Channel)   */
#define IVIFGEN_ATTR_AM_INTERNAL_DEPTH          (IVI_CLASS_PUBLIC_ATTR_BASE + 403L)  /* (ViReal64)  */
#define IVIFGEN_ATTR_AM_INTERNAL_WAVEFORM       (IVI_CLASS_PUBLIC_ATTR_BASE + 404L)  /* (ViInt32)   */
#define IVIFGEN_ATTR_AM_INTERNAL_FREQUENCY      (IVI_CLASS_PUBLIC_ATTR_BASE + 405L)  /* (ViReal64)  */

      /*- IviFgenModulateFM Extended Attributes ------------------------------*/

#define IVIFGEN_ATTR_FM_ENABLED                 (IVI_CLASS_PUBLIC_ATTR_BASE + 501L)  /* (ViBoolean, Multi-Channel) */
#define IVIFGEN_ATTR_FM_SOURCE                  (IVI_CLASS_PUBLIC_ATTR_BASE + 502L)  /* (ViInt32, Multi-Channel)   */
#define IVIFGEN_ATTR_FM_INTERNAL_DEVIATION      (IVI_CLASS_PUBLIC_ATTR_BASE + 503L)  /* (ViReal64)  */
#define IVIFGEN_ATTR_FM_INTERNAL_WAVEFORM       (IVI_CLASS_PUBLIC_ATTR_BASE + 504L)  /* (ViInt32)   */
#define IVIFGEN_ATTR_FM_INTERNAL_FREQUENCY      (IVI_CLASS_PUBLIC_ATTR_BASE + 505L)  /* (ViReal64)  */
      
/******************************************************************************
 *------------------- IviFgen Class Attribute Value Defines ------------------*
 ******************************************************************************/

   /*- Defined valued for attribute IVIFGEN_ATTR_OUTPUT_MODE ----------------*/
#define IVIFGEN_VAL_OUTPUT_FUNC                         (0L)
#define IVIFGEN_VAL_OUTPUT_ARB                          (1L)
#define IVIFGEN_VAL_OUTPUT_SEQ                          (2L)
#define IVIFGEN_VAL_OUT_MODE_SPECIFIC_EXT_BASE          (100L)

   /*- Defined values for attribute IVIFGEN_ATTR_REF_CLOCK_SOURCE -----------*/
   
#define IVIFGEN_VAL_INTERNAL                            (0L)
#define IVIFGEN_VAL_EXTERNAL                            (1L)
#define IVIFGEN_VAL_CLK_SRC_CLASS_EXT_BASE              (100L)
#define IVIFGEN_VAL_CLK_SRC_SPECIFIC_EXT_BASE           (1000L)

   /*- Defined values for attribute IVIFGEN_ATTR_OUTPUT_IMPEDANCE -----------*/

#define IVIFGEN_VAL_50_OHMS                             (50.0)
#define IVIFGEN_VAL_75_OHMS                             (75.0)
#define IVIFGEN_VAL_1_MEGA_OHM                          (100000.0)

   /*- Defined values for extended attribute IVIFGEN_ATTR_FUNC_WAVEFORM -----*/
#define IVIFGEN_VAL_WFM_BASE                            (0L)
#define IVIFGEN_VAL_WFM_SINE                            (IVIFGEN_VAL_WFM_BASE + 1L)
#define IVIFGEN_VAL_WFM_SQUARE                          (IVIFGEN_VAL_WFM_BASE + 2L)
#define IVIFGEN_VAL_WFM_TRIANGLE                        (IVIFGEN_VAL_WFM_BASE + 3L)
#define IVIFGEN_VAL_WFM_RAMP_UP                         (IVIFGEN_VAL_WFM_BASE + 4L)
#define IVIFGEN_VAL_WFM_RAMP_DOWN                       (IVIFGEN_VAL_WFM_BASE + 5L)
#define IVIFGEN_VAL_WFM_DC                              (IVIFGEN_VAL_WFM_BASE + 6L)
#define IVIFGEN_VAL_WFM_SPECIFIC_EXT_BASE               (IVIFGEN_VAL_WFM_BASE + 100L)

    /*- Defined values for extended capability Arbitrary Waveform Segment ----*/
#define IVIFGEN_VAL_FIRST_WAVEFORM_HANDLE               (10000L)
#define IVIFGEN_VAL_LAST_WAVEFORM_HANDLE                (IVIFGEN_VAL_FIRST_WAVEFORM_HANDLE + 9999L)
#define IVIFGEN_VAL_ALL_WAVEFORMS                       (-1L)

    /*- Defined values for extended attribute IVIFGEN_ATTR_ARB_WAVEFORM_HANDLE -*/
#define IVIFGEN_VAL_FIRST_SEQUENCE_HANDLE               (100000L)
#define IVIFGEN_VAL_LAST_SEQUENCE_HANDLE                (IVIFGEN_VAL_FIRST_SEQUENCE_HANDLE + 9999L)
#define IVIFGEN_VAL_ALL_SEQUENCES                       (-1L)

    /*- Defined values for extended attribute IVIFGEN_ATTR_CYCLE_COUNT -------*/
#define IVIFGEN_VAL_GENERATE_CONTINUOUS                 (-1L)

    /*- Defined values for extended attribute IVIFGEN_ATTR_TRIGGER_SOURCE ----*/
#define IVIFGEN_VAL_IMMEDIATE                           (0L)
/* #define IVIFGEN_VAL_EXTERNAL                         DEFINED ABOVE */
#define IVIFGEN_VAL_SW_TRIG_FUNC                        (2L)
#define IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE             (100)
#define IVIFGEN_VAL_TRIG_SRC_SPECIFIC_EXT_BASE          (1000)

    /*- Extended values for extended attribute IVIFGEN_ATTR_TRIGGER_SOURCE ---*/
#define IVIFGEN_VAL_GPIB_GET                            (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 1L)
#define IVIFGEN_VAL_TTL0                                (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 11L)
#define IVIFGEN_VAL_TTL1                                (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 12L)
#define IVIFGEN_VAL_TTL2                                (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 13L)
#define IVIFGEN_VAL_TTL3                                (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 14L)
#define IVIFGEN_VAL_TTL4                                (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 15L)
#define IVIFGEN_VAL_TTL5                                (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 16L)
#define IVIFGEN_VAL_TTL6                                (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 17L)
#define IVIFGEN_VAL_TTL7                                (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 18L)
#define IVIFGEN_VAL_ECL0                                (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 19L)
#define IVIFGEN_VAL_ECL1                                (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 20L)
#define IVIFGEN_VAL_PXI_STAR                            (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 31L)
#define IVIFGEN_VAL_RTSI_0                              (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 41L)
#define IVIFGEN_VAL_RTSI_1                              (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 42L)
#define IVIFGEN_VAL_RTSI_2                              (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 43L)
#define IVIFGEN_VAL_RTSI_3                              (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 44L)
#define IVIFGEN_VAL_RTSI_4                              (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 45L)
#define IVIFGEN_VAL_RTSI_5                              (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 46L)
#define IVIFGEN_VAL_RTSI_6                              (IVIFGEN_VAL_TRIG_SRC_CLASS_EXT_BASE + 47L)

  /*- Defined values for extended attribute IVIFGEN_ATTR_AM_SOURCE ---------*/

/* #define IVIFGEN_VAL_INTERNAL                         DEFINED ABOVE */
/* #define IVIFGEN_VAL_EXTERNAL                         DEFINED ABOVE */
#define IVIFGEN_VAL_AM_SOURCE_SPECIFIC_EXT_BASE         (100L)

   /*- Defined values for extended attribute IVIFGEN_ATTR_AM_INTERNAL_WAVEFORM -*/
/* #define IVIFGEN_VAL_WFM_SINE                         DEFINED ABOVE */
/* #define IVIFGEN_VAL_WFM_SQUARE                       DEFINED ABOVE */
/* #define IVIFGEN_VAL_WFM_TRIANGLE                     DEFINED ABOVE */
/* #define IVIFGEN_VAL_WFM_RAMP_UP                      DEFINED ABOVE */
/* #define IVIFGEN_VAL_WFM_RAMP_DOWN                    DEFINED ABOVE */
/* #define IVIFGEN_VAL_WFM_SPECIFIC_EXT_BASE            DEFINED ABOVE */

   /*- Defined values for extended attribute IVIFGEN_ATTR_FM_SOURCE ----*/

/* #define IVIFGEN_VAL_INTERNAL                         DEFINED ABOVE */
/* #define IVIFGEN_VAL_EXTERNAL                         DEFINED ABOVE */
#define IVIFGEN_VAL_FM_SOURCE_SPECIFIC_EXT_BASE         (100L)

   /*- Defined values for extended attribute IVIFGEN_ATTR_FM_INTERNAL_WAVEFORM -*/
/* #define IVIFGEN_VAL_WFM_SINE                         DEFINED ABOVE */
/* #define IVIFGEN_VAL_WFM_SQUARE                       DEFINED ABOVE */
/* #define IVIFGEN_VAL_WFM_TRIANGLE                     DEFINED ABOVE */
/* #define IVIFGEN_VAL_WFM_RAMP_UP                      DEFINED ABOVE */
/* #define IVIFGEN_VAL_WFM_RAMP_DOWN                    DEFINED ABOVE */
/* #define IVIFGEN_VAL_WFM_SPECIFIC_EXT_BASE            DEFINED ABOVE */

/******************************************************************************
 *----------- IviFgen Class Instrument Driver Function Declarations ----------*
 ******************************************************************************/
   
   /*- Required VXIplug&play Functions ---------------------------------------*/

ViStatus _VI_FUNC IviFgen_init            (ViRsrc resourceName, ViBoolean IDQuery,
                                           ViBoolean resetDevice, ViSession *vi);
ViStatus _VI_FUNC IviFgen_InitWithOptions (ViRsrc resourceName, ViBoolean IDQuery,
                                           ViBoolean resetDevice, ViString optionString,
                                           ViSession *vi);
ViStatus _VI_FUNC IviFgen_close           (ViSession vi);
ViStatus _VI_FUNC IviFgen_reset           (ViSession vi);
ViStatus _VI_FUNC IviFgen_self_test       (ViSession vi);
ViStatus _VI_FUNC IviFgen_error_query     (ViSession vi, ViInt32 *errorCode,
                                           ViChar selfTestMessage[]);
ViStatus _VI_FUNC IviFgen_revision_query  (ViSession vi, ViChar driverRev[],
                                           ViChar instrRev[]);
                                           
   /*- Required IVI Functions ------------------------------------------------*/

ViStatus _VI_FUNC IviFgen_IviInit         (ViChar instrName[], ViBoolean IDQuery,
                                           ViBoolean resetDevice, ViSession vi);
ViStatus _VI_FUNC IviFgen_IviClose        (ViSession vi);

   /*- Set, Get, and Check Attribute Functions -*/
ViStatus _VI_FUNC IviFgen_GetAttributeViInt32 (ViSession vi, ViConstString channelName,
                                               ViAttr attributeId, ViInt32 *value);
ViStatus _VI_FUNC IviFgen_SetAttributeViInt32 (ViSession vi, ViConstString channelName,
                                               ViAttr attributeId, ViInt32 value);
ViStatus _VI_FUNC IviFgen_CheckAttributeViInt32 (ViSession vi, ViConstString channelName,
                                                 ViAttr attributeId, ViInt32 value);

ViStatus _VI_FUNC IviFgen_GetAttributeViReal64 (ViSession vi, ViConstString channelName,
                                                ViAttr attributeId, ViReal64 *value);
ViStatus _VI_FUNC IviFgen_SetAttributeViReal64 (ViSession vi, ViConstString channelName,
                                                ViAttr attributeId, ViReal64 value);
ViStatus _VI_FUNC IviFgen_CheckAttributeViReal64 (ViSession vi, ViConstString channelName,
                                                  ViAttr attributeId, ViReal64 value);

ViStatus _VI_FUNC IviFgen_GetAttributeViString (ViSession vi, ViConstString channelName,
                                                ViAttr attributeId, ViInt32 buffSize,
                                                ViChar value[]);
ViStatus _VI_FUNC IviFgen_SetAttributeViString (ViSession vi, ViConstString channelName,
                                                ViAttr attributeId, ViConstString value);
ViStatus _VI_FUNC IviFgen_CheckAttributeViString (ViSession vi, ViConstString channelName,
                                                  ViAttr attributeId, ViConstString value);

ViStatus _VI_FUNC IviFgen_GetAttributeViBoolean (ViSession vi, ViConstString channelName,
                                                 ViAttr attributeId, ViBoolean *value);
ViStatus _VI_FUNC IviFgen_SetAttributeViBoolean (ViSession vi, ViConstString channelName,
                                                 ViAttr attributeId, ViBoolean value);
ViStatus _VI_FUNC IviFgen_CheckAttributeViBoolean (ViSession vi, ViConstString channelName,
                                                   ViAttr attributeId, ViBoolean value);

ViStatus _VI_FUNC IviFgen_GetAttributeViSession (ViSession vi, ViConstString channelName,
                                                 ViAttr attributeId, ViSession *value);
ViStatus _VI_FUNC IviFgen_SetAttributeViSession (ViSession vi, ViConstString channelName,
                                                 ViAttr attributeId, ViSession value);
ViStatus _VI_FUNC IviFgen_CheckAttributeViSession (ViSession vi, ViConstString channelName,
                                                   ViAttr attributeId, ViSession value);

   /*- Lock and Unlock Functions -*/
ViStatus _VI_FUNC IviFgen_LockSession     (ViSession vi, ViBoolean *callerHasLock);
ViStatus _VI_FUNC IviFgen_UnlockSession   (ViSession vi, ViBoolean *callerHasLock);

   /*- Error Information Functions -*/
ViStatus _VI_FUNC IviFgen_GetErrorInfo    (ViSession vi, ViStatus *primaryError,
                                           ViStatus *secondaryError,
                                           ViChar errorElaboration[IVI_MAX_MESSAGE_BUF_SIZE]);
ViStatus _VI_FUNC IviFfgen_ClearErrorInfo (ViSession vi);

   /*- IviFgen Class Fundamental Functions -----------------------------------*/

ViStatus _VI_FUNC IviFgen_ConfigureOutputMode      (ViSession vi, ViInt32 outputMode);
ViStatus _VI_FUNC IviFgen_ConfigureRefClockSource  (ViSession vi, ViInt32 refClockSource);
ViStatus _VI_FUNC IviFgen_ConfigureOutputImpedance (ViSession vi, ViConstString channelName,
                                                    ViReal64 outputImpedance);
ViStatus _VI_FUNC IviFgen_EnableOutput       (ViSession vi, ViConstString channelName);
ViStatus _VI_FUNC IviFgen_DisableOutput      (ViSession vi, ViConstString channelName);
ViStatus _VI_FUNC IviFgen_InitiateGeneration (ViSession vi);
ViStatus _VI_FUNC IviFgen_AbortGeneration    (ViSession vi);

   /*- IviFgen StdWaveform Extension Class --------------------*/
ViStatus _VI_FUNC IviFGen_ConfigureStandardWaveform (ViSession vi, ViConstString channelName,
                                                     ViInt32 waveform, ViReal64 amplitude,
                                                     ViReal64 dcOffset, ViReal64 frequency,
                                                     ViReal64 startPhase);
ViStatus _VI_FUNC IviFgen_GenerateStandardWaveform  (ViSession vi, ViConstString channelName,
                                                     ViInt32 waveform, ViReal64 amplitude,
                                                     ViReal64 dcOffset, ViReal64 frequency,
                                                     ViReal64 startPhase);

    /*- IviFgen ArbWaveform Extension Class -------------------*/                                                    
ViStatus _VI_FUNC IviFgen_QueryArbWfmCapabilities   (ViSession vi, ViInt32 *maxNumWfms,
                                                     ViInt32 *wfmQuantum, ViInt32 *minWfmSize,
                                                     ViInt32 *maxWfmSize);
ViStatus _VI_FUNC IviFgen_CreateArbWaveform         (ViSession vi, ViInt32 wfmSize,
                                                     ViReal64 wfmData[], ViInt32 *wfmHandle);
ViStatus _VI_FUNC IviFgen_ConfigureSampleRate       (ViSession vi, ViReal64 sampleRate);
ViStatus _VI_FUNC IviFgen_ConfigureArbWaveform      (ViSession vi, ViConstString channelName,
                                                     ViInt32 wfmHandle, ViReal64 arbGain,
                                                     ViReal64 arbOffset);
ViStatus _VI_FUNC IviFgen_GenerateArbWaveform       (ViSession vi, ViConstString channelName,
                                                     ViInt32 wfmHandle, ViReal64 arbGain,
                                                     ViReal64 arbOffset);
ViStatus _VI_FUNC IviFgen_ClearArbWaveform          (ViSession vi, ViInt32 wfmHandle);
ViStatus _VI_FUNC IviFgen_GetWfmNameFromHandle      (ViSession vi, ViInt32 wfmHandle, ViInt32 arraySize, ViChar wfmName[]);
ViStatus _VI_FUNC IviFgen_GetWfmHandleFromName      (ViSession vi, ViConstString wfmName, ViInt32 *wfmHandle);
ViStatus _VI_FUNC IviFgen_GetWfmNames               (ViSession vi, ViInt32 arraySize, ViChar wfmNames[]);


    /*- IviFgen ArbSequence Extension Class -------------------*/                                                    
ViStatus _VI_FUNC IviFgen_QueryArbSeqCapabilities   (ViSession vi, ViInt32 *maxNumSeqs,
                                                     ViInt32 *minSeqLength, ViInt32 *maxSeqLength,
                                                     ViInt32 *maxLoopCount);
ViStatus _VI_FUNC IviFgen_CreateArbSequence         (ViSession vi, ViInt32 seqLength,
                                                     ViInt32 wfmHandle[], ViInt32 wfmLoopCount[],
                                                     ViInt32 *seqHandle);
ViStatus _VI_FUNC IviFgen_ConfigureArbSequence      (ViSession vi, ViConstString channelName,
                                                     ViInt32 seqHandle,
                                                     ViReal64 arbGain, ViReal64 arbOffset);
ViStatus _VI_FUNC IviFgen_GenerateArbSequence       (ViSession vi, ViConstString channelName,
                                                     ViInt32 seqHandle,
                                                     ViReal64 arbGain, ViReal64 arbOffset);
ViStatus _VI_FUNC IviFgen_ClearArbSequence          (ViSession vi, ViInt32 seqHandle);
ViStatus _VI_FUNC IviFgen_ClearArbMemory            (ViSession vi);
ViStatus _VI_FUNC IviFgen_GetSeqNameFromHandle      (ViSession vi, ViInt32 seqHandle, ViInt32 arraySize, ViChar seqName[]);
ViStatus _VI_FUNC IviFgen_GetSeqHandleFromName      (ViSession vi, ViConstString seqName, ViInt32 *seqHandle);
ViStatus _VI_FUNC IviFgen_GetSeqNames               (ViSession vi, ViInt32 arraySize, ViChar seqNames[]);

    /*- IviFgen Trigger Extension Class -----------------------*/
ViStatus _VI_FUNC IviFgen_ConfigureTrigger          (ViSession vi, ViConstString channelName,
                                                     ViInt32 trigSource, ViInt32 cycleCount);
ViStatus _VI_FUNC IviFgen_SendSWTrigger             (ViSession vi);

    /*- IviFgen AmplitudeModulation Extension Class -----------*/
ViStatus _VI_FUNC IviFgen_EnableAM                  (ViSession vi, ViConstString channelName,
                                                     ViInt32 amSource);
ViStatus _VI_FUNC IviFgen_DisableAM                 (ViSession vi, ViConstString channelName);
ViStatus _VI_FUNC IviFgen_ConfigureAMInternal       (ViSession vi, ViReal64 amdepth,
                                                     ViInt32 amWaveform,
                                                     ViReal64 amFrequency);

    /*- IviFgen FrequencyModulation Extension Class -----------*/                                                       
ViStatus _VI_FUNC IviFgen_EnableFM                  (ViSession vi, ViConstString channelName,
                                                     ViInt32 fmSource);
ViStatus _VI_FUNC IviFgen_DisableFM                 (ViSession vi, ViConstString channelName);
ViStatus _VI_FUNC IviFgen_ConfigureFMInternal       (ViSession vi, ViReal64 fmdeviation,
                                                     ViInt32 fmWaveform,
                                                     ViReal64 fmFrequency);
                                                     
/******************************************************************************
 *----------------- IviFgen Class Error And Completion Codes -----------------*
 ******************************************************************************/

#define IVIFGEN_ERROR_NOT_CONFIGURABLE              (IVI_CLASS_ERROR_BASE+0x0001L) 
#define IVIFGEN_ERROR_NOT_GENERATING                (IVI_CLASS_ERROR_BASE+0x0002L)
#define IVIFGEN_ERROR_INVALID_MODE                  (IVI_CLASS_ERROR_BASE+0x0003L)        
#define IVIFGEN_ERROR_NO_WFMS_AVAILABLE             (IVI_CLASS_ERROR_BASE+0x0004L)
#define IVIFGEN_ERROR_INVALID_WFM_LENGTH            (IVI_CLASS_ERROR_BASE+0x0005L)
#define IVIFGEN_ERROR_INVALID_WFM_ELEMENT           (IVI_CLASS_ERROR_BASE+0x0006L)
#define IVIFGEN_ERROR_INVALID_WAVEFORM              (IVI_CLASS_ERROR_BASE+0x0007L)        
#define IVIFGEN_ERROR_WFM_IN_USE                    (IVI_CLASS_ERROR_BASE+0x0008L)
#define IVIFGEN_ERROR_NO_SEQS_AVAILABLE             (IVI_CLASS_ERROR_BASE+0x0009L)
#define IVIFGEN_ERROR_INVALID_SEQ_LENGTH            (IVI_CLASS_ERROR_BASE+0x000AL)
#define IVIFGEN_ERROR_INVALID_LOOP_COUNT            (IVI_CLASS_ERROR_BASE+0x000BL)
#define IVIFGEN_ERROR_INVALID_SEQUENCE              (IVI_CLASS_ERROR_BASE+0x000CL)
#define IVIFGEN_ERROR_SEQ_IN_USE                    (IVI_CLASS_ERROR_BASE+0x000DL)

#define IVIFGEN_ERRMSG_NOT_CONFIGURABLE             "The operation cannot be completed because the function generator is not configurable" 
#define IVIFGEN_ERRMSG_NOT_GENERATING               "The operation cannot be completed because the function generator is not generating a signal" 
#define IVIFGEN_ERRMSG_INVALID_MODE                 "The operation cannot be completed in the current output mode."        
#define IVIFGEN_ERRMSG_NO_WFMS_AVAILABLE            "The function generator's waveform memory is full."
#define IVIFGEN_ERRMSG_INVALID_WFM_LENGTH           "The waveform length is invalid."
#define IVIFGEN_ERRMSG_INVALID_WFM_ELEMENT          "One of the elements in the waveform data array is invalid."
#define IVIFGEN_ERRMSG_INVALID_WAVEFORM             "The specified waveform is invalid."        
#define IVIFGEN_ERRMSG_WFM_IN_USE                   "The waveform is currently in use."
#define IVIFGEN_ERRMSG_NO_SEQS_AVAILABLE            "The function generator's sequence memory is full."
#define IVIFGEN_ERRMSG_INVALID_SEQ_LENGTH           "The sequence length is invalid."
#define IVIFGEN_ERRMSG_INVALID_LOOP_COUNT           "One of the the elements in the loop count array is invalid."
#define IVIFGEN_ERRMSG_INVALID_SEQUENCE             "The specified sequence is invalid."
#define IVIFGEN_ERRMSG_SEQ_IN_USE                   "The sequence is currently in use."

#define IVIFGEN_ERROR_CODES_AND_MSGS \
        { IVIFGEN_ERROR_NOT_CONFIGURABLE,           IVIFGEN_ERRMSG_NOT_CONFIGURABLE    }, \
        { IVIFGEN_ERROR_INVALID_MODE,               IVIFGEN_ERRMSG_INVALID_MODE        }, \
        { IVIFGEN_ERROR_NO_WFMS_AVAILABLE,          IVIFGEN_ERRMSG_NO_WFMS_AVAILABLE   }, \
        { IVIFGEN_ERROR_INVALID_WFM_LENGTH,         IVIFGEN_ERRMSG_INVALID_WFM_LENGTH  }, \
        { IVIFGEN_ERROR_INVALID_WFM_ELEMENT,        IVIFGEN_ERRMSG_INVALID_WFM_ELEMENT }, \
        { IVIFGEN_ERROR_INVALID_WAVEFORM,           IVIFGEN_ERRMSG_INVALID_WAVEFORM    }, \
        { IVIFGEN_ERROR_WFM_IN_USE,                 IVIFGEN_ERRMSG_WFM_IN_USE          }, \
        { IVIFGEN_ERROR_NO_SEQS_AVAILABLE,          IVIFGEN_ERRMSG_NO_SEQS_AVAILABLE   }, \
        { IVIFGEN_ERROR_INVALID_SEQ_LENGTH,         IVIFGEN_ERRMSG_INVALID_SEQ_LENGTH  }, \
        { IVIFGEN_ERROR_INVALID_LOOP_COUNT,         IVIFGEN_ERRMSG_INVALID_LOOP_COUNT  }, \
        { IVIFGEN_ERROR_INVALID_SEQUENCE,         IVIFGEN_ERRMSG_INVALID_SEQUENCE    }, \
        { IVIFGEN_ERROR_SEQ_IN_USE,                 IVIFGEN_ERRMSG_SEQ_IN_USE          }

   
/******************************************************************************
 *----------------------------- End Include File -----------------------------*
 ******************************************************************************/
 
#if defined(__cplusplus) || defined(c__plusplus)
}
#endif

#endif /* IVIFGEN_HEADER */
