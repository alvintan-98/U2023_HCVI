////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      UTLErrorHandlerSA.hxx
// Created:     Jul 30, 2007
//
// Description: This is a standalone version.  Using only standalone component.
//    The error handler should be used by calling a global function
//    UTL_ReportError to report error and UTL_ProcessErrorLog to process and
//    print error.  The error is automatically processed when it's a fatal or
//    dialog at data entry time.  Other error is stored into the log until asked
//    to process.  However, at run time, the error is automatically processed
//    every time it's reported.
//    Function API is declared here at the bottom of this file and also in
//    UTLErrorHandler.hxx.
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2007/07/30       Initial implementation by juliet
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/UTLErrorHandlerSA.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(UTLERRORHANDLERSA_HXX)
#define UTLERRORHANDLERSA_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <iostream>
#include <fstream>
#include <time.h>
#include <list>
#include <pthread.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

//#include <mtplib/ev_iostream.hxx>

#include <statement_id.h>
#include <UTLErrorHandlerEnum.hxx>

// CONSTANT DECLARATION ********************************************************

static const int UTL_ERR_BUFFER_LENGTH = 2048;

// CLASS DECLARATION ***********************************************************
// This class stores the error information. Some of it is fed from outside
// (fault information), the rest is automatically figured out (context
// information.
class UTL_ErrorInfoBase
{
   public:
      // Creates an error record for messages originating form
      // tr_error_handler. Calls the RetrieveContext method to fill in the
      // remaining fields. In enVision the specified file name and line number
      // are used both as the user’s and internal file and line since enVision
      // cannot differentiate between these categories. In Unison the specified
      // file name and line number are saved in the corresponding internal
      // fields and the user’s file and line are figured out automatically if
      // in a user context. Otherwise they will be left unspecified.
      UTL_ErrorInfoBase( UTL_ERR_CODE code,
                         const char*  message,
                         statement_id statement,
                         const char*  file_name,
                         int          line_number );
      UTL_ErrorInfoBase( UTL_ERR_CODE code,
                         const char*  message,
                         const char*  statement,
                         const char*  file_name,
                         int          line_number );

      // Creates an error record for messages originating the Steptech
      // infrastructure. Calls the RetrieveContext method to fill in the
      // remaining fields.
      UTL_ErrorInfoBase( UTL_ERR_CODE code, const char* message );

      UTL_ErrorInfoBase();
      UTL_ErrorInfoBase( const UTL_ErrorInfoBase& err );
      UTL_ErrorInfoBase& operator=( const UTL_ErrorInfoBase& err );

      virtual ~UTL_ErrorInfoBase();

      // Returns the time when the error was acklnowledged by the system.
      time_t GetTime() const { return Time; }
      const time_t* GetTimePtr() const { return &Time; }
     
      // Returns the name of the host computer.
      const char* GetHostName() const { return HostName.c_str(); }
      // Returns the name of the build.
      const char* GetBuildName() const { return BuildName.c_str(); }
      // Returns the name of the user.
      const char* GetUserName() const { return UserName.c_str(); }
      // Returns the name of the process.
      const char* GetProcessName() const { return ProcessName.c_str(); }

      const char* GetProgramContext() const { return ProgramContext.c_str(); }

      // Returns the name of the statement in the user domain that caused the
      // error. An empty string if unknown.
      const char* GetStatementName() const { return StatementName.c_str(); }
      
      // Returns the name of the file in the user domain that caused the
      // error. An empty string if unknown. 
      const char* GetFileName() const { return FileName.c_str(); }
      
      // Returns the name of the Application Library in the user domain that caused the
      // error. An empty string if unknown.
      const char* GetApplicationLibraryName() const { return ApplicationLibraryName.c_str(); }

      // Returns the number of the line in the file from the user domain that
      // caused the error. -1 if unknown. 
      int GetLineNumber() const { return LineNumber; }

      // Returns the name of the driver or system file that reported the
      // error. An empty string if unknown. 
      const char* GetInternalFileName() const {return InternalFileName.c_str();}

      // Returns the number of the line in the internal file that caused the
      // error. -1 if unknown. 
      int GetInternalLineNumber() const { return InternalLineNumber; }

      // Returns the error severity. UTL_ERR_INVALID if unknown.
      UTL_ERR_SEVERITY GetSeverity() const { return Severity; }

      // Returns the error code (category).
      UTL_ERR_CODE GetCode() const { return Code; }

