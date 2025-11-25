/*****************************************************************************
 *                             I V I - S W T C H                             *
 *---------------------------------------------------------------------------*
 *    Copyright (c) National Instruments 1998.  All Rights Reserved.         *
 *---------------------------------------------------------------------------*
 *                                                                           *
 * Title:       iviswtch.h                                                   * 
 * Purpose:     IviSwtch Class declarations for the Fundamental and Extended * 
 *              Capabilities.                                                * 
 *                                                                           *
 *****************************************************************************/

#ifndef __IVISWTCH_HEADER
#define __IVISWTCH_HEADER

#include <ivi.h>

#if defined(__cplusplus) || defined(__cplusplus__)
extern "C" {
#endif

/****************************************************************************
 *----------------- Instrument Driver Revision Information -----------------*
 ****************************************************************************/

#define IVISWTCH_MAJOR_VERSION                  1
#define IVISWTCH_MINOR_VERSION                  0

/*****************************************************************************
 *-------------------- IviSwtch Class Attribute Defines ---------------------*
 *****************************************************************************/

    /*- IVI Inherent Attributes ---------------------------------------------*/

#define IVISWTCH_ATTR_CACHE                     IVI_ATTR_CACHE                      /* ViBoolean */ 
#define IVISWTCH_ATTR_DEFER_UPDATE              IVI_ATTR_DEFER_UPDATE               /* ViBoolean */
#define IVISWTCH_ATTR_RETURN_DEFERRED_VALUES    IVI_ATTR_RETURN_DEFERRED_VALUES     /* ViBoolean */
#define IVISWTCH_ATTR_SIMULATE                  IVI_ATTR_SIMULATE                   /* ViBoolean */
#define IVISWTCH_ATTR_SPY                       IVI_ATTR_SPY                        /* ViBoolean */
#define IVISWTCH_ATTR_RANGE_CHECK               IVI_ATTR_RANGE_CHECK                /* ViBoolean */
#define IVISWTCH_ATTR_USE_SPECIFIC_SIMULATION   IVI_ATTR_USE_SPECIFIC_SIMULATION    /* ViBoolean, hidden */
#define IVISWTCH_ATTR_INTERCHANGE_CHECK         IVI_ATTR_INTERCHANGE_CHECK          /* ViBoolean */
#define IVISWTCH_ATTR_PRIMARY_ERROR             IVI_ATTR_PRIMARY_ERROR              /* ViStatus  */
#define IVISWTCH_ATTR_SECONDARY_ERROR           IVI_ATTR_SECONDARY_ERROR            /* ViStatus  */
#define IVISWTCH_ATTR_ERROR_ELABORATION         IVI_ATTR_ERROR_DESCRIPTION          /* ViString  */
#define IVISWTCH_ATTR_NUM_CHANNELS              IVI_ATTR_NUM_CHANNELS               /* ViInt32, Read-only   */
#define IVISWTCH_ATTR_GROUP_CAPABILITIES        IVI_ATTR_GROUP_CAPABILITIES         /* ViString  */
#define IVISWTCH_ATTR_FUNCTION_CAPABILITIES     IVI_ATTR_FUNCTION_CAPABILITIES      /* ViString  */
#define IVISWTCH_ATTR_ATTRIBUTE_CAPABILITIES    IVI_ATTR_ATTRIBUTE_CAPABILITIES     /* ViString  */
#define IVISWTCH_ATTR_ENGINE_MAJOR_VERSION      IVI_ATTR_ENGINE_MAJOR_VERSION       /* ViInt32   */
#define IVISWTCH_ATTR_ENGINE_MINOR_VERSION      IVI_ATTR_ENGINE_MINOR_VERSION       /* ViInt32   */
#define IVISWTCH_ATTR_CLASS_MAJOR_VERSION       IVI_ATTR_CLASS_MAJOR_VERSION        /* ViInt32   */
#define IVISWTCH_ATTR_CLASS_MINOR_VERSION       IVI_ATTR_CLASS_MINOR_VERSION        /* ViInt32   */
#define IVISWTCH_ATTR_CLASS_REVISION            IVI_ATTR_CLASS_REVISION             /* ViString  */
#define IVISWTCH_ATTR_DRIVER_MAJOR_VERSION      IVI_ATTR_DRIVER_MAJOR_VERSION       /* ViInt32   */
#define IVISWTCH_ATTR_DRIVER_MINOR_VERSION      IVI_ATTR_DRIVER_MINOR_VERSION       /* ViInt32   */
#define IVISWTCH_ATTR_DRIVER_REVISION           IVI_ATTR_DRIVER_REVISION            /* ViString  */
#define IVISWTCH_ATTR_QUERY_INSTR_STATUS        IVI_ATTR_QUERY_INSTR_STATUS         /* ViBoolean */

    /*- IviSwtch Fundamental Attributes -------------------------------------*/

    /*- Channel Configuration -*/
#define IVISWTCH_ATTR_IS_SOURCE_CHANNEL         (IVI_CLASS_PUBLIC_ATTR_BASE + 1L)   /* ViBoolean, Channel-based */
#define IVISWTCH_ATTR_IS_DEBOUNCED              (IVI_CLASS_PUBLIC_ATTR_BASE + 2L)   /* ViBoolean, Read-only */
#define IVISWTCH_ATTR_IS_CONFIGURATION_CHANNEL  (IVI_CLASS_PUBLIC_ATTR_BASE + 3L)   /* ViBoolean, Channel-based */

    /*- Module Characteristics -*/
#define IVISWTCH_ATTR_SETTLING_TIME             (IVI_CLASS_PUBLIC_ATTR_BASE + 4L)   /* ViReal64, Channel-based */
#define IVISWTCH_ATTR_BANDWIDTH                 (IVI_CLASS_PUBLIC_ATTR_BASE + 5L)   /* ViReal64, Read-only, Channel-based */
#define IVISWTCH_ATTR_MAX_DC_VOLTAGE            (IVI_CLASS_PUBLIC_ATTR_BASE + 6L)   /* ViReal64, Read-only, Channel-based */
#define IVISWTCH_ATTR_MAX_AC_VOLTAGE            (IVI_CLASS_PUBLIC_ATTR_BASE + 7L)   /* ViReal64, Read-only, Channel-based */
#define IVISWTCH_ATTR_MAX_SWITCHING_DC_CURRENT  (IVI_CLASS_PUBLIC_ATTR_BASE + 8L)   /* ViReal64, Read-only, Channel-based */
#define IVISWTCH_ATTR_MAX_SWITCHING_AC_CURRENT  (IVI_CLASS_PUBLIC_ATTR_BASE + 9L)   /* ViReal64, Read-only, Channel-based */
#define IVISWTCH_ATTR_MAX_CARRY_DC_CURRENT      (IVI_CLASS_PUBLIC_ATTR_BASE + 10L)  /* ViReal64, Read-only, Channel-based */
#define IVISWTCH_ATTR_MAX_CARRY_AC_CURRENT      (IVI_CLASS_PUBLIC_ATTR_BASE + 11L)  /* ViReal64, Read-only, Channel-based */
#define IVISWTCH_ATTR_MAX_SWITCHING_DC_POWER    (IVI_CLASS_PUBLIC_ATTR_BASE + 12L)  /* ViReal64, Read-only, Channel-based */
#define IVISWTCH_ATTR_MAX_SWITCHING_AC_POWER    (IVI_CLASS_PUBLIC_ATTR_BASE + 13L)  /* ViReal64, Read-only, Channel-based */
#define IVISWTCH_ATTR_MAX_CARRY_DC_POWER        (IVI_CLASS_PUBLIC_ATTR_BASE + 14L)  /* ViReal64, Read-only, Channel-based */
#define IVISWTCH_ATTR_MAX_CARRY_AC_POWER        (IVI_CLASS_PUBLIC_ATTR_BASE + 15L)  /* ViReal64, Read-only, Channel-based */
#define IVISWTCH_ATTR_CHARACTERISTIC_IMPEDANCE  (IVI_CLASS_PUBLIC_ATTR_BASE + 16L)  /* ViReal64, Read-only, Channel-based */
#define IVISWTCH_ATTR_WIRE_MODE                 (IVI_CLASS_PUBLIC_ATTR_BASE + 17L)  /* ViInt32, Channel-based */

    /*- IviSwtch Extended Attributes ----------------------------------------*/

    /*- IviSwitchScanner Extension Group -*/
#define IVISWTCH_ATTR_NUM_OF_ROWS               (IVI_CLASS_PUBLIC_ATTR_BASE + 18L)  /* ViInt32, Read-only */
#define IVISWTCH_ATTR_NUM_OF_COLUMNS            (IVI_CLASS_PUBLIC_ATTR_BASE + 19L)  /* ViInt32, Read-only */
#define IVISWTCH_ATTR_SCAN_LIST                 (IVI_CLASS_PUBLIC_ATTR_BASE + 20L)  /* ViString */
#define IVISWTCH_ATTR_SCAN_MODE                 (IVI_CLASS_PUBLIC_ATTR_BASE + 21L)  /* ViInt32 */
#define IVISWTCH_ATTR_TRIGGER_INPUT             (IVI_CLASS_PUBLIC_ATTR_BASE + 22L)  /* ViInt32 */
#define IVISWTCH_ATTR_SCAN_ADVANCED_OUTPUT      (IVI_CLASS_PUBLIC_ATTR_BASE + 23L)  /* ViInt32 */
#define IVISWTCH_ATTR_IS_SCANNING               (IVI_CLASS_PUBLIC_ATTR_BASE + 24L)  /* ViBoolean, Read-only */
#define IVISWTCH_ATTR_SCAN_DELAY                (IVI_CLASS_PUBLIC_ATTR_BASE + 25L)  /* ViReal64 */

/*****************************************************************************
 *---------------- IviSwtch Class Attribute Value Defines -------------------*
 *****************************************************************************/

    /* Defined values for IVISWTCH_ATTR_SCAN_MODE */
#define IVISWTCH_VAL_NONE                                   0
#define IVISWTCH_VAL_BREAK_BEFORE_MAKE                      1
#define IVISWTCH_VAL_BREAK_AFTER_MAKE                       2

    /* Defined bases for input and output triggers */
#define IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE           100
#define IVISWTCH_VAL_TRIGGER_SPECIFIC_EXT_BASE              1000
#define IVISWTCH_VAL_SCAN_ADVANCED_OUTPUT_CLASS_EXT_BASE    100
#define IVISWTCH_VAL_SCAN_ADVANCED_OUTPUT_SPECIFIC_EXT_BASE 1000


    /* Defined values for IVISWTCH_ATTR_TRIGGER_INPUT */
#define IVISWTCH_VAL_IMMEDIATE                              1
#define IVISWTCH_VAL_EXTERNAL                               2
#define IVISWTCH_VAL_SW_TRIG_FUNC                           3
#define IVISWTCH_VAL_GPIB_GET            (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 1)
#define IVISWTCH_VAL_TTL0                (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 11)
#define IVISWTCH_VAL_TTL1                (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 12)
#define IVISWTCH_VAL_TTL2                (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 13)
#define IVISWTCH_VAL_TTL3                (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 14)
#define IVISWTCH_VAL_TTL4                (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 15)
#define IVISWTCH_VAL_TTL5                (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 16)
#define IVISWTCH_VAL_TTL6                (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 17)
#define IVISWTCH_VAL_TTL7                (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 18)
#define IVISWTCH_VAL_ECL0                (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 19)
#define IVISWTCH_VAL_ECL1                (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 20)
#define IVISWTCH_VAL_PXI_STAR            (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 25)
#define IVISWTCH_VAL_RTSI_0              (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 40)
#define IVISWTCH_VAL_RTSI_1              (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 41)
#define IVISWTCH_VAL_RTSI_2              (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 42)
#define IVISWTCH_VAL_RTSI_3              (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 43)
#define IVISWTCH_VAL_RTSI_4              (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 44)
#define IVISWTCH_VAL_RTSI_5              (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 45)
#define IVISWTCH_VAL_RTSI_6              (IVISWTCH_VAL_TRIGGER_INPUT_CLASS_EXT_BASE + 46)

    /* Defined values for IVISWTCH_ATTR_SCAN_ADVANCED_OUTPUT */
#define IVISWTCH_VAL_GPIB_SRQ                       5
/* #define IVISWTCH_VAL_NONE                        DEFINED ABOVE */
/* #define IVISWTCH_VAL_EXTERNAL                    DEFINED ABOVE */
/* #define IVISWTCH_VAL_TTL0                        DEFINED ABOVE */
/* #define IVISWTCH_VAL_TTL1                        DEFINED ABOVE */
/* #define IVISWTCH_VAL_TTL2                        DEFINED ABOVE */
/* #define IVISWTCH_VAL_TTL3                        DEFINED ABOVE */
/* #define IVISWTCH_VAL_TTL4                        DEFINED ABOVE */
/* #define IVISWTCH_VAL_TTL5                        DEFINED ABOVE */
/* #define IVISWTCH_VAL_TTL6                        DEFINED ABOVE */
/* #define IVISWTCH_VAL_TTL7                        DEFINED ABOVE */
/* #define IVISWTCH_VAL_ECL0                        DEFINED ABOVE */
/* #define IVISWTCH_VAL_ECL1                        DEFINED ABOVE */
/* #define IVISWTCH_VAL_RTSI_0                      DEFINED ABOVE */
/* #define IVISWTCH_VAL_RTSI_1                      DEFINED ABOVE */
/* #define IVISWTCH_VAL_RTSI_2                      DEFINED ABOVE */
/* #define IVISWTCH_VAL_RTSI_3                      DEFINED ABOVE */
/* #define IVISWTCH_VAL_RTSI_4                      DEFINED ABOVE */
/* #define IVISWTCH_VAL_RTSI_5                      DEFINED ABOVE */
/* #define IVISWTCH_VAL_RTSI_6                      DEFINED ABOVE */

    /* Defined values for IVISWTCH_ATTR_WIRE_MODE */
#define IVISWTCH_VAL_1_WIRE                         1
#define IVISWTCH_VAL_2_WIRE                         2
#define IVISWTCH_VAL_3_WIRE                         3
#define IVISWTCH_VAL_4_WIRE                         4

    /* Defined values for IviSwtch_CanConnect path capability parameter */
#define IVISWTCH_VAL_PATH_AVAILABLE                 1
#define IVISWTCH_VAL_PATH_EXISTS                    2
#define IVISWTCH_VAL_PATH_UNSUPPORTED               3
#define IVISWTCH_VAL_RSRC_IN_USE                    4
#define IVISWTCH_VAL_SOURCE_CONFLICT                5
#define IVISWTCH_VAL_CHANNEL_NOT_AVAILABLE          6

/*****************************************************************************
 *-------- IviScope Class Instrument Driver Function Declarations -----------*
 *****************************************************************************/

    /*- Required VXIplug&play Functions -*/
ViStatus _VI_FUNC IviSwtch_init (ViChar logicalName[], ViBoolean IDQuery,
                                 ViBoolean resetDevice, ViSession* vi);
ViStatus _VI_FUNC IviSwtch_close (ViSession vi);
ViStatus _VI_FUNC IviSwtch_reset (ViSession vi);
ViStatus _VI_FUNC IviSwtch_self_test (ViSession vi, ViInt16* selfTestResult,
                                      ViChar selfTestMessage[]);
ViStatus _VI_FUNC IviSwtch_error_query (ViSession vi, ViInt32* errorCode,
                                        ViChar errorMessage[]);
ViStatus _VI_FUNC IviSwtch_error_message (ViSession vi, ViStatus statusCode,
                                          ViChar message[]);
ViStatus _VI_FUNC IviSwtch_revision_query (ViSession vi, ViChar driverRev[],
                                           ViChar instrRev[]);

    /*- Required IVI Functions -*/
ViStatus _VI_FUNC IviSwtch_IviInit (ViChar logicalName[], ViBoolean IDQuery,
                                    ViBoolean resetDevice, ViSession vi);
ViStatus _VI_FUNC IviSwtch_IviClose (ViSession vi);

    /*- IviSwtch Fundamental Capabilities -*/
ViStatus _VI_FUNC IviSwtch_Connect (ViSession vi, ViConstString channel1,
                                    ViConstString channel2);
ViStatus _VI_FUNC IviSwtch_Disconnect (ViSession vi, ViConstString channel1,
                                       ViConstString channel2);
ViStatus _VI_FUNC IviSwtch_GetPath (ViSession vi, ViConstString channel1,
                                    ViConstString channel2, ViInt32 bufSize,
                                    ViChar pathList[]);
ViStatus _VI_FUNC IviSwtch_SetPath (ViSession vi, ViConstString pathList);
ViStatus _VI_FUNC IviSwtch_CanConnect (ViSession vi, ViConstString channel1,
                                       ViConstString channel2, 
                                       ViInt32* pathCapable);
ViStatus _VI_FUNC IviSwtch_DisconnectAll (ViSession vi);
ViStatus _VI_FUNC IviSwtch_IsDebounced (ViSession vi, ViInt32 *isDebounced);
ViStatus _VI_FUNC IviSwtch_WaitForDebounce (ViSession vi, ViInt32 maxTime);

    /*- IviSwtchScanner Extension Group -*/
ViStatus _VI_FUNC IviSwtch_ConfigureScanList (ViSession vi, 
                                              ViConstString scanList, 
                                              ViInt32 scanMode);
ViStatus _VI_FUNC IviSwtch_ConfigureScanTrigger (ViSession vi, 
                                                 ViReal64 scanDelay,
                                                 ViInt32 triggerInput, 
                                                 ViInt32 scanAdvancedOutput);
ViStatus _VI_FUNC IviSwtch_InitiateScan (ViSession vi);
ViStatus _VI_FUNC IviSwtch_IsScanning (ViStatus vi, ViBoolean* isScanning);
ViStatus _VI_FUNC IviSwtch_WaitForScanComplete (ViSession vi, ViInt32 maxTime);
ViStatus _VI_FUNC IviSwtch_AbortScan (ViSession vi);

    /*- IviSwtch Typesafe Get, Set, and CheckAttribute<type> Functions -*/
ViStatus  _VI_FUNC IviSwtch_GetAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attributeId, ViInt32* value);
ViStatus  _VI_FUNC IviSwtch_SetAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attributeId, ViInt32 value);
ViStatus  _VI_FUNC IviSwtch_CheckAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attributeId, ViInt32 value);

