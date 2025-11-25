// Container class for the err bifs.

#pragma once

#include "UnisonDriversCommon.h"

class UTL_ErrorLogIter;
namespace UTL
{
/** @file
@brief Defines @ref ERRAPIs "Error Handling" APIs */
/** @defgroup ERRAPIs Errors and Error Handling
@{
@ingroup BIFS
@par Overview

Errors may occur in calls to drivers, objects, and built-in
functions depending on parameters or the context. The user code (test methods,
user functions, etc.) can also report errors through the BIFs described below. 

At program run time the errors are brought to the user's
attention immediately. At data entry time when the user enters values for test
method arguments, the method's parameter check is called and the errors are
collected in a log that gets brought to the user's attention after the
parameter check execution.

The errors are characterized by a severity and an error code.
The following types of severities (enum #ERR_SEVERITY) are defined:
- Advisory - #ERR_ADVISORY displays an advisory. It's not considered a parameter
check failure at data entry time.
- Warning - #ERR_WARNING displays a warning. It's not considered a parameter
check failure at data entry time.
- Critical error - #ERR_CRITICAL terminates the program execution with a soft
reset. It's considered a parameter check failure at data entry time.
- Fatal error - #ERR_FATAL terminates the program execution with a hard reset
after a confirmation from the user. It's considered a parameter check failure
at data entry time.
- Dialog - #ERR_DIALOG_YES_NO engages the user in a yes/no dialog with an optional
program termination via soft reset. The reset option is considered a parameter
check failure at data entry time.

The error codes define some general error categories such as
"invalid parameter", "parameter out of range", etc. Each code corresponds to a
severity level and the caller is not given the opportunity to assign severity
levels at random.

The test method writer may choose to develop an error handler to
be called to process errors originating from the context of the particular test
method. A program level error handler can be installed as well. The error
handlers are called for all severity levels, except for the fatal one.

The handlers need to utilize an error log iterator to navigate
through the error log. They can modify certain aspects of the information
pertaining to the current error or delete it, post new errors (except for
dialogs), and call drivers or BIFs.

The system prevents recursive calls to error handlers by
generating a fatal error if that occurs. It also prevents calls to these
handlers from multiple threads at the same time.
*/
    /** @} end ERRAPIs */
    /** @defgroup ERR_Enums Error Support Enums
    @{
    @ingroup ERRAPIs
    */
//  ERR_CODE and ERR_SEVERITY moved to /vobs/idrivers/include/user/UnisonDriversCommon.h
    /** Error dialog answer options */
    enum ERR_DIALOG_ANSWER 
    {
	ERR_DIALOG_ANSWER_NO,      /**< The dialog has been answered with "No". */
	ERR_DIALOG_ANSWER_YES,     /**< The dialog has been answered with "Yes". */
	ERR_DIALOG_ANSWER_RESET,   /**< The dialog has been answered with "Reset" and the program will be terminated. */
	ERR_DIALOG_ANSWER_INVALID  /**< No dialog has occurred. */
    };
    typedef EnumS<ERR_DIALOG_ANSWER> ErrDialogAnswerS;
    /** @brief Error value structure */
    struct ERR_VALUE_STRUCT
    {
	StringS  Description; /**< Value Description */
	BasicVar Value;       /**< Value */
    };
//    typedef StructSL<ERR_VALUE_STRUCT> ERRValueStructSL;
    /** @} ERR_Enums */
   