      // Returns the error message.
      const char* GetMessage() const { return Message.c_str(); }

      // Returns the answer to the dialog if applicable. It’s valid only for
      // messages with the UTL_ERR_DIALOG_YES_NO type of severity. 
      UTL_ERR_DIALOG_ANSWER GetDialogAnswer() const { return DialogAnswer; }

      // Modifies the error code (category). It will update the severity
      // accordingly. The code of a fatal error or a dialog cannot be
      // changed. The severity of an advisory, warning, or critical error cannot
      // be promoted to a dialog or fatal. Such attempts will be ignored.
      void SetCode( UTL_ERR_CODE code );

      // Modifies the error severity. The severity of a fatal error or a dialog
      // cannot be changed. The severity of an advisory, warning, or critical
      // error cannot be promoted to a dialog or fatal. Such attempts will be
      // ignored.
      void SetSeverity( UTL_ERR_SEVERITY severity );

      void SetMessage( const char* message ); // Modifies the error message.

      // Modifies the dialog answer.
      void SetDialogAnswer( UTL_ERR_DIALOG_ANSWER answer );

      // Produces a multi-line message for display purposes.
      const char* GetDisplayMessage() const;

      // Produces a multi-line message for display purposes.
      virtual std::string GetDisplayMessageString() const;

      // Produces a multi-line message for logging into a file.
      virtual std::string GetLogMessageString( bool unittest = false ) const;

      // Produces a multi-line message for Extended Validaton.
      virtual std::string GetExtValidationMessageString( bool unittest = true ) const;

      // no context here, so no test method either.  Do nothing here.
      virtual void ExecuteTestMethodErrorHandler() {};

      // Specifically check whether there's a test object in the context.
      virtual bool HasTestMethodContext() const { return false; }

      // Return true if it's not the base class.  Here return false
      virtual bool HasContext() const { return false; }

      // this check the error context against the iterator context.  return true
      // if the error context is a superset of the iterator context.  Since
      // there's no context in the base class, always return false here.
      virtual bool ContainContext() const { return false; }

      static UTL_ERR_SEVERITY ObtainSeverity( UTL_ERR_CODE  the_code );
      const char* SeverityName( UTL_ERR_SEVERITY the_severity ) const;
      const char* DialogAnswerName( UTL_ERR_DIALOG_ANSWER the_answer ) const;

      static const char* STR_PIN;
      static const char* STR_SITE;
      static const char* STR_RESOURCE;
      static const char* STR_HARDWARE;
      static const char* STR_VALUE;
      static const char* STR_HOST;
      static const char* STR_USER;
      static const char* STR_BUILD;
      static const char* STR_PROCESS;
      static const char* STR_FILE;
      static const char* STR_APPLIB;
      static const char* STR_INTFILE;
      static const char* STR_LINE;
      static const char* STR_DIALOG;
      static const char* STR_ANSWER;
      static const char* STR_STMNT;
      static const char* COMMA_SPACE;
      static const char* COLON_SPACE;
      static const char* NEW_LINE;

   protected:
      UTL_ErrorInfoBase( UTL_ERR_CODE code,
                         const char*  message,
                         const char*  internal_file_name,
                         int          internal_line_number );

      std::string GetDisplayMessageLine() const;
      std::string GetDisplayFileLine() const;

      std::string GetLogSystemLine( const char* ) const;
      std::string GetLogMessageLine( const char* ) const;
      std::string GetLogDialogAnswerLine( const char* ) const;
      std::string GetLogFileLine( const char* ) const;
      std::string StripMessageFromNewLineBeginNEnd() const;

      // Queries the system to retrieve the context and updates all fields
      // that can be figured out automatically.
      void RetrieveContext();
      void SetProcessName();
      void SetFileLineContext();
      virtual void SetProgramContext();

   private:
      time_t Time; // The time when the error was acklnowledged by the system.
      std::string HostName;       // The name of the host computer.
      std::string BuildName;      // The name of the build.
      std::string UserName;       // The name of the user.
      std::string ProcessName;   // The name of the process.

      std::string ProgramContext; // In enVision, the program context will be
                                  // processed and saved as a string.

      // The name of the statement in the user domain that caused the error. An
      // empty string if unknown. For instance, if the error occurred inside the
      // VI.ForceV API, this string would contain "UTL_VI::ForceV". Note that
      // there may be another routine further in the call chain, but the closest
      // one from the user domain must be reported.
      std::string StatementName;

