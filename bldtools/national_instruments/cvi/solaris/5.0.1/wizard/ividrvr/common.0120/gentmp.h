/****************************************************************************
 *                       @REPLACE[InstrumentName]                           
 *---------------------------------------------------------------------------
 *   Copyright (c) National Instruments 1998.  All Rights Reserved.         
 *---------------------------------------------------------------------------
 *                                                                          
 * Title:    @REPLACE[Prefix].h                                        
 * Purpose:  @REPLACE[InstrumentName]                                       
 *           instrument driver declarations.                                
 *                                                                          
 ****************************************************************************/

#ifndef __@REPLACE[MacroPrefix]_HEADER
#define __@REPLACE[MacroPrefix]_HEADER

#include <ivi.h>
@IMPORT_LINE[ClassIncludeStatement:0]

#if defined(__cplusplus) || defined(__cplusplus__)
extern "C" {
#endif

/****************************************************************************
 *----------------- Instrument Driver Revision Information -----------------*
 ****************************************************************************/
#define @REPLACE[MacroPrefix]_MAJOR_VERSION         1     /* Instrument driver major version */
#define @REPLACE[MacroPrefix]_MINOR_VERSION         0     /* Instrument driver minor version */

/**************************************************************************** 
 *------------------------------ Useful Macros -----------------------------* 
 ****************************************************************************/

@IMPORT_FILE[ClassMacros:0]
        /*=CHANGE:===============================================================
           Add useful instrument macros here.                                                 
         *============================================================END=CHANGE=*/

/**************************************************************************** 
 *---------------------------- Attribute Defines ---------------------------* 
 ****************************************************************************/

    /*- IVI Inherent Instrument Attributes ---------------------------------*/    

        /* User Options */
#define @REPLACE[MacroPrefix]_ATTR_RANGE_CHECK               IVI_ATTR_RANGE_CHECK              /* ViBoolean */
#define @REPLACE[MacroPrefix]_ATTR_QUERY_INSTR_STATUS        IVI_ATTR_QUERY_INSTR_STATUS       /* ViBoolean */
#define @REPLACE[MacroPrefix]_ATTR_CACHE                     IVI_ATTR_CACHE                    /* ViBoolean */
#define @REPLACE[MacroPrefix]_ATTR_SIMULATE                  IVI_ATTR_SIMULATE                 /* ViBoolean */
#define @REPLACE[MacroPrefix]_ATTR_RECORD_COERCIONS          IVI_ATTR_RECORD_COERCIONS         /* ViBoolean */

        /* Instrument Capabilities */
#define @REPLACE[MacroPrefix]_ATTR_NUM_CHANNELS              IVI_ATTR_NUM_CHANNELS             /* ViInt32, Read-only */
#define @REPLACE[MacroPrefix]_ATTR_SPECIFIC_PREFIX           IVI_ATTR_SPECIFIC_PREFIX          /* ViString, Read-only */

        /* Version Info */
#define @REPLACE[MacroPrefix]_ATTR_DRIVER_MAJOR_VERSION      IVI_ATTR_DRIVER_MAJOR_VERSION     /* ViInt32, Read-only */
#define @REPLACE[MacroPrefix]_ATTR_DRIVER_MINOR_VERSION      IVI_ATTR_DRIVER_MINOR_VERSION     /* ViInt32, Read-only */
#define @REPLACE[MacroPrefix]_ATTR_DRIVER_REVISION           IVI_ATTR_DRIVER_REVISION          /* ViString, Read-only */
#define @REPLACE[MacroPrefix]_ATTR_ENGINE_MAJOR_VERSION      IVI_ATTR_ENGINE_MAJOR_VERSION     /* ViInt32, Read-only */
#define @REPLACE[MacroPrefix]_ATTR_ENGINE_MINOR_VERSION      IVI_ATTR_ENGINE_MINOR_VERSION     /* ViInt32, Read-only */
#define @REPLACE[MacroPrefix]_ATTR_ENGINE_REVISION           IVI_ATTR_ENGINE_REVISION          /* ViString, Read-only */

        /* Error Info */
#define @REPLACE[MacroPrefix]_ATTR_PRIMARY_ERROR             IVI_ATTR_PRIMARY_ERROR            /* ViInt32   */
#define @REPLACE[MacroPrefix]_ATTR_SECONDARY_ERROR           IVI_ATTR_SECONDARY_ERROR          /* ViInt32   */
#define @REPLACE[MacroPrefix]_ATTR_ERROR_ELABORATION         IVI_ATTR_ERROR_ELABORATION        /* ViString  */

        /* Advanced Session I/O */
#define @REPLACE[MacroPrefix]_ATTR_VISA_RM_SESSION           IVI_ATTR_VISA_RM_SESSION          /* ViSession, Read-only */
#define @REPLACE[MacroPrefix]_ATTR_IO_SESSION                IVI_ATTR_IO_SESSION               /* ViSession, Read-only */
#define @REPLACE[MacroPrefix]_ATTR_DEFER_UPDATE              IVI_ATTR_DEFER_UPDATE             /* ViBoolean */
#define @REPLACE[MacroPrefix]_ATTR_RETURN_DEFERRED_VALUES    IVI_ATTR_RETURN_DEFERRED_VALUES   /* ViBoolean */
    
    /*- Instrument-Specific Attributes -------------------------------------*/
@IMPORT_FILE[ClassAttrDefines:0]

@BINARY_CONDITION[IDQuery:@IMPORT_FILE[IviSrcDefIDQueryAttr:0]:]
    /*=CHANGE:===============================================================*
        Add attribute definitions here.                                       
        #define @REPLACE[MacroPrefix]_ATTR_MY_ATTRIBUTE     (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 2L) 
     *============================================================END=CHANGE=*/

    
/**************************************************************************** 
 *------------------------ Attribute Value Defines -------------------------* 
 ****************************************************************************/
@IMPORT_FILE[ClassAttrValueDefines:0]

        /* Instrument specific attribute value definitions */

    /*=CHANGE:==============================================================*
        Add value defines for instrument specific attributes here.  Example

    // Defined values for attribute @REPLACE[MacroPrefix]_ATTR_EXAMPLE 

#define @REPLACE[MacroPrefix]_VAL_EXAMPLE_1             1
#define @REPLACE[MacroPrefix]_VAL_EXAMPLE_2             2
#define @REPLACE[MacroPrefix]_VAL_EXAMPLE_3             3
     *===========================================================END=CHANGE=*/

/**************************************************************************** 
 *---------------- Instrument Driver Function Declarations -----------------* 
 ****************************************************************************/

    /*- Init and Close Functions -------------------------------------------*/
ViStatus _VI_FUNC  @REPLACE[Prefix]_init (ViRsrc resourceName, ViBoolean IDQuery,
                                  ViBoolean resetDevice, ViSession *vi);
ViStatus _VI_FUNC  @REPLACE[Prefix]_InitWithOptions (ViRsrc resourceName, ViBoolean IDQuery,
                                             ViBoolean resetDevice, ViString optionString, 
                                             ViSession *newVi);
ViStatus _VI_FUNC  @REPLACE[Prefix]_close (ViSession vi);   

    /*- Locking Functions --------------------------------------------------*/
ViStatus _VI_FUNC  @REPLACE[Prefix]_LockSession (ViSession vi, ViBoolean *callerHasLock);   
ViStatus _VI_FUNC  @REPLACE[Prefix]_UnlockSession (ViSession vi, ViBoolean *callerHasLock);

@IMPORT_FILE[ClassFuncPrototypes:0]
        /*=CHANGE:===============================================================*
           Add instrument-specific public function declarations here.                           
         *============================================================END=CHANGE=*/
    
    /*- Error Functions ----------------------------------------------------*/
ViStatus _VI_FUNC  @REPLACE[Prefix]_error_query (ViSession vi, ViInt32 *errorCode,
                                         ViChar errorMessage[]);
ViStatus _VI_FUNC  @REPLACE[Prefix]_GetErrorInfo (ViSession vi, ViStatus *primaryError, 
                                          ViStatus *secondaryError, 
                                          ViChar errorElaboration[256]);
ViStatus _VI_FUNC  @REPLACE[Prefix]_ClearErrorInfo (ViSession vi);
ViStatus _VI_FUNC  @REPLACE[Prefix]_error_message (ViSession vi, ViStatus errorCode,
                                           ViChar errorMessage[256]);
    
    /*- Utility Functions --------------------------------------------------*/
ViStatus _VI_FUNC  @REPLACE[Prefix]_reset (ViSession vi);
ViStatus _VI_FUNC  @REPLACE[Prefix]_self_test (ViSession vi, ViInt16 *selfTestResult,
                                       ViChar selfTestMessage[]);
ViStatus _VI_FUNC  @REPLACE[Prefix]_revision_query (ViSession vi, 
                                            ViChar instrumentDriverRevision[],
                                            ViChar firmwareRevision[]);
@IMPORT_FILE[IviSrcMbdIOFuncPrototypes:0]

    /*- Set, Get, and Check Attribute Functions ----------------------------*/
ViStatus _VI_FUNC  @REPLACE[Prefix]_GetAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 *value);
ViStatus _VI_FUNC  @REPLACE[Prefix]_GetAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 *value);
ViStatus _VI_FUNC  @REPLACE[Prefix]_GetAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 bufSize, ViChar value[]); 
ViStatus _VI_FUNC  @REPLACE[Prefix]_GetAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession *value);
ViStatus _VI_FUNC  @REPLACE[Prefix]_GetAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean *value);

