/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Services for reporting errors 
    @ingroup Drivers */

#include <UnisonInclude.h>
#include <UTLErrorHandlerEnum.hxx>
#include <list>

class utl_PinSRec;			// forward reference

/// Description/value pair for passing into UTL_ReportError. 
class UTL_ErrorValueInfo 
{
   public:
      UTL_ErrorValueInfo( const char* description, const UTL::BasicVar& value );
      UTL_ErrorValueInfo( const char* description, const UTL::Object& value );
      UTL_ErrorValueInfo( const UTL_ErrorValueInfo& other );

      ~UTL_ErrorValueInfo(); 
      
      /// Assignment operator
      UTL_ErrorValueInfo& operator=( const UTL_ErrorValueInfo& the_other );
   
      /// Obtains the description   	  
      std::string GetDescription() const { return Description; }
      
      /// Obtains the value
      const UTL::BasicVar& GetValue() const { return Value; }
      const UTL::Object& GetObjectValue() const { return ObjectValue; }

   private:
      std::string Description;
      UTL::BasicVar Value;
      UTL::Object ObjectValue;
};

/// A list of description/value pairs
typedef std::list<UTL_ErrorValueInfo> UTL_ErrorValueList;

/// Reports an error including site (can be NO_SITES) and value (can be UTL_VOID) information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE    code,
                                       const char*     message,
                                       UTL::SITE       site,
                                       const UTL::BasicVar& value,
                                       const char*     internal_file_name,
                                       int             internal_line_number );

/// Reports an error including pin (can be UTL_VOID), site (can be NO_SITES), 
/// and value (can be UTL_VOID) information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE    code,
                                       const char*     message,
                                       const UTL::PinML&    pins,
                                       UTL::SITE            site,
                                       const UTL::BasicVar& value,
                                       const char*     internal_file_name,
                                       int             internal_line_number );

/// Same as previous version except the value is an Object instead of a BasicVar.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE    code,
                                       const char*     message,
                                       const UTL::PinML&    pins,
                                       UTL::SITE            site,
                                       const UTL::Object& value,
                                       const char*     internal_file_name,
                                       int             internal_line_number );

/// Reports an error including utl_PinSRec and value (can be UTL_VOID) information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// This is intended for use in drivers where an error is identified during a pin/data 
/// iteration and the utl_PinSRec structure is accessible from the pin iterator.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE       code,
                                       const char*        message,
                                       const utl_PinSRec& pin_rec,
                                       const UTL::BasicVar&    value,
                                       const char*        internal_file_name,
                                       int                internal_line_number );

/// Reports an error including hardware type and value (can be UTL_VOID) information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// This is intended for use with drivers when validating against HW types.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE    code,
                                       const char*     message,
                                       int             hardware_type,
                                       const UTL::BasicVar& value,
                                       const char*     internal_file_name,
                                       int             internal_line_number );

/// Reports an error including site (can be NO_SITES) and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// The values can be in the form of a list of description/value pairs.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       UTL::SITE                      site,
                                       const UTL_ErrorValueList& value,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including pin (can be UTL_VOID), site (can be NO_SITES),
/// and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// The values can be in the form of a list of description/value pairs.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       const UTL::PinML&              pins,
                                       UTL::SITE                      site,
                                       const UTL_ErrorValueList& values,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including pin (can be UTL_VOID), site (can be NO_SITES), 
/// value description, and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE             code,
                                       const char*               message,
                                       const UTL::PinML&              pins,
                                       UTL::SITE                      site,
                                       const char*               value1_description,
                                       const                     UTL::BasicVar& value1,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including pin (can be UTL_VOID), site (can be NO_SITES), 
/// value description, and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE             code,
                                       const char*               message,
                                       const UTL::PinML&              pins,
                                       UTL::SITE                      site,
                                       const char*               value1_description,
                                       const                     UTL::BasicVar& value1,
                                       const char*               value2_description,
                                       const                     UTL::BasicVar& value2,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including pin (can be UTL_VOID), site (can be NO_SITES), 
/// value description, and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE             code,
                                       const char*               message,
                                       const UTL::PinML&              pins,
                                       UTL::SITE                      site,
                                       const char*               value1_description,
                                       const                     UTL::BasicVar& value1,
                                       const char*               value2_description,
                                       const                     UTL::BasicVar& value2,
                                       const char*               value3_description,
                                       const                     UTL::BasicVar& value3,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including pin (can be UTL_VOID), site (can be NO_SITES), 
/// value description, and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE             code,
                                       const char*               message,
                                       const UTL::PinML&              pins,
                                       UTL::SITE                      site,
                                       const char*               value1_description,
                                       const                     UTL::BasicVar& value1,
                                       const char*               value2_description,
                                       const                     UTL::BasicVar& value2,
                                       const char*               value3_description,
                                       const                     UTL::BasicVar& value3,
                                       const char*               value4_description,
                                       const                     UTL::BasicVar& value4,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including utl_PinSRec and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// The values can be in the form of a list of description/value pairs.
/// This is intended for use in drivers where an error is identified during a pin/data 
/// iteration and the utl_PinSRec structure is accessible from the pin iterator.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       const utl_PinSRec&        pin_rec,
                                       const UTL_ErrorValueList& values,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including utl_PinSRec, value description, and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// This is intended for use in drivers where an error is identified during a pin/data 
