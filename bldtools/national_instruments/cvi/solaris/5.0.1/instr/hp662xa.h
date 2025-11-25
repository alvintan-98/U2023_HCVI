/****************************************************************************
 *                       Hewlett-Packard 662xA Power Supply                           
 *---------------------------------------------------------------------------
 *   Copyright (c) National Instruments 1998.  All Rights Reserved.         
 *---------------------------------------------------------------------------
 *                                                                          
 * Title:    HP662XA.h                                        
 * Purpose:  Hewlett-Packard 662xA Power Supply                                       
 *           instrument driver declarations.                                
 *                                                                          
 ****************************************************************************/

#ifndef __HP662XA_HEADER
#define __HP662XA_HEADER

#include <ivi.h>
#include <ivipower.h>

#if defined(__cplusplus) || defined(__cplusplus__)
extern "C" {
#endif

/****************************************************************************
 *----------------- Instrument Driver Revision Information -----------------*
 ****************************************************************************/
#define HP662XA_MAJOR_VERSION                  1     /* Instrument driver major version */
#define HP662XA_MINOR_VERSION                 10     /* Instrument driver minor version */

/**************************************************************************** 
 *------------------------------ Useful Macros -----------------------------* 
 ****************************************************************************/

    /* Defined values for maxTime parameter to the MeasureOutput function */
#define HP662XA_VAL_MAX_TIME_INFINITE          IVIPOWER_VAL_MAX_TIME_INFINITE
#define HP662XA_VAL_MAX_TIME_NONE              IVIPOWER_VAL_MAX_TIME_NONE

    /* Status/Mask Register Bits */
#define HP662XA_CONSTANT_VOLTAGE_BIT           (1L << 0)
#define HP662XA_CONSTANT_CURRENT_BIT           (1L << 1)
#define HP662XA_NEGATIVE_CURRENT_LIMIT_BIT     (1L << 2)
#define HP662XA_OVER_VOLTAGE_BIT               (1L << 3)
#define HP662XA_OVER_TEMPERATURE_BIT           (1L << 4)
#define HP662XA_OUTPUT_UNREGULATED_BIT         (1L << 5)
#define HP662XA_OVER_CURRENT_BIT               (1L << 6)
#define HP662XA_RANGE_CHANGE_BIT               (1L << 7)

    /* Serial Poll Register Bits */
#define HP662XA_FAULT_OUTPUT_1_BIT             (1L << 0)
#define HP662XA_FAULT_OUTPUT_2_BIT             (1L << 1)
#define HP662XA_FAULT_OUTPUT_3_BIT             (1L << 2)
#define HP662XA_FAULT_OUTPUT_4_BIT             (1L << 3)
#define HP662XA_DEVICE_READY_BIT               (1L << 4)
#define HP662XA_DEVICE_ERROR_BIT               (1L << 5)
#define HP662XA_SERVICE_REQUEST_BIT            (1L << 6)
#define HP662XA_POWER_ON_BIT                   (1L << 7)

/**************************************************************************** 
 *---------------------------- Attribute Defines ---------------------------* 
 ****************************************************************************/

    /*- IVI Inherent Instrument Attributes ---------------------------------*/    

        /* User Options */
#define HP662XA_ATTR_RANGE_CHECK               IVI_ATTR_RANGE_CHECK                   /* ViBoolean */
#define HP662XA_ATTR_QUERY_INSTR_STATUS        IVI_ATTR_QUERY_INSTR_STATUS            /* ViBoolean */
#define HP662XA_ATTR_CACHE                     IVI_ATTR_CACHE                         /* ViBoolean */
#define HP662XA_ATTR_SIMULATE                  IVI_ATTR_SIMULATE                      /* ViBoolean */
#define HP662XA_ATTR_RECORD_COERCIONS          IVI_ATTR_RECORD_COERCIONS              /* ViBoolean */

        /* Instrument Capabilities */
#define HP662XA_ATTR_NUM_CHANNELS              IVI_ATTR_NUM_CHANNELS                  /* ViInt32,  read-only */
#define HP662XA_ATTR_SPECIFIC_PREFIX           IVI_ATTR_SPECIFIC_PREFIX               /* ViString, read-only */

        /* Version Info */
#define HP662XA_ATTR_DRIVER_MAJOR_VERSION      IVI_ATTR_DRIVER_MAJOR_VERSION          /* ViInt32,  read-only */
#define HP662XA_ATTR_DRIVER_MINOR_VERSION      IVI_ATTR_DRIVER_MINOR_VERSION          /* ViInt32,  read-only */
#define HP662XA_ATTR_DRIVER_REVISION           IVI_ATTR_DRIVER_REVISION               /* ViString, read-only */
#define HP662XA_ATTR_ENGINE_MAJOR_VERSION      IVI_ATTR_ENGINE_MAJOR_VERSION          /* ViInt32,  read-only */
#define HP662XA_ATTR_ENGINE_MINOR_VERSION      IVI_ATTR_ENGINE_MINOR_VERSION          /* ViInt32,  read-only */
#define HP662XA_ATTR_ENGINE_REVISION           IVI_ATTR_ENGINE_REVISION               /* ViString, read-only */

        /* Error Info */
#define HP662XA_ATTR_PRIMARY_ERROR             IVI_ATTR_PRIMARY_ERROR                 /* ViInt32  */
#define HP662XA_ATTR_SECONDARY_ERROR           IVI_ATTR_SECONDARY_ERROR               /* ViInt32  */
#define HP662XA_ATTR_ERROR_ELABORATION         IVI_ATTR_ERROR_ELABORATION             /* ViString */

        /* Advanced Session I/O */
#define HP662XA_ATTR_VISA_RM_SESSION           IVI_ATTR_VISA_RM_SESSION               /* ViSession, read-only */
#define HP662XA_ATTR_IO_SESSION                IVI_ATTR_IO_SESSION                    /* ViSession, read-only */
#define HP662XA_ATTR_DEFER_UPDATE              IVI_ATTR_DEFER_UPDATE                  /* ViBoolean            */
#define HP662XA_ATTR_RETURN_DEFERRED_VALUES    IVI_ATTR_RETURN_DEFERRED_VALUES        /* ViBoolean            */
    
    /*- Instrument-Specific Attributes -------------------------------------*/

    /*- Basic Instrument Operation -----------------------------------------*/
#define HP662XA_ATTR_WAVEFORM                  IVIPOWER_ATTR_WAVEFORM                 /* ViInt32,   multi-channel                     */
#define HP662XA_ATTR_VOLTAGE_LIMIT             IVIPOWER_ATTR_VOLTAGE_LIMIT            /* ViReal64,  multi-channel, volts              */
#define HP662XA_ATTR_CURRENT_LIMIT             IVIPOWER_ATTR_CURRENT_LIMIT            /* ViReal64,  multi-channel, amperes            */
#define HP662XA_ATTR_OVP_ENABLED               IVIPOWER_ATTR_OVP_ENABLED              /* ViBoolean, multi-channel                     */
#define HP662XA_ATTR_OCP_ENABLED               IVIPOWER_ATTR_OCP_ENABLED              /* ViBoolean, multi-channel                     */
#define HP662XA_ATTR_OUTPUT_CONNECTED          IVIPOWER_ATTR_OUTPUT_CONNECTED         /* ViBoolean, multi-channel                     */
#define HP662XA_ATTR_PEAK_VOLTAGE              IVIPOWER_ATTR_PEAK_VOLTAGE             /* ViReal64,  multi-channel, read-only, volts   */
#define HP662XA_ATTR_PEAK_CURRENT              IVIPOWER_ATTR_PEAK_CURRENT             /* ViReal64,  multi-channel, read-only, amperes */
#define HP662XA_ATTR_DC_VOLTAGE                IVIPOWER_ATTR_DC_VOLTAGE               /* ViReal64,  multi-channel, volts              */

    /*- Single Point Output Measurements -----------------------------------*/
#define HP662XA_ATTR_MEASURE_FUNCTION          IVIPOWER_ATTR_MEASURE_FUNCTION         /* ViInt32, multi-channel */

    /*- Instrument ID ------------------------------------------------------*/
#define HP662XA_ATTR_ID_QUERY_RESPONSE        (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 1L)    /* ViString, read Only */

    /*- Status Registers ---------------------------------------------------*/
#define HP662XA_ATTR_STATUS                   (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 2L)    /* ViInt32,  multi-channel, read-only */
#define HP662XA_ATTR_ACCUMULATED_STATUS       (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 3L)    /* ViInt32,  multi-channel, read-only */
#define HP662XA_ATTR_FAULT                    (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 4L)    /* ViInt32,  multi-channel, read-only */
#define HP662XA_ATTR_FAULT_MASK               (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 5L)    /* ViInt32,  multi-channel            */
#define HP662XA_ATTR_FAULT_DELAY              (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 6L)    /* ViInt32,  multi-channel            */
#define HP662XA_ATTR_SRQ_MASK                 (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 7L)    /* ViInt32                            */

    /*- Non-Volatile Attributes --------------------------------------------*/
#define HP662XA_ATTR_CONNECT_AT_POWER_ON      (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 8L)    /* ViBoolean */
#define HP662XA_ATTR_SRQ_AT_POWER_ON          (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 9L)    /* ViBoolean */

/**************************************************************************** 
 *------------------------ Attribute Value Defines -------------------------* 
 ****************************************************************************/

    /*- Defined values for attribute HP662XA_ATTR_WAVEFORM -*/
#define HP662XA_VAL_WAVEFORM_DC               IVIPOWER_VAL_WAVEFORM_DC

    /*- Defined values for attribute HP662XA_ATTR_MEASURE_FUNCTION -*/
#define HP662XA_VAL_DC_VOLTS                  IVIPOWER_VAL_DC_VOLTS
#define HP662XA_VAL_DC_CURRENT                IVIPOWER_VAL_DC_CURRENT        

/**************************************************************************** 
 *---------------- Instrument Driver Function Declarations -----------------* 
 ****************************************************************************/

    /*- Init and Close Functions -------------------------------------------*/
ViStatus _VI_FUNC  HP662XA_init (ViRsrc resourceName, ViBoolean IDQuery,
                                 ViBoolean resetDevice, ViSession *vi);
ViStatus _VI_FUNC  HP662XA_InitWithOptions (ViRsrc resourceName, ViBoolean IDQuery,
                                            ViBoolean resetDevice, ViString optionString, 
                                            ViSession *newVi);
ViStatus _VI_FUNC  HP662XA_close (ViSession vi);   

    /*- Locking Functions --------------------------------------------------*/
ViStatus _VI_FUNC  HP662XA_LockSession (ViSession vi, ViBoolean *callerHasLock);   
ViStatus _VI_FUNC  HP662XA_UnlockSession (ViSession vi, ViBoolean *callerHasLock);

    /*- Basic Instrument Operation -----------------------------------------*/
ViStatus _VI_FUNC HP662XA_ConnectOutput (ViSession vi,
                                         ViConstString channel);
ViStatus _VI_FUNC HP662XA_DisconnectOutput (ViSession vi,
                                            ViConstString channel);
ViStatus _VI_FUNC HP662XA_ConfigureLimits (ViSession vi,
                                           ViConstString channel,
                                           ViReal64 voltageLimit,
                                           ViReal64 currentLimit,
                                           ViBoolean overVoltageEnabled,
                                           ViBoolean overCurrentEnabled);
ViStatus _VI_FUNC HP662XA_Initiate (ViSession vi);
ViStatus _VI_FUNC HP662XA_Abort (ViSession vi);
ViStatus _VI_FUNC HP662XA_QueryOutputProtection (ViSession vi,
                                                 ViConstString channel,
                                                 ViBoolean* ovpTripped,
                                                 ViBoolean* ocpTripped);
ViStatus _VI_FUNC HP662XA_ResetOutputProtection (ViSession vi,
                                                 ViConstString channel);
ViStatus _VI_FUNC HP662XA_GenerateDCV (ViSession vi,
                                       ViConstString channel,
                                       ViReal64 dcVoltage);
ViStatus _VI_FUNC HP662XA_ConfigureDCV (ViSession vi,
                                        ViConstString channel,
                                        ViReal64 dcVoltage);

    /*- Output Measurements ------------------------------------------------*/
ViStatus _VI_FUNC HP662XA_ConfigureMeasurement (ViSession vi,
                                                ViConstString channel,
                                                ViInt32 measureFunction);
ViStatus _VI_FUNC HP662XA_InitiateMeasurement (ViSession vi);
ViStatus _VI_FUNC HP662XA_FetchMeasurement (ViSession vi,
                                            ViConstString channel,
                                            ViInt32 maxTime,
                                            ViReal64 *measurement);
ViStatus _VI_FUNC HP662XA_ReadMeasurement (ViSession vi,
                                           ViConstString channel,
                                           ViInt32 maxTime,
                                           ViReal64 *measurement);
ViStatus _VI_FUNC HP662XA_MeasureOutput (ViSession vi,
                                         ViConstString channel,
                                         ViInt32 measureFunction,
                                         ViInt32 maxTime,
                                         ViReal64 *measurement);

    /*- State Save/Recall --------------------------------------------------*/
ViStatus _VI_FUNC HP662XA_SaveState (ViSession vi, ViInt32 location);
ViStatus _VI_FUNC HP662XA_RecallState (ViSession vi, ViInt32 location);
    
    /*- Error Functions ----------------------------------------------------*/
ViStatus _VI_FUNC  HP662XA_error_query (ViSession vi, ViInt32 *errorCode,
                                        ViChar errorMessage[]);
ViStatus _VI_FUNC  HP662XA_GetErrorInfo (ViSession vi, ViStatus *primaryError, 
                                         ViStatus *secondaryError, 
                                         ViChar errorElaboration[256]);
ViStatus _VI_FUNC  HP662XA_ClearErrorInfo (ViSession vi);
ViStatus _VI_FUNC  HP662XA_error_message (ViSession vi, ViStatus errorCode,
                                          ViChar errorMessage[256]);
    
    /*- Utility Functions --------------------------------------------------*/
ViStatus _VI_FUNC  HP662XA_reset (ViSession vi);
ViStatus _VI_FUNC  HP662XA_self_test (ViSession vi, ViInt16 *selfTestResult,
                                      ViChar selfTestMessage[]);
ViStatus _VI_FUNC  HP662XA_revision_query (ViSession vi, 
                                           ViChar instrumentDriverRevision[],
                                           ViChar firmwareRevision[]);
ViStatus _VI_FUNC  HP662XA_WriteInstrData (ViSession vi, ViConstString writeBuffer); 
ViStatus _VI_FUNC  HP662XA_ReadInstrData  (ViSession vi, ViInt32 numBytes, 
                                           ViChar rdBuf[], ViInt32 *bytesRead);

    /*- Set, Get, and Check Attribute Functions ----------------------------*/
ViStatus _VI_FUNC  HP662XA_GetAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 *value);
ViStatus _VI_FUNC  HP662XA_GetAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 *value);
ViStatus _VI_FUNC  HP662XA_GetAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 bufSize, ViChar value[]); 
ViStatus _VI_FUNC  HP662XA_GetAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession *value);
ViStatus _VI_FUNC  HP662XA_GetAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean *value);