      // The name of the file in the user domain that caused the error. An empty
      // string if unknown. For instance, if the error occurred inside the
      // UTL_VI::ForceV API, this would be the name of the file that called that
      // routine.
      std::string FileName;

      // The number of the line in the file from the user domain that caused the
      // error. For instance, if the error occurred inside the UTL_VI::ForceV
      // API, this would be the number of the line in the file, which called
      // that routine. -1 if unknown.
      int LineNumber;

      // The name of the application library if a file & line number within user code
      // was located.
      std::string ApplicationLibraryName;

      // The name of the driver or system file that reported the error. An empty
      // string if unknown. 
      std::string InternalFileName;

      // The number of the line in the internal file that caused the error. -1
      // if unknown.
      int InternalLineNumber;

      // The error severity. UTL_ERR_INVALID if unknown.
      UTL_ERR_SEVERITY Severity;

      UTL_ERR_CODE     Code;    // The error code (category).

      std::string      Message; // The error message.

      // The answer to the dialog if applicable. It’s valid only for
      // messages with the UTL_ERR_DIALOG_YES_NO type of severity.
      UTL_ERR_DIALOG_ANSWER DialogAnswer;
};


//------------------------------------------------------------------------------
// This class maintains a list of errors. It takes care of the deallocation
// of the error records before deletion.  This is not intended to be use by any
// one.
// THE USER SHOULD USE THE GLOBAL FUNCTION BELOW TO REPORT AND PROCESS ERROR. 
// i.e. UTL_ReportError() and UTL_ProceesErrorLog()
class UTL_ErrorLog
{
   public:
      static UTL_ErrorLog* instance();

      static const char* UTL_ERR_LOG_FILENAME;

      UTL_ErrorLog(); // Instantiates the log with an empty list.

      // Adds a new error to the back of the list.
      bool AddError( UTL_ErrorInfoBase* error );

      // Inserts a new error before the specified index. The index is
      // zero-based. This call will be ignored if the index is invalid.
      void InsertError( int index, UTL_ErrorInfoBase* error );

      // Defines an error message header to be displayed and logged into the
      // file before the next error is processed. Note that this is not a
      // persistent message, i.e. once displayed, it will need to be set again
      // in order to be displayed again.
      void SetHeader( const char* header );

      int GetErrorNum(); // Returns the number of errors in the list.

      // Returns an pointer to an error record by index. The index is
      // zero-based. NULL will be returned if the index is invalid.
      UTL_ErrorInfoBase* GetError( int index ) const;

      // Deletes the error at the given zero-based index. It will be ignored if
      // the index is invalid. The error record will be deleted first.
      void DeleteError( int index );

      void Clear(); // Deletes all error records and removes them from the list

      bool IsRecursiveTooDeep() const; // greater than 2 is too deep

      UTL_ERR_CODE RecursiveDialogToFatal( UTL_ERR_CODE code );
      void IncrementRecursive() { ++ErrorRecursion; }
      void DecrementRecursive() { --ErrorRecursion; }

      // Use by UTL_ReportError to add error to the log and to process error if
      // needed
      UTL_ERR_DIALOG_ANSWER ProcessFromReportError( UTL_ErrorInfoBase* err );
      // Use to process error by both the above function and UTL_ProcessErrorLog
      UTL_ERR_DIALOG_ANSWER ProcessErrorLog( UTL_ERR_PROCESS_CONTEXT context );
     
    void ProcessExtendedValidation();

      bool IsInsideErrorHandler() const { return ErrorHandlerFlag; }

      // Use by UTL_SetErrorLogFile to be <name>.err.  If name has .???, the
      // .??? is removed before appending .err  This is uses by UnitTest to set
      // individual error log file for normal and learn mode.
      void SetFileName( const char* name );
      void ResetFileName();

      std::string GetFileName();
      std::string GetHeader() const { return Header; }

      signed int GetUnitTestLogPosition() const { return UnitTestLogPosition; }
      void SetUnitTestLogPosition( signed int pos ) { UnitTestLogPosition = pos; }
      bool IsUnitTestLearnMode() const { return UnitTestLearnMode; }

      int GetUnitTestErrorNum() const { return UnitTestErrorNum; }