ViStatus _VI_FUNC  @REPLACE[Prefix]_SetAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 value);
ViStatus _VI_FUNC  @REPLACE[Prefix]_SetAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 value);
ViStatus _VI_FUNC  @REPLACE[Prefix]_SetAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViConstString value); 
ViStatus _VI_FUNC  @REPLACE[Prefix]_SetAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession value);
ViStatus _VI_FUNC  @REPLACE[Prefix]_SetAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean value);

ViStatus _VI_FUNC  @REPLACE[Prefix]_CheckAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 value);
ViStatus _VI_FUNC  @REPLACE[Prefix]_CheckAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 value);
ViStatus _VI_FUNC  @REPLACE[Prefix]_CheckAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViConstString value); 
ViStatus _VI_FUNC  @REPLACE[Prefix]_CheckAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession value);
ViStatus _VI_FUNC  @REPLACE[Prefix]_CheckAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean value);

    /*********************************************************
        Functions reserved for class driver use only.
        End-users should not call these functions.  
     *********************************************************/
ViStatus _VI_FUNC  @REPLACE[Prefix]_IviInit (ViRsrc resourceName, ViBoolean IDQuery, 
                                     ViBoolean reset, ViSession vi);
ViStatus _VI_FUNC  @REPLACE[Prefix]_IviClose (ViSession vi);   

/****************************************************************************
 *------------------------ Error And Completion Codes ----------------------*
 ****************************************************************************/
@IMPORT_FILE[ClassErrorCodes:0]
    /*=CHANGE:==============================================================*
        Add instrument-specific error codes here starting at
        IVI_SPECIFIC_ERROR_BASE.  Example:

#define @REPLACE[MacroPrefix]_ERROR_NAME  (IVI_SPECIFIC_ERROR_BASE + 1)
     *===========================================================END=CHANGE=*/

/**************************************************************************** 
 *---------------------------- End Include File ----------------------------* 
 ****************************************************************************/
#if defined(__cplusplus) || defined(__cplusplus__)
}
#endif
#endif /* __@REPLACE[MacroPrefix]_HEADER */