ViStatus  _VI_FUNC IviSwtch_GetAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attributeId, ViReal64* value);
ViStatus  _VI_FUNC IviSwtch_SetAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attributeId, ViReal64 value);
ViStatus  _VI_FUNC IviSwtch_CheckAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attributeId, ViReal64 value);

ViStatus  _VI_FUNC IviSwtch_GetAttributeViString (ViSession vi, ViConstString channelName, ViAttr attributeId, ViInt32 bufSize, ViChar value[]);
ViStatus  _VI_FUNC IviSwtch_SetAttributeViString (ViSession vi, ViConstString channelName, ViAttr attributeId, ViConstString value);
ViStatus  _VI_FUNC IviSwtch_CheckAttributeViString (ViSession vi, ViConstString channelName, ViAttr attributeId, ViConstString value); 

ViStatus  _VI_FUNC IviSwtch_GetAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attributeId, ViSession* value);
ViStatus  _VI_FUNC IviSwtch_SetAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attributeId, ViSession value);
ViStatus  _VI_FUNC IviSwtch_CheckAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attributeId, ViSession value);

ViStatus  _VI_FUNC IviSwtch_GetAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attributeId, ViBoolean* value);
ViStatus  _VI_FUNC IviSwtch_SetAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attributeId, ViBoolean value);
ViStatus  _VI_FUNC IviSwtch_CheckAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attributeId, ViBoolean value);

    /*- Lock and Unlock Functions -*/