      void SuppressErrorDisplay(bool set)  { SuppressError = set; }
      bool GetSuppressErrorDisplay() const { return SuppressError; }
      bool GetSuppressUTError() const      { return SuppressUTError; }
      void SetInternalError(bool set)      { InternalError = set; }
      bool GetInternalError() const        { return InternalError; }
      bool IsErrorSuppressed()
            { if (SuppressError) InternalError = true; return SuppressError; }
      void SetUnitTestDetails(const char *TestName, const char *SuiteName, const char *SourceName, int LineNumber)
        {
	  UnitTestName = TestName;
	  UnitTestSuite = SuiteName;
	  UnitTestSource = SourceName;
	  UnitTestLine = LineNumber;
	}

      void SetUnitTestDetails(const std::string &TestName, const std::string &SuiteName, const std::string &SourceName, int LineNumber)
        {
	  UnitTestName = TestName;
	  UnitTestSuite = SuiteName;
	  UnitTestSource = SourceName;
	  UnitTestLine = LineNumber;
	}

      void PrintUnitTestDetails(void)
        {
	  if (SuppressUTError)
	    return;
	  std::cout << "Exception mismatch in test \"" << UnitTestName <<
	    "\", suite \"" << UnitTestSuite << "\", source file \"" << UnitTestSource <<
	    "\", line " << UnitTestLine << "." << std::endl;
        }
      UTL_ErrorLog* PushLog(void);
      UTL_ErrorLog* PopLog(void);
      void IncUnitTestErrorNum(void) { ++UnitTestErrorNum; }
      // SPR128436. REP - Add methods to maintain flag for testing advisories in unit test exception handling
      void SetUnitTestCheckAdvisory(bool chkState) { UnitTestCheckAdvisory = chkState; }; // SPR128436
      bool GetUnitTestCheckAdvisory(void) { return UnitTestCheckAdvisory; }; // SPR128436

   private:
      // Disable these 3 routines
      UTL_ErrorLog( const UTL_ErrorLog& err );
      UTL_ErrorLog& operator=( const UTL_ErrorLog& err );
      ~UTL_ErrorLog();
      
      void ResetRecursive() { ErrorRecursion = 0; }
      int  GetRecursive() const { return ErrorRecursion; }

      // Display the error log to standard out, append the error log into the
      // file given, and return both the dialog answer and the severity of the
      // last error in the log.  For StandAlone, the NULL file defaulted to
      // errlog.txt in local directory.
      // For Unit Test Learn Mode, the error will display to standard out,
      // append to the local error log (the name of the file is the <Unit test
      // name>.err in the current directory.
      UTL_ERR_DIALOG_ANSWER DisplayNSaveLogStdout( UTL_ERR_SEVERITY& the_severity );

      // Display the error log to error tool if it's up otherwise to standard
      // out, append the error log into the file given, and return both the
      // dialog answer and the severity of the last error in the log.  For
      // StandAlone, the NULL file defaulted to errlog.txt in local directory.
      UTL_ERR_DIALOG_ANSWER DisplayNSaveLog( UTL_ERR_SEVERITY& the_severity );

      int GetOperationMode();

      // without checking whether the limit on number of errors in the log has
      // been reached, just added.
      void ForceAddError( UTL_ErrorInfoBase* error );

      std::list<UTL_ErrorInfoBase*> ErrorList;        // The error list.
      std::string                   Header;           // Message header
      int                           ErrorRecursion;   // Processing & Recursion flag
      bool                          ErrorHandlerFlag; // Handler Processing Flag
      std::string                   Filename;         // Error Log Filename
      int                           OperationMode;    // 1 production or 2 engineer
      bool                          UnitTestLearnMode;
      bool                          UnitTestCheckAdvisory; // When set, check advisory messages as well in unit tests
      signed int                          UnitTestLogPosition;
      int                           UnitTestErrorNum; // number of errors not match
      
      bool                          SuppressError;
      bool                          InternalError;

      std::string                   UnitTestName;
      std::string                   UnitTestSuite;
      std::string                   UnitTestSource;
      int                           UnitTestLine;
      static UTL_ErrorLog* my_unique_log;  // a singleton per process
      static UTL_ErrorLog* push_log;
      bool                          SuppressUTError;

      friend class TestErrorRecursion; // for unit test in UTL_ReportErrorTest.cpp
};

//------------------------------------------------------------------------------
class UTL_ErrorTrace
{
   public:
      UTL_ErrorTrace( const char* routine_name, bool flag = true );
      ~UTL_ErrorTrace();
   private:
      // not supported
      UTL_ErrorTrace();
      UTL_ErrorTrace& operator=( const UTL_ErrorTrace& error_trace );