    /** @brief Class for ERR.* built-in error-handling functions */
    class UTL_ERR
    {
        public:
        /** @addtogroup ERRAPIs
        @{
        @ingroup BIFS
        */
            /**
            @par Synopsis
            
            - Answer = ERR.ReportError (Code, Message, Value, Site, Pins);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ ErrCodeS<#ERR_CODE> Code }
                 @cell{ I }
                 @cell{ Error code\, of type #ERR_CODE. }
              @endrow
              @startrow
                 @cell{ StringS Message }
                 @cell{ I }
                 @cell{ Error message. }
              @endrow
              @startrow
                 @cell{ BasicVar Value }
                 @cell{ I }
                 @cell{ A value associated with the error. }
              @endrow
              @startrow
                 @cell{ BasicVar ArrayOfValue }
                 @cell{ I }
                 @cell{ An ArrayOf value associated with the error. }
              @endrow
              @startrow
                 @cell{ IntS& ArrayOfRowIndex }
                 @cell{ I }
                 @cell{ Index into the ArrayOf value associated with the error. }
              @endrow
              @startrow
                 @cell{ #SITE Site }
                 @cell{ I }
                 @cell{ A site causing the error. }
              @endrow
              @startrow
                 @cell{ PinML Pins }
                 @cell{ I }
                 @cell{ A pin or pin group causing the error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O }
                 @cell{ One of #ERR_DIALOG_ANSWER }
              @endrow
            @endtable
             
            @par Description
                      
            This statement is used to report errors. It is meant to be used in the
            user code wherever necessary - test methods, user functions, etc. In addition
            to the information provided by the caller, the system software gathers and
            saves various pieces of information about the error and the context: severity,
            program context, statement name, file name and line number. The error
            information is formatted and displayed in the designated region of the GUI tool
            that has the focus. The user may be prompted by a dialog to take an action
            based on the severity of the error.
            
            Duplicating the pin, site, and value information in the message
            is not recommended, because the system will display that information in a
            standardized way to enforce consistency.
            
            The statement provides for a single structured variable to
            be passed (which might be an object, array or a list).
            
            At program execution time the error will be brought up to the
            user immediately, unless it has been overridden by a user-defined error handler
            (see InstallErrorHandler() and the Test Interface manual). 
            If the passed value originates from test method parameters, the
            system will detect that and highlight the corresponding field in the Test Tool.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Code }
                 @cell{ An enumerated value of type #ERR_CODE identifying the error. }
              @endrow
              @startrow
                 @cell{ Message }
                 @cell{ A message explaining the cause of the error. }
              @endrow
              @startrow
                 @cell{ Value }
                 @cell{ A scalar\, a multi-site value\, an array\, or a list of values, or an Object associated with the error. #UTL_VOID can be passed if not applicable. }
              @endrow
              @startrow
                 @cell{ ArrayOfValue }
                 @cell{ An ArrayOf of values associated with the error, instead of Value. Which value to use is selected by ArrayOfRowIndex. }
              @endrow
              @startrow
                 @cell{ ArrayOfRowIndex }
                 @cell{ Index into the ArrayOfValue to the value associated with the error. }
              @endrow
              @startrow
                 @cell{ Site }
                 @cell{ A site causing the error in the case when it's site-specific. #NO_SITES can be passed if not applicable. }
              @endrow
              @startrow
                 @cell{ Pins }
                 @cell{ A pin or pin group causing the error. #UTL_VOID can be passed if not applicable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ One of #ERR_DIALOG_ANSWER, depending on the user response to the errorTool. }
              @endrow
            @endtable

            @par Errors

            - #ERR_INVALID_PIN - Indicates that an attempt is made to pass an invalid pin identifier.
            @par Examples

            @code
ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Frequency out of range", MyFreq, SITE1, MyPins);
            @endcode
            @par See also

            - ErrLogIter - The error log iterator.
            - InstallErrorHandler() - Installs an error handler.
            */
            static ErrDialogAnswerS ReportError( const ErrCodeS& Code,
                                     const StringS&  Message,
                                     const BasicVar& Value,
                                     const SITE&     Site,
                                     const PinML&    Pins );

            /** See @ref ReportError(). This signature allows the Value to be taken by index from an ArrayOf type. */
            static ErrDialogAnswerS ReportError( const ErrCodeS& Code,
                                     const StringS&  Message,
                                     const BasicVar& ArrayOfValue,
                                     const IntS& ArrayOfRowIndex,
                                     const SITE&     Site,
                                     const PinML&    Pins );