ViStatus  _VI_FUNC IviSwtch_LockSession (ViSession vi, ViBoolean* callerHasLock);
ViStatus  _VI_FUNC IviSwtch_UnlockSession (ViSession vi, ViBoolean* callerHasLock);

    /*- Error Information Functions -*/
ViStatus  _VI_FUNC IviSwtch_GetErrorInfo (ViSession vi, ViStatus* primaryError,
                                          ViStatus* secondaryError,
                                          ViChar errorElaboration[IVI_MAX_MESSAGE_BUF_SIZE]);
ViStatus  _VI_FUNC IviSwtch_ClearErrorInfo (ViSession vi);

/*****************************************************************************
 *---------------- IviSwtch Class Error And Completion Codes ----------------*
 *****************************************************************************/

#define IVISWTCH_WARN_PATH_REMAINS                  (IVI_CLASS_WARN_BASE +  1L)
#define IVISWTCH_WARN_IMPLICIT_CONNECTION_EXISTS    (IVI_CLASS_WARN_BASE +  2L)

#define IVISWTCH_ERROR_INVALID_SWITCH_PATH          (IVI_CLASS_ERROR_BASE + 1L)
#define IVISWTCH_ERROR_INVALID_SCAN_LIST            (IVI_CLASS_ERROR_BASE + 2L)
#define IVISWTCH_ERROR_RSRC_IN_USE                  (IVI_CLASS_ERROR_BASE + 3L)
#define IVISWTCH_ERROR_EMPTY_SCAN_LIST              (IVI_CLASS_ERROR_BASE + 4L)
#define IVISWTCH_ERROR_EMPTY_SWITCH_PATH            (IVI_CLASS_ERROR_BASE + 5L)
#define IVISWTCH_ERROR_SCAN_IN_PROGRESS             (IVI_CLASS_ERROR_BASE + 6L)
#define IVISWTCH_ERROR_NO_SCAN_IN_PROGRESS          (IVI_CLASS_ERROR_BASE + 7L)
#define IVISWTCH_ERROR_NO_SUCH_PATH                 (IVI_CLASS_ERROR_BASE + 8L)
#define IVISWTCH_ERROR_IS_CONFIGURATION_CHANNEL     (IVI_CLASS_ERROR_BASE + 9L)
#define IVISWTCH_ERROR_NOT_A_CONFIGURATION_CHANNEL  (IVI_CLASS_ERROR_BASE + 10L)
#define IVISWTCH_ERROR_ATTEMPT_TO_CONNECT_SOURCES   (IVI_CLASS_ERROR_BASE + 11L)
#define IVISWTCH_ERROR_EXPLICIT_CONNECTION_EXISTS   (IVI_CLASS_ERROR_BASE + 12L)
#define IVISWTCH_ERROR_LEG_MISSING_FIRST_CHANNEL    (IVI_CLASS_ERROR_BASE + 13L)
#define IVISWTCH_ERROR_LEG_MISSING_SECOND_CHANNEL   (IVI_CLASS_ERROR_BASE + 14L)
#define IVISWTCH_ERROR_CHANNEL_DUPLICATED_IN_LEG    (IVI_CLASS_ERROR_BASE + 15L)
#define IVISWTCH_ERROR_CHANNEL_DUPLICATED_IN_PATH   (IVI_CLASS_ERROR_BASE + 16L)
#define IVISWTCH_ERROR_PATH_NOT_FOUND               (IVI_CLASS_ERROR_BASE + 17L)
#define IVISWTCH_ERROR_DISCONTINUOUS_PATH           (IVI_CLASS_ERROR_BASE + 18L)
#define IVISWTCH_ERROR_CANNOT_CONNECT_DIRECTLY      (IVI_CLASS_ERROR_BASE + 19L)
#define IVISWTCH_ERROR_CHANNELS_ALREADY_CONNECTED   (IVI_CLASS_ERROR_BASE + 20L)
#define IVISWTCH_ERROR_CANNOT_CONNECT_TO_ITSELF     (IVI_CLASS_ERROR_BASE + 21L)