ViStatus _VI_FUNC  HP662XA_SetAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 value);
ViStatus _VI_FUNC  HP662XA_SetAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 value);
ViStatus _VI_FUNC  HP662XA_SetAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViConstString value); 
ViStatus _VI_FUNC  HP662XA_SetAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession value);
ViStatus _VI_FUNC  HP662XA_SetAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean value);

ViStatus _VI_FUNC  HP662XA_CheckAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 value);
ViStatus _VI_FUNC  HP662XA_CheckAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 value);
ViStatus _VI_FUNC  HP662XA_CheckAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViConstString value); 
ViStatus _VI_FUNC  HP662XA_CheckAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession value);
ViStatus _VI_FUNC  HP662XA_CheckAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean value);

    /*********************************************************
        Functions reserved for class driver use only.
        End-users should not call these functions.  
     *********************************************************/
ViStatus _VI_FUNC  HP662XA_IviInit (ViRsrc resourceName, ViBoolean IDQuery, 
                                    ViBoolean reset, ViSession vi);
ViStatus _VI_FUNC  HP662XA_IviClose (ViSession vi);   

/****************************************************************************
 *------------------------ Error And Completion Codes ----------------------*
 ****************************************************************************/
#define HP662XA_WARN_VOLTAGE_DECREASED     IVIPOWER_WARN_VOLTAGE_DECREASED
#define HP662XA_WARN_CURRENT_DECREASED     IVIPOWER_WARN_CURRENT_DECREASED

#define HP662XA_ERROR_OVER_VOLTAGE         IVIPOWER_ERROR_OVER_VOLTAGE
#define HP662XA_ERROR_OVER_CURRENT         IVIPOWER_ERROR_OVER_CURRENT
#define HP662XA_ERROR_OVER_TEMPERATURE     IVIPOWER_ERROR_OVER_TEMPERATURE

/**************************************************************************** 
 *---------------------------- End Include File ----------------------------* 
 ****************************************************************************/
#if defined(__cplusplus) || defined(__cplusplus__)
}
#endif
#endif /* __HP662XA_HEADER */