/// iteration and the utl_PinSRec structure is accessible from the pin iterator.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE             code,
                                       const char*               message,
                                       const utl_PinSRec&        pin_rec,
                                       const char*               value1_description,
                                       const                     UTL::BasicVar& value1,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including utl_PinSRec, value description, and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// This is intended for use in drivers where an error is identified during a pin/data 
/// iteration and the utl_PinSRec structure is accessible from the pin iterator.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE             code,
                                       const char*               message,
                                       const utl_PinSRec&        pin_rec,
                                       const char*               value1_description,
                                       const                     UTL::BasicVar& value1,
                                       const char*               value2_description,
                                       const                     UTL::BasicVar& value2,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including utl_PinSRec, value description, and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// This is intended for use in drivers where an error is identified during a pin/data 
/// iteration and the utl_PinSRec structure is accessible from the pin iterator.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE             code,
                                       const char*               message,
                                       const utl_PinSRec&        pin_rec,
                                       const char*               value1_description,
                                       const                     UTL::BasicVar& value1,
                                       const char*               value2_description,
                                       const                     UTL::BasicVar& value2,
                                       const char*               value3_description,
                                       const                     UTL::BasicVar& value3,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including utl_PinSRec, value description, and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// This is intended for use in drivers where an error is identified during a pin/data 
/// iteration and the utl_PinSRec structure is accessible from the pin iterator.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE             code,
                                       const char*               message,
                                       const utl_PinSRec&        pin_rec,
                                       const char*               value1_description,
                                       const                     UTL::BasicVar& value1,
                                       const char*               value2_description,
                                       const                     UTL::BasicVar& value2,
                                       const char*               value3_description,
                                       const                     UTL::BasicVar& value3,
                                       const char*               value4_description,
                                       const                     UTL::BasicVar& value4,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including hardware type and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// The values can be in the form of a list of description/value pairs.
/// This is intended for use with drivers when validating against HW types.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       int                       hardware_type,
                                       const UTL_ErrorValueList& values,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including hardware type, value description, and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// This is intended for use with drivers when validating against HW types.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE             code,
                                       const char*               message,
                                       int                       hardware_type,
                                       const char*               value1_description,
                                       const                     UTL::BasicVar& value1,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including hardware type, value description, and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// This is intended for use with drivers when validating against HW types.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE             code,
                                       const char*               message,
                                       int                       hardware_type,
                                       const char*               value1_description,
                                       const                     UTL::BasicVar& value1,
                                       const char*               value2_description,
                                       const                     UTL::BasicVar& value2,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including hardware type, value description, and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// This is intended for use with drivers when validating against HW types.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE              code,
                                       const char*               message,
                                       int                       hardware_type,
                                       const char*               value1_description,
                                       const                     UTL::BasicVar& value1,
                                       const char*               value2_description,
                                       const                     UTL::BasicVar& value2,
                                       const char*               value3_description,
                                       const                     UTL::BasicVar& value3,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error including hardware type, value description, and value information. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// This is intended for use with drivers when validating against HW types.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
/// A file name and a line number should be passed using the __FILE__ and __LINE__
/// macros to indicate the location of the error for debugging purposes.
 UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE             code,
                                       const char*               message,
                                       int                       hardware_type,
                                       const char*               value1_description,
                                       const                     UTL::BasicVar& value1,
                                       const char*               value2_description,
                                       const                     UTL::BasicVar& value2,
                                       const char*               value3_description,
                                       const                     UTL::BasicVar& value3,
                                       const char*               value4_description,
                                       const                     UTL::BasicVar& value4,
                                       const char*               internal_file_name,
                                       int                       internal_line_number );

/// Reports an error. 
/// Returns UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
/// The error code indicates if the execution should be suspended or not.
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE             code,
                                        const char*              message);

/// Reports a fatal error. The program execution will be suspended immediately
/// after that.
void UTL_ReportFatalError             ( const char* message );

/// Reports a critical error. 
/// Note that the execution is not guaranteed to be suspended immediately
/// in the case of critical errors, i.e. the caller should ensure he can return
/// safely. Such an example is the case where drivers are called for parameter 
/// validation purposes while the program is not running.
void UTL_ReportCriticalError          ( const char* message );

/// Reports a warning. The program execution will not be suspended.
/// Note that warnings and advisories can be reported with the various 
/// UTL_ReportError functions using a relevant code. 
/// See the UTL_ERR_CODE enumeration for more details.
void UTL_ReportWarning                ( const char* message );

/// Reports an error.
/// Intended to indicate a situation that will cause a failure in the test program.
/// Will send the message to EXTENDED VALIDATION Stream if it is enabled.
/// Otherwise will send the message to stdout. 
void UTL_ReportExtValidationError	(const char *message);

/// Reports a warning.
/// Intended to indicate a situation that might cause a failure in the test program.
/// Will send the message to EXTENDED VALIDATION Stream if it is enabled.
/// Otherwise will send the message to stdout. 
void UTL_ReportExtValidationWarning	(const char *message);
