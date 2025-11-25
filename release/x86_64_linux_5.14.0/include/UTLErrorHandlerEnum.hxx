#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Error severities and codes */

// WHEN ADDING A NEW ENTRY BELOW, A NEW VALUE SHOULD BE USED TO ENSURE
// COMPATIBILITY WITH CUSTOMER DRIVERS AND PROGRAMS. FOR EACH NEW ENTRY, AN
// EQUIVALENT ENTRY WITH THE SAME VALUE MUST BE ADDED TO THE ENUMERATION OF
// SEVERITIES FOR THE USER.

/// This enum lists the possible error severities.
enum UTL_ERR_SEVERITY
{
   /** Invalid severity. Used for reserved or undefined error codes.
       It's handled like the critical severity. */
   UTL_ERR_INVALID = 0,

   /// An advisory. No dialog. No focus. No program termination.
   UTL_ERR_ADVISORY = 1,

   /// A warning in focus. No dialog. No program termination.
   UTL_ERR_WARNING = 2,

   /** A recoverable fault (e.g. parameter check fault) in focus. No
       dialog. Terminate program with soft reset. */
   UTL_ERR_CRITICAL = 3,

   /// A system fault. Confirmation dialog. Terminates program with hard reset.
   UTL_ERR_FATAL = 4,

   /// A yes/no/reset dialog. Reset will terminate the program with a soft reset.
   UTL_ERR_DIALOG_YES_NO = 5,

   /// A OK dialog
   UTL_ERR_DIALOG_OK = 6
};

// WHEN ADDING A NEW ENTRY BELOW, A NEW VALUE SHOULD BE USED TO ENSURE
// COMPATIBILITY WITH CUSTOMER DRIVERS AND PROGRAMS. FOR EACH NEW ENTRY, AN
// EQUIVALENT ENTRY WITH THE SAME VALUE MUST BE ADDED TO THE ENUMERATION OF
// ERROR CODES FOR THE USER.

/// This enum lists the possible error codes (categories). 
/** Each error code assumes a severity level (see UTL_ERR_SEVERITY). 
    That relationship is defined internally. */
enum UTL_ERR_CODE
{
   /** Error handling failure - fatal. An error has occurred during error
       handling. */
   UTL_ERR_RECURSIVE_ERROR_HANDLER = 0,

   /** Internal error - fatal. An internal error has been detected by system
       software. */
   UTL_ERR_INTERNAL = 1,

   /// Generic advisory. Can be used to pass a generic advisory message.
   UTL_ERR_GENERIC_ADVISORY = 2,

   /// Generic warning. Can be used to pass a generic warning message.
   UTL_ERR_GENERIC_WARNING = 3,

   /** Generic critical error. Can be used to report a generic critical error and
       terminate the user program. */
   UTL_ERR_GENERIC_CRITICAL = 4,

/// @cond ENVISION
   // This has a warning type of severity in enVision and a critical severity in
   // Unison. It is intended for errors originating from Steptech legacy drivers
   // and infrastructure.
   UTL_ERR_XLEGACY_CRITICAL = 5,
/// @endcond

   /// Generic yes/no dialog.
   UTL_ERR_GENERIC_YES_NO_DIALOG = 6,

   /** Invalid pin - critical. An invalid pin has been passed to a driver, BIF,
       or object access statement. The statement does not support this type of
       pin. */
   UTL_ERR_INVALID_PIN = 7,

   /** Invalid site - critical. Attempt to operate on a driver, BIF, object, or a
       structured variable with an invalid site. */
   UTL_ERR_INVALID_SITE = 8,

   /** Invalid parameter - critical. The user has passed a value to a driver,
       BIF, or object access statement which is not supported. */
   UTL_ERR_INVALID_PARAMETER = 9,

   /// Invalid object - critical. A method was called on an invalid object.
   UTL_ERR_INVALID_OBJECT = 10,

   /** Called out of context - critical. A driver, BIF, or object access
       statement was called out of context. */
   UTL_ERR_INVALID_CONTEXT = 11,

   /** Name already in use - critical. Attempt to create a new object with a name
        that is already in use or reserved. */
   UTL_ERR_INVALID_NAME = 12,

   /** Invalid setup - critical. For example, no valid DCTest setup has been
       found in the current context. */
   UTL_ERR_INVALID_SETUP = 13,