            /** See @ref ReportError(). This signature allows the Value to be an Object. */
            static ErrDialogAnswerS ReportError( const ErrCodeS& Code,
                                     const StringS&  Message,
                                     const Object&   Value,
                                     const SITE&     Site,
                                     const PinML&    Pins );

            /**
            @par Synopsis
            
            - ERR.InstallErrorHandler(Handler);
            
            @starttable
              @startrow
                 @header{ Arguments }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ void (*Handler)()  }
                 @cell{ I }
                 @cell{ A program level error handler }
              @endrow
            @endtable
             
            @par Description
                      
            This routine allows the user to install a custom program level error
            handler. This handler will be called to process the error log after all test
            method handlers and before the log is brought to the user's attention. The
            handler must use an iterator of type <i>ErrLogIter</i> to navigate through the
            error log.
                      
            The handler can call drivers, BIFs, and objects as long as that
            does not result into a recursive call to itself. If non-dialog or fatal error
            occurs in the handler context, they will be appended to the error log and the
            iterator will allow the handler to go through them.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Handler }
                 @cell{ An error handling function. }
              @endrow
            @endtable

            @par Restrictions

            An error handler cannot be called recursively. If a dialog occurs
            in the error handler context, the execution will be terminated with a fatal
            error.

            The handler will not be called for fatal errors.

            @par Errors

            None
            @par Examples

            @code
void MyErrHandler ()
{
...
}

...
// Install the handler:
ERR.InstallErrorHandler (MyErrHandler);
            @endcode
            @par See also

            - ErrLogIter - The error log iterator.
            */
           static void    InstallErrorHandler ( void (*Handler)() );

            /**
            @par Synopsis
            
            - ERR.UninstallErrorHandler();
            
            @par Description

            This routine uninstalls the program level error handler if previously installed.

            @par Errors

            None
            @par Examples

            @code
ERR.UninstallErrorHandler();
            @endcode
            @par See also

            - InstallErrorHandler() - Installs a custom error handler.
            */
            static void    UninstallErrorHandler ();
        /** @} ERRAPIs */
    };
    extern UTL_ERR ERR; /**< Instantiated class for @ref ERRAPIs "ERR.*" built-in error handling functions */

    /** @brief Iterator for ERR.* error-handling */
    class ErrLogIter
    {
        /** @defgroup ErrLogIter Error log iterator
        @{
        @ingroup ERRAPIs
        @par Overview
                
        The error log iterator is intended for use in error handlers at
        test method and program levels. It provides means for navigation through the
        error log and shows only messages that are applicable to the error handler
        context. In other words, a test method error handler will see only messages reported
        in the context of the corresponding test method and a program error handler
        will see the full error log. The error handlers will not be able to see fatal
        errors, because no error handlers are called during the processing of this type
        of errors.
        */

        public:
            /**
            @par Instantiation and initialization</h3>

            @par Synopsis
            
            - ErrLogIter();
            - ~ErrLogIter();
            
            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ErrLogIter:: ErrLogIter (); }
                 @cell{ Instantiates an error log iterator. }
              @endrow
            @endtable
            */
            ErrLogIter();
            ~ErrLogIter();

            /**
            @par Synopsis
            
            - myErrIter.Start()
            
            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ void ErrLogIter::Start (); }
                 @cell{ Sets the iterator to the start position. }
              @endrow
            @endtable
            */
            void Start();
            /**
            @par Synopsis
            
            - Done = myErrIter.End()
            
            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ boolean ErrLogIter::End () const; }
                 @cell{ Returns <i>true</i> if the iterator has reached the end position. }
              @endrow
            @endtable
            */
            bool End() const;