#define IVISWTCH_WARNMSG_PATH_REMAINS               "Some connections remain "\
                                                    "after disconnecting."
#define IVISWTCH_WARNMSG_IMPLICIT_CONNECTION_EXISTS "The channels are implicitly connected."

#define IVISWTCH_ERRMSG_INVALID_SWITCH_PATH         "Invalid path string."
#define IVISWTCH_ERRMSG_INVALID_SCAN_LIST           "Invalid Scan List string."
#define IVISWTCH_ERRMSG_RSRC_IN_USE                 "One of the channels is a "\
                                        "configuration channel that is in use "\
                                        "or is a common multiplexer channel "\
                                        "that is in use."
#define IVISWTCH_ERRMSG_EMPTY_SCAN_LIST             "The scan list string is empty."
#define IVISWTCH_ERRMSG_EMPTY_SWITCH_PATH           "The path string is empty."
#define IVISWTCH_ERRMSG_SCAN_IN_PROGRESS            "The switch module is "\
                                        "currently in scanning mode, and the "\
                                        "operation cannot be performed at this time."
#define IVISWTCH_ERRMSG_NO_SCAN_IN_PROGRESS         "The switch module is not "\
                                        "currently in scanning mode, and the "\
                                        "operation cannot be performed at this time."
#define IVISWTCH_ERRMSG_NO_SUCH_PATH                "No explicit path exists "\
                                        "between the two channels."