   /** Parameter out of range - critical. The user has passed a value that is out
       of range for the given instrument, object or BIF. */
   UTL_ERR_PARAMETER_OUT_OF_RANGE = 14,

   /// Object not found - critical. Attempt to Get an object that was not found.
   UTL_ERR_OBJECT_NOT_FOUND = 15,

   /** Object does not match specified type - critical. Attempt to Get an object
       by name using an object of a different type. */
   UTL_ERR_TYPE_MISMATCH = 16,

   /** Change of type - critical. Attempt to change type or configuration of a
       variable with protected type or configuration. */
   UTL_ERR_TYPE_CHANGE = 17,

   /** Attempt to delete a protected object - critical. Attempt to delete an
       object. */
   UTL_ERR_DELETE_NOT_ALLOWED = 18,
   
   /** Change of protected object - critical. Attempt to change an object that is
       owned by enVision. */
   UTL_ERR_CHANGE_NOT_ALLOWED = 19,

   /** Resource unavailable - critical. For example, DCTest or CPMU methods
       requiring a CPMU resource cannot be executed, because the resource is
       unavailable or allocated at the Adapter Board. */
   UTL_ERR_RESOURCE_UNAVAILABLE = 20,

   /** Insufficient data - critical. An attempt is made to read or write
       insufficient data. */
   UTL_ERR_INSUFFICIENT_DATA = 21,

   /** Insufficient critical memory - critical. An attempt is made to allocate
       memory, but there is not enough available. This applies to non-fatal
       memories such as instrument memory. */
   UTL_ERR_INSUFFICIENT_CRITICAL_MEMORY = 22,

   /** Insufficient fatal memory - fatal. An attempt is made to allocate memory,
       but there is not enough available. This applies to fatal memories such as
       workstation memory. */
   UTL_ERR_INSUFFICIENT_FATAL_MEMORY = 23,

   /// Generic OK dialog.
   UTL_ERR_GENERIC_OK_DIALOG = 24
};

// WHEN ADDING A NEW ENTRY BELOW, A NEW VALUE SHOULD BE USED TO ENSURE
// COMPATIBILITY WITH CUSTOMER DRIVERS AND PROGRAMS. FOR EACH NEW ENTRY, AN
// EQUIVALENT ENTRY WITH THE SAME VALUE MUST BE ADDED TO THE ENUMERATION OF
// ERROR CODES FOR THE USER.

/// This enum lists the possible dialog answers.
enum UTL_ERR_DIALOG_ANSWER
{
   // To preserve compatibility with legacy tr_error_handler THE NEXT VALUE MUST REMAIN 0

   /// The dialog has been answered with No or No-to-all.
   UTL_ERR_DIALOG_ANSWER_NO = 0,

   // To preserve compatibility with legacy tr_error_handler THE NEXT VALUE MUST REMAIN 1

   /// The dialog has been answered with Yes or Yes-to-all.
   UTL_ERR_DIALOG_ANSWER_YES = 1,

   /// The dialog has been answerd with Reset.
   UTL_ERR_DIALOG_ANSWER_RESET = 2,

   /// Invalid answer - no dialog has occurred.
   UTL_ERR_DIALOG_ANSWER_INVALID = 3
};

/// @cond INTERNAL

// This enum controls the operation of the UTL_ProcessErrorLog routine.
enum UTL_ERR_PROCESS_CONTEXT
{
   // Indicates that the error log entries from the current context will be
   // processed by the corresponding error handler only and no output to the
   // user will be generated at this point.
   UTL_ERR_PROCESS_CONTEXT_CURRENT,

   // Indicates that the error log entries will be processed by the program
   // level error handler and user output will be generated. 
   UTL_ERR_PROCESS_CONTEXT_GLOBAL,

   // Indicates that the error log entries from all contexts will be processed
   // by the corresponding handlers and the program level handler, and user
   // output will be generated. 
   UTL_ERR_PROCESS_CONTEXT_ALL,

   // Indicates that the error log will be processed without calling any error
   // handlers and user output will be generated. This is to be used with fatal
   // errors. 
   UTL_ERR_PROCESS_CONTEXT_NONE
};

/// @endcond
//------------------------------------------------------------------------------