            /**
            @par Synopsis
            
            - myErrIter.Delete()

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ void ErrLogIter::Delete (); }
                 @startcell 
                    Deletes the current error from the error log. Any attempt to delete a dialog or a critical 
                    error will be ignored. This method will leave the iterator pointing to the next entry in the log. 
                 @endcell
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to delete a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            void Delete();
            /**
            @par Synopsis
            
            - myErrIter.InsertError(Code, Message, Value, Site, Pins)

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @startcell 
                    void ErrLogIter::InsertError (Code, Message, Value, Site, Pins); 
                 @endcell
                 @startcell 
                    This method is for inserting a new error right before the current error pointed 
                    by the iterator. The error will be just posted 
                    to the log and no processing will be done at this point. 
                 @endcell
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to insert an error before an invalid iterator or that an attempt is made to
            insert a dialog or a fatal error.
            */
            void InsertError( const ErrCodeS& Code,
                              const StringS&  Message,
                              const BasicVar& Value,
                              const SITE&     Site,
                              const PinML&    Pins );
//             void InsertError( const ErrCodeS& Code,
//                               const StringS&  Message,
//                               const ERRValueStructSL& Value,
//                               const SITE&     Site,
//                               const PinML&    Pins );

            /**
            @par Synopsis

            - ErrTime = myErrIter.GetTime()
            
            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ time_t ErrLogIter::GetTime () const; }
                 @cell{ Returns the timestamp of the current error. }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            time_t           GetTime() const;
            /**
            @par Synopsis

            - ObjContext = myErrIter.GetProgramContext()
            
            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ObjectSL ErrLogIter::GetProgramContext () const; }
                 @startcell 
                    Returns the program context of the current error. It is a list of objects representing 
                    the traversal from a flow down to a test method. 
                 @endcell
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            ObjectSL         GetProgramContext() const;
            /**
            @par Synopsis

            - ErrStatement = myErrIter.GetStatementName()
            
            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ StringS ErrLogIter::GetStatementName () const; }
                 @cell{ Returns the statement name (from the user's perspective) associated with the current error. May be empty if unknown. }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            StringS          GetStatementName() const;
            /**
            @par Synopsis
            
            - ErrFile = myErrIter.GetFileName()

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ StringS ErrLogIter::GetFileName () const; }
                 @cell{ Returns the name of the file (from the user's perspective) associated with the current error. May be empty if unknown. }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            StringS          GetFileName() const;
            /**
            @par Synopsis
            
            - ErrLine = myErrIter.GetLineNumber()

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ IntS ErrLogIter::GetLineNumber () const; }
                 @cell{ Returns the number of the line in the file associated with the current error. May be -1 if unknown. }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            IntS             GetLineNumber() const;
            /**
            @par Synopsis
            
            - Severity = myErrIter.GetSeverity()

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ErrSeverityS ErrLogIter::GetSeverity () const; }
                 @cell{ Returns the severity associated with the current error. See the description of the enumeration. }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            ErrSeverityS     GetSeverity() const;
            /**
            @par Synopsis
            
            - ErrorCode = myErrIter.GetCode()

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ErrCodeS ErrLogIter::GetCode () const; }
                 @cell{ Returns the code associated with the current error. See the description of the enumeration. }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            ErrCodeS         GetCode() const;
            /**
            @par Synopsis
            
            - ErrMsg = myErrIter.GetMessage()

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ StringS ErrLogIter::GetMessage () const; }
                 @cell{ Returns the message associated with the current error. }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            StringS          GetMessage() const;
            /**
            @par Synopsis
            
            - ErrPins = myErrIter.GetPins()

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ PinML ErrLogIter::GetPins () const; }
                 @cell{ Returns the pins associated with the current error. May be equal to #UTL_VOID if not specified. }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            PinML            GetPins() const;
            /**
            @par Synopsis
            
            - ErrSite = myErrIter.GetSite()

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ SITE ErrLogIter::GetSite () const; }
                 @cell{ Returns the site associated with the current error. May be equal to #NO_SITES if not specified. }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            SITE             GetSite() const;
            #ifdef GetValues_Uncommented 
            /**
            @par Synopsis
            
            - ErrValues = myErrIter.GetValues()

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ void ErrLogIter::GetValues (ERR_VALUE_STRUCT&amp; values) const; }
                 @cell{ Returns a structure containing an array of values associated with the current error and their descriptions. The array length may be zero if no such values have been specified. The array may include non-compliances and constraints. See the structure description for details. }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            #endif
//            ERRValueStructSL GetValues() const;

            /**
            @par Synopsis
            
            - myErrIter.SetCode(code)

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ void ErrLogIter::SetCode (ErrCodeS code); }
                 @cell{ Changes the code associated with the current error. It updates the severity accordingly. See the description of the enumeration. The following actions are not legal and will be ignored:          Change a dialog or a critical error to another type of severity.          Promote an advisory or warning to dialog or fatal.  }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            void SetCode( ErrCodeS code );
            /**
            @par Synopsis
            
            - myErrIter.SetSeverity(severity)

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ void ErrLogIter::SetSeverity (ErrSeverityS severity); }
                 @cell{ Changes the severity associated with the current error. See the description of the enumeration. The following actions are not legal and will be ignored:          Change a dialog or a critical error to another type of severity.          Promote an advisory or warning to dialog or fatal.  }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            void SetSeverity( ErrSeverityS severity );
            /**
            @par Synopsis
            
            - myErrIter.SetMessage(message )

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ void ErrLogIter::SetMessage (const StringS&amp; message); }
                 @cell{ Changes the message associated with the current error. }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            void SetMessage( const StringS& message );
            /**
            @par Synopsis
            
            - myErrIter.SetPins(pins)

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ void ErrLogIter::SetPins (const PinML&amp; pins); }
                 @cell{ Changes the pins associated with the current error.  }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            void SetPins( const PinML& pins );
            /**
            @par Synopsis
            
            - myErrIter.SetSite(site)

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ void ErrLogIter::SetSite (SITE site); }
                 @cell{ Changes the site associated with the current error.  }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
            void SetSite( SITE site );
            #ifdef SetValues_Uncommented
            /**
            @par Synopsis
            
            - myErrIter.SetValues(values)

            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ void ErrLogIter::SetValues (const ERR_VALUE_STRUCT&amp; values); }
                 @cell{ Changes the values associated with the current error. See the structure description for details. }
              @endrow
            @endtable
            @par Errors

            - #ERR_RECURSIVE_ERROR_HANDLER - Indicates that an attempt is made
            to access a record beyond the end of the log and an error handling recursion
            has occurred.
            */
#endif
//            void SetValues( const ERRValueStructSL& values );
            /**
            @anchor ErrLogIterInc 
            @par ErrLogIter Increment and Decrement
            
            @starttable
              @startrow
                 @header{ Synopsis }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ operator++ ();   }
                 @cell{ Pre-increment. }
              @endrow
              @startrow
                 @cell{ operator++(int); }
                 @cell{ Post-increment. }
              @endrow
              @startrow
                 @cell{ operator-- (); }
                 @cell{ Pre-decrement. }
              @endrow
              @startrow
                 @cell{ operator-- (int); }
                 @cell{ Post-decrement. }
              @endrow
            @endtable
            @par Examples

            @code
void MyProgramErrorHandler()
{
   ErrLogIter eiter;
   for (eiter.Start(); !eiter.End(); eiter++)
      // Demote the severity of the parameter-out-of-range errors.
      // This will prevent the program termination upon such errors.
      if (eiter.GetCode() == ERR_PARAMETER_OUT_OF_RANGE)
         eiter.SetSeverity(ERR_WARNING);
} 
            @endcode
            */
            ErrLogIter& operator++();
	    /** See @ref ErrLogIterInc */
	    ErrLogIter& operator++( int );
	    /** See @ref ErrLogIterInc */
            ErrLogIter& operator--();
	    /** See @ref ErrLogIterInc */
            ErrLogIter& operator--( int );

        private:
            UTL_ErrorLogIter* i_ptr;
        /** @} end ErrorLogIter */
    };
}