#define IVISWTCH_ERRMSG_IS_CONFIGURATION_CHANNEL    "You cannot make an explicit "\
                                        "connection to a configuration channel."
#define IVISWTCH_ERRMSG_NOT_A_CONFIGURATION_CHANNEL "One of the non-terminal "\
                                        "channels in the path is not a "\
                                        "configuration channel."
#define IVISWTCH_ERRMSG_ATTEMPT_TO_CONNECT_SOURCES  "You cannot make a connection "\
                                        "between two different sources."
#define IVISWTCH_ERRMSG_EXPLICIT_CONNECTION_EXISTS  "An explicit connection "\
                                        "between the channels already exists."
#define IVISWTCH_ERRMSG_LEG_MISSING_FIRST_CHANNEL   "A leg in the path does "\
                                        "not begin with a channel name."
#define IVISWTCH_ERRMSG_LEG_MISSING_SECOND_CHANNEL  "A leg in the path is "\
                                        "missing the second channel."
#define IVISWTCH_ERRMSG_CHANNEL_DUPLICATED_IN_LEG   "The first and second "\
                                        "channels in the leg are the same."
#define IVISWTCH_ERRMSG_CHANNEL_DUPLICATED_IN_PATH  "A channel name is "\
                                        "duplicated in the path string."