      bool Flag;
};

//------------------------------------------------------------------------------
class UTL_ErrorRecursion
{
 public:
    UTL_ErrorRecursion(UTL_ErrorLog *log);
    ~UTL_ErrorRecursion();

 private:
    // disallow implicit methods
    UTL_ErrorRecursion(const UTL_ErrorRecursion &other);
    UTL_ErrorRecursion &operator=(const UTL_ErrorRecursion &other);

    UTL_ErrorLog *Log;
};

// FUNCTION & PROCEDURE DECLARATION ********************************************
// This routine installs a program error handler
void UTL_InstallErrorHandler( void (*handler)() );

// This routine uninstalls the program error handler
// all - If true, uninstalls all error handlers. Customer created and internal to Unison
// all - if false, uninstalls most recent added error handler.
void UTL_UninstallErrorHandler(bool all = false);

// Creates an error record for messages originating from tr_error_handler.  If
// it's not a dialog or a fatal error, and it occurs at data entry time or
// recursively at run-time, the processing will be defferred until a call to
// UTL_ProcessErrorLog.  Otherwise it will be processed immediately.  Return
// UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE code,
                                       const char*  message,
                                       statement_id statement,
                                       const char*  file_name,
                                       int          line_number );

UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE code,
                                       const char*  message,
                                       const char*  statement,
                                       const char*  file_name,
                                       int          line_number );

// Creates an error record for messages originating form the Steptech drivers
// and infrastructure. If it’s not a dialog or a fatal error, and it occurs at 
// data entry time or recursively at run-time, the processing will be deferred
// until a call to UTL_ProcessErrorLog. Otherwise it will be processed
// immediately. Returns UTL_ERR_DIALOG_ANSWER_INVALID.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE code,
                                       const char*  message );

// Processes the error log. It is intended for use after a test method parameter
// check at data entry time or internally at run time. It's operation depends
// on the argument: 
// UTL_ERR_PROCESS_CONTEXT_CURRENT will cause only the error handler of the
// current test method to be called to process the error log without reporting
// the errors to the user. This type of call should be made immediately after
// each test method param check is executed at data entry time.
// UTL_ERR_PROCESS_CONTEXT_GLOBAL will cause the program level error handler
// to be called to process the error log and user output will be generated.
// This type of call should be made after the parameter check of the outhermost
// test method is executed and the method context is exited. 
// UTL_ERR_PROCESS_CONTEXT_ALL is to be used at run time to call the error
// handlers of all methods in the context in reverse mode and finish with the
// program level handler and generating output to the user.
// UTL_ERR_PROCESS_CONTEXT_NONE is to be used with the fatal errors to bypass
// the error handlers.
void UTL_ProcessErrorLog( UTL_ERR_PROCESS_CONTEXT context );

// Defines an error message header to be displayed and logged into the file
// before the next error is processed. Note that this is not a persistent
// message, i.e. once displayed, it will need to be set again in order to be
// displayed again.
void UTL_SetErrorHeader( const char* header );

// Uses for UnitTest to set the error log file into <file>.err
void UTL_SetErrorLogFile( const char* file );
void UTL_ResetErrorLogFile();

// Unit Test ONLY
// A Program error handler for Unit Test only
void UnitTestProgramErrorHandler();
// Always 0 when in learn mode
// In normal mode, return > 0 if there's still unreported error left in the file
// from learn mode or there's an error not in the file from the learn mode
int UnitTestProgramUnexpectedErrors();

void UTL_InstallStiTraceForEnvisionErrorHandler();

// Set by UIPC ShmSemaphore.
// If set, tr_error_handler will set UipcErrorHasOccured to true,
// display no error message, and return to the calling code
// so long as the error code would otherwise not cause an exception.
// enVision errors generally convert into generic warnings.
bool & InUipcUseExceptions();
bool & UipcErrorHasOccurred();

// Set the UIPC error text. This uses a const char * which must be
// available further up the stack than this function is called.
// This is stored as a per-thread value, as UIPC is multithreaded.
void SetUipcErrorText(const char *);
// Resets the error text back to NULL for the current thread.
void ResetUipcErrorText();
// Returns the error text for the current thread.
const char * GetUipcErrorText();

#endif // UTLERRORHANDLERSA_HXX