#define IVISWTCH_ERRMSG_PATH_NOT_FOUND              "No path was found "\
                                        "between the two channels."
#define IVISWTCH_ERRMSG_DISCONTINUOUS_PATH          "The first channel of a "\
                                        "leg in the path is not the same as "\
                                        "the second channel in the previous leg."
#define IVISWTCH_ERRMSG_CANNOT_CONNECT_DIRECTLY     "The path contains a leg "\
                                        "with two channels that cannot be "\
                                        "directly connected."
#define IVISWTCH_ERRMSG_CHANNELS_ALREADY_CONNECTED  "A leg in the path "\
                                        "contains two channels that are "\
                                        "already directly connected."
#define IVISWTCH_ERRMSG_CANNOT_CONNECT_TO_ITSELF    "A channel cannot be "\
                                        "connected to itself."


#define IVISWTCH_ERROR_CODES_AND_MSGS \
    {IVISWTCH_WARN_PATH_REMAINS                 , IVISWTCH_WARNMSG_PATH_REMAINS       },        \
    {IVISWTCH_WARN_IMPLICIT_CONNECTION_EXISTS   , IVISWTCH_WARNMSG_IMPLICIT_CONNECTION_EXISTS}, \
    {IVISWTCH_ERROR_INVALID_SWITCH_PATH         , IVISWTCH_ERRMSG_INVALID_SWITCH_PATH },        \
    {IVISWTCH_ERROR_INVALID_SCAN_LIST           , IVISWTCH_ERRMSG_INVALID_SCAN_LIST   },        \
    {IVISWTCH_ERROR_RSRC_IN_USE                 , IVISWTCH_ERRMSG_RSRC_IN_USE         },        \
    {IVISWTCH_ERROR_EMPTY_SCAN_LIST             , IVISWTCH_ERRMSG_EMPTY_SCAN_LIST     },        \
    {IVISWTCH_ERROR_EMPTY_SWITCH_PATH           , IVISWTCH_ERRMSG_EMPTY_SWITCH_PATH   },        \
    {IVISWTCH_ERROR_SCAN_IN_PROGRESS            , IVISWTCH_ERRMSG_SCAN_IN_PROGRESS    },        \
    {IVISWTCH_ERROR_NO_SCAN_IN_PROGRESS         , IVISWTCH_ERRMSG_NO_SCAN_IN_PROGRESS },        \
    {IVISWTCH_ERROR_NO_SUCH_PATH                , IVISWTCH_ERRMSG_NO_SUCH_PATH        },        \
    {IVISWTCH_ERROR_IS_CONFIGURATION_CHANNEL    , IVISWTCH_ERRMSG_IS_CONFIGURATION_CHANNEL},    \
    {IVISWTCH_ERROR_NOT_A_CONFIGURATION_CHANNEL , IVISWTCH_ERRMSG_NOT_A_CONFIGURATION_CHANNEL}, \
    {IVISWTCH_ERROR_ATTEMPT_TO_CONNECT_SOURCES  , IVISWTCH_ERRMSG_ATTEMPT_TO_CONNECT_SOURCES},  \
    {IVISWTCH_ERROR_EXPLICIT_CONNECTION_EXISTS  , IVISWTCH_ERRMSG_EXPLICIT_CONNECTION_EXISTS},  \
    {IVISWTCH_ERROR_LEG_MISSING_FIRST_CHANNEL   , IVISWTCH_ERRMSG_LEG_MISSING_FIRST_CHANNEL},   \
    {IVISWTCH_ERROR_LEG_MISSING_SECOND_CHANNEL  , IVISWTCH_ERRMSG_LEG_MISSING_SECOND_CHANNEL},  \
    {IVISWTCH_ERROR_CHANNEL_DUPLICATED_IN_LEG   , IVISWTCH_ERRMSG_CHANNEL_DUPLICATED_IN_LEG},   \
    {IVISWTCH_ERROR_CHANNEL_DUPLICATED_IN_PATH  , IVISWTCH_ERRMSG_CHANNEL_DUPLICATED_IN_PATH},  \
    {IVISWTCH_ERROR_PATH_NOT_FOUND              , IVISWTCH_ERRMSG_PATH_NOT_FOUND      },        \
    {IVISWTCH_ERROR_DISCONTINUOUS_PATH          , IVISWTCH_ERRMSG_DISCONTINUOUS_PATH  },        \
    {IVISWTCH_ERROR_CANNOT_CONNECT_DIRECTLY     , IVISWTCH_ERRMSG_CANNOT_CONNECT_DIRECTLY},     \
    {IVISWTCH_ERROR_CHANNELS_ALREADY_CONNECTED  , IVISWTCH_ERRMSG_CHANNELS_ALREADY_CONNECTED},  \
    {IVISWTCH_ERROR_CANNOT_CONNECT_TO_ITSELF    , IVISWTCH_ERRMSG_CANNOT_CONNECT_TO_ITSELF}
/*****************************************************************************
 *---------------------------- End Include File -----------------------------*
 *****************************************************************************/

#if defined(__cplusplus) || defined(__cplusplus__)
}
#endif

#endif /* __IVISWTCH_HEADER */

