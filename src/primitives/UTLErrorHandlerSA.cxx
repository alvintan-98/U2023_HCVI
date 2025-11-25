////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      UTLErrorHandlerSA.cxx
// Created:     Jul 30, 2007
//
// Description: The base class of the error info is here as well as the error
//    log class.  The error log class is a container class of the error info.
//    The error log is a singleton and thread safe when using it thru the global
//    API UTL_ReportError and UTL_ProcessErrorLog.  The program error handler is
//    also here.
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2007/07/30       Initial implementation by juliet
//    2007/11/01  JT   When no Statement ID, get the UTL_ErrorTrace top of stack
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <pwd.h>
#include <string>
#include <stack>
#include <pthread.h>
#include <errno.h>
#include <execinfo.h> // backtrace


// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <EV_Buf.hxx>
#include <UTLErrorHandlerSA.hxx>

#include <thread_exception.hxx>

#include "include/BacktraceSupport.h"
#include "include/cxa_demangle.h"

#include <cstdlib>
#include <cstring>
#include <cstdio>
#include "cosmlib/thread_support/Mutex.h"

using namespace std;

namespace {
  // Strip out the section of an exception string contained within comments '/*...*/'
  // This allows exception messages that print something that may change such as PinML,
  // Slot, Site, etc. to be ignored in unit test .err files by putting '/*...*/' around that area.
  // If 'the_ut' is false, then only strip out the comment directives themselves
  // for display purposes only (so customer doesn't see them in exceptions)
  void stripComment(std::string &inText, bool the_ut = false) {
    static const std::string comOpenStr("/*");
    static const std::string comCloseStr("*/");
    std::string::size_type openIdx(0);
    if (the_ut) {
      while ((openIdx = inText.find(comOpenStr, openIdx)) != std::string::npos) {
	std::string::size_type closeIdx(inText.find(comCloseStr));
	if (closeIdx == std::string::npos)
	  closeIdx = inText.size();
	else
	  closeIdx += 2;
	inText.erase(openIdx,closeIdx-openIdx);
      }
    }
    else {
      while ((openIdx = inText.find(comOpenStr, openIdx)) != std::string::npos) {
	inText.erase(openIdx, 2);
      }
      openIdx = 0;
      while ((openIdx = inText.find(comCloseStr, openIdx)) != std::string::npos) {
	inText.erase(openIdx, 2);
      }
    }
  }
}

// CONSTANT DECLARATION ********************************************************

const char* UTL_ErrorInfoBase::STR_PIN      = "Pin: ";
const char* UTL_ErrorInfoBase::STR_SITE     = "Site: ";
const char* UTL_ErrorInfoBase::STR_RESOURCE = "Resource: ";
const char* UTL_ErrorInfoBase::STR_HARDWARE = "Hardware type: ";
const char* UTL_ErrorInfoBase::STR_VALUE    = "Value: ";
const char* UTL_ErrorInfoBase::STR_HOST     = "Host: ";
const char* UTL_ErrorInfoBase::STR_USER     = "User: ";
const char* UTL_ErrorInfoBase::STR_BUILD    = "OS: ";
const char* UTL_ErrorInfoBase::STR_PROCESS  = "Process: ";
const char* UTL_ErrorInfoBase::STR_FILE     = "User file: ";
const char* UTL_ErrorInfoBase::STR_APPLIB   = "Library: ";
const char* UTL_ErrorInfoBase::STR_INTFILE  = "Internal file: ";
const char* UTL_ErrorInfoBase::STR_LINE     = "Line: ";
const char* UTL_ErrorInfoBase::STR_DIALOG   = "Dialog: ";
const char* UTL_ErrorInfoBase::STR_ANSWER   = "Dialog answer: ";
const char* UTL_ErrorInfoBase::STR_STMNT    = "Statement: ";
const char* UTL_ErrorInfoBase::COMMA_SPACE  = ", ";
const char* UTL_ErrorInfoBase::COLON_SPACE  = ": ";
const char* UTL_ErrorInfoBase::NEW_LINE     = "\n";
const char* UTL_ErrorLog::UTL_ERR_LOG_FILENAME  = "errlog.txt";

// GLOBAL VARIABLE DECLARATION *************************************************

UTL_ErrorLog* UTL_ErrorLog::my_unique_log = 0;
UTL_ErrorLog* UTL_ErrorLog::push_log = 0;

std::stack<void (*)()> utl_program_error_handler_stack;
std::stack<const char*> utl_error_trace_stack;
LTXC::Cosmos::Mutex utl_error_nestable_key(true);

const char* ev_GetTargetName( const char* );
char* statement_id_to_name( statement_id );

extern bool LtxUnitTestProgram;

// CLASS IMPLEMENTATION ********************************************************
// Creates an error record for messages originating form tr_error_handler. Calls
// the RetrieveContext method to fill in the remaining fields. In enVision the
// specified file name and line number are used both as the user's and internal
// file and line since enVision cannot differentiate between these
// categories. In Unison the specified file name and line number are saved in
// the corresponding internal fields and the user’s file and line are figured
// out automatically if in a user context. Otherwise they will be left
// unspecified. 
UTL_ErrorInfoBase::UTL_ErrorInfoBase( UTL_ERR_CODE the_code,
                                      const char*  the_message,
                                      statement_id the_statement,
                                      const char*  the_file_name,
                                      int          the_line_number )
   : Time( time( NULL )),
     HostName( "" ),
     BuildName( "" ),
     UserName( "" ),
     ProcessName( "" ),
     ProgramContext( "" ),
     StatementName( statement_id_to_name( the_statement )),
     FileName( the_file_name ? the_file_name : "" ),
     LineNumber( the_line_number ),
     ApplicationLibraryName(),
     InternalFileName( the_file_name ? the_file_name : "" ),
     InternalLineNumber( the_line_number ),
     Severity( ObtainSeverity( the_code )),
     Code( the_code ),
     Message( the_message ? the_message : "" ),
     DialogAnswer( UTL_ERR_DIALOG_ANSWER_INVALID )
{
   RetrieveContext();
}

//------------------------------------------------------------------------------
UTL_ErrorInfoBase::UTL_ErrorInfoBase( UTL_ERR_CODE the_code,
                                      const char*  the_message,
                                      const char*  the_statement,
                                      const char*  the_file_name,
                                      int          the_line_number )
   : Time( time( NULL )),
     HostName( "" ),
     BuildName( "" ),
     UserName( "" ),
     ProcessName( "" ),
     ProgramContext( "" ),
     StatementName( the_statement ? the_statement : "" ),
     FileName( the_file_name ? the_file_name : "" ),
     LineNumber( the_line_number ),
     ApplicationLibraryName(),
     InternalFileName( the_file_name ? the_file_name : "" ),
     InternalLineNumber( the_line_number ),
     Severity( ObtainSeverity( the_code )),
     Code( the_code ),
     Message( the_message ? the_message : "" ),
     DialogAnswer( UTL_ERR_DIALOG_ANSWER_INVALID )
{
   RetrieveContext();
}

//------------------------------------------------------------------------------
// Creates an error record for messages originating the Steptech
// infrastructure. Calls the RetrieveContext method to fill in the remaining
// fields. 
UTL_ErrorInfoBase::UTL_ErrorInfoBase( UTL_ERR_CODE the_code,
                                      const char*  the_message )
   : Time( time( NULL )),
     HostName( "" ),
     BuildName( "" ),
     UserName( "" ),
     ProcessName( "" ),
     ProgramContext( "" ),
     StatementName( "" ),
     FileName( "" ),
     LineNumber( -1 ),
     ApplicationLibraryName(),
     InternalFileName( "" ),
     InternalLineNumber( -1 ),
     Severity( ObtainSeverity( the_code )),
     Code( the_code ),
     Message( the_message ? the_message : "" ),
     DialogAnswer( UTL_ERR_DIALOG_ANSWER_INVALID )
{
   RetrieveContext();
}

//------------------------------------------------------------------------------
UTL_ErrorInfoBase::UTL_ErrorInfoBase( UTL_ERR_CODE the_code,
                                      const char*  the_message,
                                      const char*  the_ifile_name,
                                      int          the_iline_number )
   : Time( time( NULL )),
     HostName( "" ),
     BuildName( "" ),
     UserName( "" ),
     ProcessName( "" ),
     ProgramContext( "" ),
     StatementName( "" ),
     FileName( "" ),
     LineNumber( -1 ),
     ApplicationLibraryName(),
     InternalFileName( the_ifile_name ? the_ifile_name : "" ),
     InternalLineNumber( the_iline_number ),
     Severity( ObtainSeverity( the_code )),
     Code( the_code ),
     Message( the_message ? the_message : "" ),
     DialogAnswer( UTL_ERR_DIALOG_ANSWER_INVALID )
{
   RetrieveContext();
}

//------------------------------------------------------------------------------
UTL_ErrorInfoBase::UTL_ErrorInfoBase()
   : Time( time( NULL )),
     HostName( "" ),
     BuildName( "" ),
     UserName( "" ),
     ProcessName( "" ),
     ProgramContext( "" ),
     StatementName( "" ),
     FileName( "" ),
     LineNumber( -1 ),
     ApplicationLibraryName(),
     InternalFileName( "" ),
     InternalLineNumber( -1 ),
     Severity(),
     Code(),
     Message(),
     DialogAnswer( UTL_ERR_DIALOG_ANSWER_INVALID )
{
   RetrieveContext();
}

//------------------------------------------------------------------------------
UTL_ErrorInfoBase::UTL_ErrorInfoBase( const UTL_ErrorInfoBase& the_err )
   : Time( the_err.Time ),
     HostName( the_err.HostName ),
     BuildName( the_err.BuildName ),
     UserName( the_err.UserName ),
     ProcessName( the_err.ProcessName ),
     ProgramContext( the_err.ProgramContext ),
     StatementName( the_err.StatementName ),
     FileName( the_err.FileName ),
     LineNumber( the_err.LineNumber ),
     ApplicationLibraryName( the_err.ApplicationLibraryName ),
     InternalFileName( the_err.InternalFileName ),
     InternalLineNumber( the_err.InternalLineNumber ),
     Severity( the_err.Severity ),
     Code( the_err.Code ),
     Message( the_err.Message ),
     DialogAnswer( the_err.DialogAnswer )
{
}

//------------------------------------------------------------------------------
UTL_ErrorInfoBase& UTL_ErrorInfoBase::operator=( const UTL_ErrorInfoBase& the_err )
{
   Time = the_err.Time;
   HostName = the_err.HostName;
   BuildName = the_err.BuildName;
   UserName = the_err.UserName;
   ProcessName = the_err.ProcessName;
   ProgramContext = the_err.ProgramContext;
   StatementName = the_err.StatementName;
   FileName = the_err.FileName;
   LineNumber = the_err.LineNumber;
   ApplicationLibraryName = the_err.ApplicationLibraryName;
   InternalFileName = the_err.InternalFileName;
   InternalLineNumber = the_err.InternalLineNumber;
   Severity = the_err.Severity;
   Code = the_err.Code;
   Message = the_err.Message;
   DialogAnswer = the_err.DialogAnswer;
   return( *this );
}

//------------------------------------------------------------------------------
UTL_ErrorInfoBase::~UTL_ErrorInfoBase()
{
}

//------------------------------------------------------------------------------
// Modifies the error code (category). It will update the severity
// accordingly. The code of a fatal error or a dialog cannot be changed. The
// severity of an advisory, warning, or critical error cannot be promoted to a
// dialog or fatal. Such attempts will be ignored. 
void UTL_ErrorInfoBase::SetCode( UTL_ERR_CODE the_code )
{
   Code = the_code;
   Severity = ObtainSeverity( the_code );
}

//------------------------------------------------------------------------------
// Modifies the error severity. The severity of a fatal error or a dialog cannot
// be changed. The severity of an advisory, warning, or critical error cannot be
// promoted to a dialog or fatal. Such attempts will be ignored.
void UTL_ErrorInfoBase::SetSeverity( UTL_ERR_SEVERITY the_severity )
{
   Severity = the_severity;
}

//------------------------------------------------------------------------------
// Modifies the error message.
void UTL_ErrorInfoBase::SetMessage( const char* the_message )
{
   Message = ( the_message ? the_message : "" );
}

//------------------------------------------------------------------------------
// Modifies the dialog answer.
void UTL_ErrorInfoBase::SetDialogAnswer( UTL_ERR_DIALOG_ANSWER the_answer )
{
   DialogAnswer = the_answer;
}

//------------------------------------------------------------------------------
// Produces a multi-line message for display purposes.
const char* UTL_ErrorInfoBase::GetDisplayMessage() const
{
   return( EV_Buffer::Submit( GetDisplayMessageString().c_str() ));
}


//------------------------------------------------------------------------------
// Produces a multi-line message for display purposes.
std::string UTL_ErrorInfoBase::GetDisplayMessageString() const
{
   std::string str( GetDisplayMessageLine() );

   if( ProgramContext.empty() == false )
      str += ProgramContext + NEW_LINE;

   str += GetDisplayFileLine();
   return str;
}

//------------------------------------------------------------------------------
// Produces a multi-line message for logging into a file.
std::string UTL_ErrorInfoBase::GetLogMessageString( bool the_ut ) const
{
   char time_str[UTL_ERR_BUFFER_LENGTH] = "";

   std::string str( !the_ut ? GetLogSystemLine( time_str ) : "" );

   if( !the_ut )
   {
      tm t;
      size_t size = strftime( time_str, UTL_ERR_BUFFER_LENGTH,
                              "%Y%m%d%H%M%S - ", localtime_r( &Time, &t ));
      if( size == 0 ) time_str[0] = '\0';

      if( ProcessName.empty() == false )
	str += ( !the_ut ? COMMA_SPACE : "" ) + (std::string)STR_PROCESS +
	  ProcessName;
      if( str.empty() == false ) str += NEW_LINE;
   }

   str += GetLogMessageLine( time_str );
   str += GetLogDialogAnswerLine( time_str );

   if( ProgramContext.empty() == false )
      str += time_str + ProgramContext + NEW_LINE;

   if( !the_ut ) str += GetLogFileLine( time_str );
   stripComment(str, the_ut);
   return str;
}

//------------------------------------------------------------------------------
// Produces a multi-line message for logging into a file.
std::string UTL_ErrorInfoBase::GetExtValidationMessageString( bool the_ut ) const
{
   char time_str[UTL_ERR_BUFFER_LENGTH] = "";

   std::string str( !the_ut ? GetLogSystemLine( time_str ) : "" );

   if( !the_ut )
   {
      tm t;
      size_t size = strftime( time_str, UTL_ERR_BUFFER_LENGTH,
                              "%Y%m%d%H%M%S - ", localtime_r( &Time, &t ));
      if( size == 0 ) time_str[0] = '\0';

      if( ProcessName.empty() == false )
	str += ( !the_ut ? COMMA_SPACE : "" ) + (std::string)STR_PROCESS +
	  ProcessName;
      if( str.empty() == false ) str += NEW_LINE;
   }

   str += GetLogMessageLine( time_str );
   str += GetLogDialogAnswerLine( time_str );

   if( ProgramContext.empty() == false )
      str += time_str + ProgramContext + NEW_LINE;

   if( !the_ut ) str += GetLogFileLine( time_str );
   return str;

}

// PROTECTED FUNCTIONS =========================================================
std::string UTL_ErrorInfoBase::GetDisplayMessageLine() const
{
   std::string str( "" );

   std::string message_str = StripMessageFromNewLineBeginNEnd();

   if( Severity != UTL_ERR_DIALOG_YES_NO )
      str = SeverityName( Severity ) + (std::string)COLON_SPACE + message_str;
   else 
      str = message_str;
   
   if( !str.empty() )
      str += NEW_LINE;

   stripComment(str, false);
   return str;
}

//------------------------------------------------------------------------------
std::string UTL_ErrorInfoBase::GetDisplayFileLine() const
{
   std::string str( "" );

   if( FileName.empty() == false )
   {
      if( !ApplicationLibraryName.empty() )
         str += STR_APPLIB + ApplicationLibraryName + NEW_LINE;

      str += STR_FILE + FileName + COMMA_SPACE;

      char temp_str[UTL_ERR_BUFFER_LENGTH] = "";
      sprintf( temp_str, "%d", LineNumber );
      str += STR_LINE + (std::string)temp_str;

      if( StatementName.empty() == false )
         str += COMMA_SPACE + (std::string)STR_STMNT + StatementName;

      str += NEW_LINE;
   }

   stripComment(str, false);
   return str;
}

//------------------------------------------------------------------------------
std::string UTL_ErrorInfoBase::GetLogSystemLine( const char* the_time ) const
{
   std::string str( the_time );
   str += STR_HOST + HostName + COMMA_SPACE;
   str += STR_USER + UserName + COMMA_SPACE;
   str += STR_BUILD + BuildName;
      
   return str;
}

//------------------------------------------------------------------------------
std::string UTL_ErrorInfoBase::GetLogMessageLine( const char* the_time ) const
{
   std::string str( the_time );
   str += SeverityName( Severity ) + (std::string)COLON_SPACE;

   std::string message_str = StripMessageFromNewLineBeginNEnd();
   str += message_str;

   if( !str.empty() )
      str += NEW_LINE;
   return str;
}

//------------------------------------------------------------------------------
std::string UTL_ErrorInfoBase::GetLogDialogAnswerLine( const char* the_time ) const
{
   std::string str( "" );

   if( Severity == UTL_ERR_DIALOG_YES_NO )
   {
      str  = the_time;
      str += STR_ANSWER + (std::string)DialogAnswerName( DialogAnswer );
      str += NEW_LINE;
   }

   return str;
}

//------------------------------------------------------------------------------
std::string UTL_ErrorInfoBase::GetLogFileLine( const char* the_time ) const
{
   std::string str( "" );

   if( FileName.empty() == false )
   {
      str  = the_time;
      str += STR_FILE + FileName + COMMA_SPACE;

      char temp_str[UTL_ERR_BUFFER_LENGTH] = "";
      sprintf( temp_str, "%d", LineNumber );
      str += STR_LINE + (std::string)temp_str;

      if( StatementName.empty() == false )
         str += COMMA_SPACE + (std::string)STR_STMNT + StatementName;

      str += NEW_LINE;
   }
   
   if( InternalFileName.empty() == false )
   {
      str += the_time;
      str += STR_INTFILE + InternalFileName + COMMA_SPACE;

      char temp[UTL_ERR_BUFFER_LENGTH] = "";
      sprintf( temp, "%d", InternalLineNumber );
      str += STR_LINE + (std::string)temp + NEW_LINE;
   }
   return str;
}

//------------------------------------------------------------------------------
std::string UTL_ErrorInfoBase::StripMessageFromNewLineBeginNEnd() const
{
   std::string str( Message );
   if( Message.empty() ) return str;

   bool done = false;
   while( !done )
   {
      if( str.find_last_of( '\n' ) == str.length() - 1 )
         str.erase( str.length() - 1 );
      else
         done = true;
   }
   done = false;
   while( !done )
   {
      if( str.find_first_of( '\n' ) == 0 )
         str.erase( 0, 1 );
      else
         done = true;
   }
   return str;
}

//------------------------------------------------------------------------------
const char* UTL_ErrorInfoBase::SeverityName( UTL_ERR_SEVERITY the_severity ) const
{
   switch( the_severity )
   {
      case UTL_ERR_INVALID:       return "Invalid error";
      case UTL_ERR_ADVISORY:      return "Advisory";
      case UTL_ERR_WARNING:       return "Warning";
      case UTL_ERR_CRITICAL:      return "Error";
      case UTL_ERR_FATAL:         return "Fatal error";
      case UTL_ERR_DIALOG_OK:     return "Warning";
      case UTL_ERR_DIALOG_YES_NO: return "Dialog";
      default:                    break;
   }
   return "Invalid error";
}

//------------------------------------------------------------------------------
const char* UTL_ErrorInfoBase::DialogAnswerName( UTL_ERR_DIALOG_ANSWER the_answer ) const
{
   switch( the_answer )
   {
      case UTL_ERR_DIALOG_ANSWER_INVALID: return "Invalid";
      case UTL_ERR_DIALOG_ANSWER_YES:     return "Yes";
      case UTL_ERR_DIALOG_ANSWER_NO:      return "No";
      case UTL_ERR_DIALOG_ANSWER_RESET:   return "Reset";
      default:                            break;
   }
   return "Invalid";
}

//------------------------------------------------------------------------------
// Queries the system to retrieve the context and updates all fields that can be
// figured out automatically. 
void UTL_ErrorInfoBase::RetrieveContext()
{
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *pwd;

    rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &pwd);

    if (pwd == NULL)
    {
        if (rc != 0)
            errno = rc;
    }

   if( pwd )
      UserName = pwd->pw_name;
   if( UserName.empty() ) UserName = "USER";

   char temp[UTL_ERR_BUFFER_LENGTH];
   if( gethostname( temp, sizeof( temp )) == 0 )
      HostName = temp;

   if( StatementName.empty() && !utl_error_trace_stack.empty() )
      StatementName = utl_error_trace_stack.top();
   
   if( ev_GetTargetName( NULL ))
      BuildName = ev_GetTargetName( NULL );

   SetProcessName();
   SetProgramContext();
   SetFileLineContext();
}

//------------------------------------------------------------------------------

void UTL_ErrorInfoBase::SetFileLineContext ()
{
   const int bufferSize = 256;
   void * array[bufferSize];

   int size = backtrace(array, bufferSize);

   Dl_info info;
   for( size_t i = 3; i < size; ++i )
   {
      if( dladdr(array[i], &info) )
      {
         std::string filename = info.dli_fname ? : "";
         
         // Only care about un.so files under /tmp
         if (filename.compare(0, 4, "/tmp") ||
             filename.compare(filename.length()-5, 5, "un.so"))
            continue;

         LTXC::BacktraceSupport::file_line_pair_type flinfo = LTXC::BacktraceSupport::GetFileAndLine(array[i], info);
         if( !flinfo.first.empty() )
         {
            // Fill in the file/line info from the backtrace database
            FileName = flinfo.first;
            LineNumber = flinfo.second;
            // If there was a valid function name, demangle it and store it
            if( info.dli_sname )
            {
               int status;
               size_t size = 0;
               
               char * buf = __cxxabiv1::demangle(info.dli_sname, 0, &size, &status);
               
               StatementName = buf;

               if (size > 0)
                  free(buf);


               // If we have a valid library filename, store it
               if( info.dli_fname )
               {
                  const char * file = strchr(info.dli_fname + 5, '/');
                  if (file)
                      ++file;
                  else
                      file = info.dli_fname;
                  ApplicationLibraryName = file;
               }
            }
            break;
         }
      }
   }
}

//==============================================================================
UTL_ErrorLog* UTL_ErrorLog::instance()
{
   if( my_unique_log == NULL )
      my_unique_log = new UTL_ErrorLog();
   return my_unique_log;
}

//------------------------------------------------------------------------------
// Instantiates the log with an empty list.
UTL_ErrorLog::UTL_ErrorLog()
   : ErrorList(),
     Header( "" ),
     ErrorRecursion( 0 ),
     ErrorHandlerFlag( false ),
     Filename( "" ),
     OperationMode( 0 ),
     UnitTestLearnMode( false ),
     UnitTestCheckAdvisory( false ),
     UnitTestLogPosition( 0 ),
     UnitTestErrorNum( 0 ),
     SuppressError(false),
     SuppressUTError(false),
     InternalError(false)
{
   if( LtxUnitTestProgram ) // We are unit test, check whether we should be in
   {                        // learning mode or normal mode
      const char* learn = getenv( "LTX_UT_ERROR_HANDLER" );
      if( learn && learn[0] && ( strcmp( learn, "Learn" ) == 0 ))
      {
         UnitTestLearnMode = true; // set to learn mode
         std::string file = GetFileName();
         if( !file.empty() && ( access( file.c_str(), F_OK ) == 0 ))
            remove( file.c_str() );
      }
      const char* disable = getenv( "LTX_UT_ERROR_DISABLE" );
      if( disable && disable[0] && ( strcmp( disable, "TRUE" ) == 0 ))
      {
         SuppressUTError = true; // set to suppress errors
      }
   }
}

//------------------------------------------------------------------------------
UTL_ErrorLog::~UTL_ErrorLog()
{
   Clear();
}

//------------------------------------------------------------------------------
// Adds a new error to the back of the list.
bool UTL_ErrorLog::AddError( UTL_ErrorInfoBase* the_error )
{
   if( !the_error ) return false;

   UTL_ERR_SEVERITY severity = the_error->GetSeverity();
   if( ErrorList.size() < 15 )
      ErrorList.push_back( the_error );
   else if(( severity == UTL_ERR_FATAL ) ||
           ( severity == UTL_ERR_DIALOG_YES_NO ))
      ErrorList.push_back( the_error );
   else
      return false;

   return true;
}

//------------------------------------------------------------------------------
// Inserts a new error before the specified index. The index is
// zero-based. This call will be ignored if the index is invalid.
void UTL_ErrorLog::InsertError( int the_index, UTL_ErrorInfoBase* the_error )
{
   if(( 0 <= the_index ) && the_error )
   {
      if( (unsigned)the_index > ErrorList.size() )
         ErrorList.push_back( the_error );
      else
      {
         std::list<UTL_ErrorInfoBase*>::iterator list_iter = ErrorList.begin();
         for( int ii = 0; ii < the_index; ++ii, ++list_iter );
         ErrorList.insert( list_iter, the_error );
      }
}
}

//------------------------------------------------------------------------------
// Defines an error message header to be displayed and logged into the file
// before the next error is processed. Note that this is not a persistent
// message, i.e. once displayed, it will need to be set again in order to be
// displayed again.
void UTL_ErrorLog::SetHeader( const char* the_header )
{
   if( the_header && the_header[0] )
      Header = the_header;
   else Header.clear();
}

//------------------------------------------------------------------------------
int UTL_ErrorLog::GetErrorNum() // Returns the number of errors in the list.
{
   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   return ErrorList.size();
}

//------------------------------------------------------------------------------
// Returns an pointer to an error record by index. The index is
// zero-based. NULL will be returned if the index is invalid.
UTL_ErrorInfoBase* UTL_ErrorLog::GetError( int the_index ) const
{
   if(( 0 <= the_index ) && ( (unsigned)the_index < ErrorList.size() ))
   {
      std::list<UTL_ErrorInfoBase*>::const_iterator list_iter = ErrorList.begin();
      for( int ii = 0; ii < the_index; ++ii, ++list_iter );
      return *list_iter;
   }
   else return NULL;
}

//------------------------------------------------------------------------------
// Deletes the error at the given zero-based index. It will be ignored if
// the index is invalid. The error record will be deleted first.
void UTL_ErrorLog::DeleteError( int the_index )
{
   if(( 0 <= the_index ) && ( (unsigned)the_index < ErrorList.size() ))
   {
      std::list<UTL_ErrorInfoBase*>::iterator list_iter = ErrorList.begin();
      for( int ii = 0; ii < the_index; ++ii )
         ++list_iter;
      UTL_ErrorInfoBase* err = NULL;
      if( ErrorList.end() != list_iter )
      {
         err = *list_iter;
         ErrorList.erase( list_iter );
      }
      if( err ) delete err;
   }
}

//------------------------------------------------------------------------------
// Deletes all error records and removes them from the list
void UTL_ErrorLog::Clear()
{
   for( std::list<UTL_ErrorInfoBase*>::iterator list_iter = ErrorList.begin();
        list_iter != ErrorList.end(); ++list_iter )
   {
      UTL_ErrorInfoBase* err = *list_iter;
      if( err ) delete err;
      *list_iter = NULL;
   }
   ErrorList.clear();
   Header.clear();
}

//------------------------------------------------------------------------------
UTL_ERR_DIALOG_ANSWER UTL_ErrorLog::DisplayNSaveLogStdout( UTL_ERR_SEVERITY& the_severity )
{
   ofstream fout;

   UTL_ERR_DIALOG_ANSWER ans = UTL_ERR_DIALOG_ANSWER_INVALID;
   for( std::list<UTL_ErrorInfoBase*>::iterator list_iter = ErrorList.begin();
        list_iter != ErrorList.end(); ++list_iter )
   {
      UTL_ErrorInfoBase* err = *list_iter;
      bool hdrPrinted = false;
      if( err )
      {
         if( the_severity != UTL_ERR_FATAL )
            the_severity = err->GetSeverity();
	 if (!fout.is_open() && (the_severity != UTL_ERR_ADVISORY || UnitTestCheckAdvisory) && !( LtxUnitTestProgram && !UnitTestLearnMode ))
	   fout.open( GetFileName().c_str(), ios::app | ios::out );
	 if( !hdrPrinted && Header.empty() == false )
	   {
	     hdrPrinted = true;
	     cout << Header.c_str() << endl;
	     if( fout.is_open() )
	       fout << Header.c_str() << endl;
	   }
         cout << err->GetDisplayMessageString().c_str();
         if( err->GetSeverity() == UTL_ERR_DIALOG_YES_NO )
         {
            char buffer[UTL_ERR_BUFFER_LENGTH+1] = "";
            while(( ans == UTL_ERR_DIALOG_ANSWER_INVALID ) &&
                  cin.getline( buffer, UTL_ERR_BUFFER_LENGTH ))
            {
               if(( buffer[0] == 'Y' ) || ( buffer[0] == 'y' ))
               {
                  err->SetDialogAnswer( UTL_ERR_DIALOG_ANSWER_YES );
                  ans = UTL_ERR_DIALOG_ANSWER_YES;
               }
               else if(( buffer[0] == 'N' ) || ( buffer[0] == 'n' ))
               {
                  err->SetDialogAnswer( UTL_ERR_DIALOG_ANSWER_NO );
                  ans = UTL_ERR_DIALOG_ANSWER_NO;
               }
               else if(( buffer[0] == 'R' ) || ( buffer[0] == 'r' ))
               {
                  err->SetDialogAnswer( UTL_ERR_DIALOG_ANSWER_RESET );
                  ans = UTL_ERR_DIALOG_ANSWER_RESET;
               }
               else
                  cout << "Please answer Yes, No or Reset: ";
            }
         }
         if( fout.is_open() )
            fout << err->GetLogMessageString( UnitTestLearnMode ).c_str();
      }
   }
   if( fout.is_open() ) fout.close();
   return ans;
}

//------------------------------------------------------------------------------
bool UTL_ErrorLog::IsRecursiveTooDeep() const
{
   if( GetRecursive() > 2 ) return true;
   return false;
}

//------------------------------------------------------------------------------
UTL_ERR_CODE UTL_ErrorLog::RecursiveDialogToFatal( UTL_ERR_CODE the_code )
{  // only when we are recursively called and it's a dialog, turn it to fatal
   if(( GetRecursive() > 1 ) &&
      ( the_code == UTL_ERR_GENERIC_YES_NO_DIALOG ))
      return UTL_ERR_RECURSIVE_ERROR_HANDLER;
   return the_code;
}

//------------------------------------------------------------------------------
void UTL_ErrorLog::SetFileName( const char* the_name )
{
   bool reset_position = false;
   if( the_name && ( the_name[0] != '\0' ))
   {
      std::string file = the_name;
      std::string::size_type at_dot = file.find_last_of( '.' );
      if( at_dot != std::string::npos )
         file.replace( file.begin() + at_dot, file.end(), ".err" );
      else
         file += ".err";
      if( Filename.compare( file ) != 0 )
      {
         Filename = file;
         reset_position = true;
      }

      if( LtxUnitTestProgram ) // We are unit test, check whether we should be in
      {                        // learning mode or normal mode
         const char* learn = getenv( "LTX_UT_ERROR_HANDLER" );
         if( learn && learn[0] && ( strcmp( learn, "Learn" ) == 0 ))
         {
            UnitTestLearnMode = true; // set to learn mode
            std::string file = GetFileName();
            if( !file.empty() && ( access( file.c_str(), F_OK ) == 0 ))
               remove( file.c_str() );
         }
         else UnitTestLearnMode = false;
      }
   }
   else
   {
      if( !Filename.empty() ||
          ( Filename.compare( UTL_ERR_LOG_FILENAME ) != 0 ))
      {
         Filename = UTL_ERR_LOG_FILENAME;
         reset_position = true;
      }
   }
   
   if( reset_position )
      SetUnitTestLogPosition( 0 );
}

//------------------------------------------------------------------------------
void UTL_ErrorLog::ResetFileName()
{
   Filename.clear();

   const char* ltxhome = getenv( "LTXHOME" );
   const char* ltxtester = getenv( "LTX_TESTER" );
   if( ltxhome && ltxhome[0] && ltxtester && ltxtester[0] )
      Filename = ( ltxhome + std::string( "/testers/" ) + ltxtester +
                   std::string( "/log/" ) + UTL_ERR_LOG_FILENAME );
   else Filename = UTL_ERR_LOG_FILENAME;

   UnitTestLearnMode = false;
   SetUnitTestLogPosition( 0 );
}

//------------------------------------------------------------------------------
// As long as there's an error, adds it to the back of the list.
void UTL_ErrorLog::ForceAddError( UTL_ErrorInfoBase* the_error )
{
   if( the_error )
      ErrorList.push_back( the_error );
}

//------------------------------------------------------------------------------
// Push one instance of the error log to support a single level of nesting in unit tests
UTL_ErrorLog* UTL_ErrorLog::PushLog(void)
{
  UTL_ErrorLog::instance();
  if (!push_log) {
    push_log = my_unique_log;
    my_unique_log = new UTL_ErrorLog();
    my_unique_log -> SetUnitTestDetails(UnitTestName, UnitTestSuite, UnitTestSource, UnitTestLine);
  }
  return my_unique_log;
}

//------------------------------------------------------------------------------
// Pop the instance of the error log to support a single level of nesting in unit tests
UTL_ErrorLog* UTL_ErrorLog::PopLog(void)
{
  if (push_log) {
    delete my_unique_log;
    my_unique_log = push_log;
    push_log = NULL;
  }
  return my_unique_log;
}

//==============================================================================
UTL_ErrorTrace::UTL_ErrorTrace( const char* routine_name, bool flag )
   : Flag( flag )
{
   if( Flag )
      utl_error_trace_stack.push( routine_name );
}
      
//------------------------------------------------------------------------------
UTL_ErrorTrace::~UTL_ErrorTrace()
{
   if( Flag )
      utl_error_trace_stack.pop();
}

UTL_ErrorRecursion::UTL_ErrorRecursion(UTL_ErrorLog *log) : Log(log)
{
   if (Log)
      Log->IncrementRecursive();
}
      
//------------------------------------------------------------------------------
UTL_ErrorRecursion::~UTL_ErrorRecursion()
{
   if (Log)
      Log->DecrementRecursive();
}

//==============================================================================

//==============================================================================
// This routine installs a program error handler
void UTL_InstallErrorHandler( void (*the_handler)() )
{
	if (the_handler)
	{
      utl_program_error_handler_stack.push(the_handler);
	}
}

//------------------------------------------------------------------------------
// This routine uninstalls the program error handler
void UTL_UninstallErrorHandler(bool all)
{
    if (utl_program_error_handler_stack.empty())
        return;

	// std::stack has no .clear(), but we can swap memory with an empty object:
   if (all)
	   utl_program_error_handler_stack = std::move(std::stack<void(*)()>());
   else
      utl_program_error_handler_stack.pop();
}

//------------------------------------------------------------------------------
// Creates an error record for messages originating from tr_error_handler.  If
// it's not a dialog or a fatal error, and it occurs at data entry time or
// recursively at run-time, the processing will be deferred until a call to
// UTL_ProcessErrorLog.  Otherwise it will be processed immediately.  Return
// UTL_ERR_DIALOG_ANSWER_INVALID if this is not a dialog.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE the_code,
                                       const char*  the_message,
                                       const char*  the_statement,
                                       const char*  the_file_name,
                                       int          the_line_number )
{
   UTL_ERR_DIALOG_ANSWER answer = UTL_ERR_DIALOG_ANSWER_INVALID;
   UTL_ErrorLog*  log = UTL_ErrorLog::instance();
   if( log == NULL || log->IsErrorSuppressed()) return answer;

   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   UTL_ErrorRecursion countSetup(log);
   UTL_ERR_CODE code = log->RecursiveDialogToFatal( the_code );
   if( log->IsRecursiveTooDeep() == false )
   {
      UTL_ErrorInfoBase* err = new UTL_ErrorInfoBase( code,
                                                      the_message,
                                                      the_statement,
                                                      the_file_name,
                                                      the_line_number );
      answer = log->ProcessFromReportError( err );
   }
   return answer;
}

//------------------------------------------------------------------------------
// Creates an error record for messages originating form the Steptech drivers
// and infrastructure. If it’s not a dialog or a fatal error, and it occurs at 
// data entry time or recursively at run-time, the processing will be deferred
// until a call to UTL_ProcessErrorLog. Otherwise it will be processed
// immediately. Returns UTL_ERR_DIALOG_ANSWER_INVALID.
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE the_code,
                                       const char*  the_message )
{
   UTL_ERR_DIALOG_ANSWER answer = UTL_ERR_DIALOG_ANSWER_INVALID;
   UTL_ErrorLog*  log = UTL_ErrorLog::instance();
   if( log == NULL || log->IsErrorSuppressed()) return answer;

   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   UTL_ErrorRecursion countSetup(log);
   UTL_ERR_CODE code = log->RecursiveDialogToFatal( the_code );
   if( log->IsRecursiveTooDeep() == false )
   {
      UTL_ErrorInfoBase* err = new UTL_ErrorInfoBase( code,
                                                      the_message );
      answer = log->ProcessFromReportError( err );
   }
   return answer;
}

//------------------------------------------------------------------------------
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
void UTL_ProcessErrorLog( UTL_ERR_PROCESS_CONTEXT the_context )
{
   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   if( log == NULL ) return;

   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   UTL_ErrorRecursion countSetup(log);

   if( log->GetErrorNum() > 0 )
      log->ProcessErrorLog( the_context );
}

//------------------------------------------------------------------------------
// Defines an error message header to be displayed and logged into the file
// before the next error is processed. Note that this is not a persistent
// message, i.e. once displayed, it will need to be set again in order to be
// displayed again.
void UTL_SetErrorHeader( const char* the_header )
{
   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   if( log ) log->SetHeader( the_header );
}

//------------------------------------------------------------------------------
void UTL_SetErrorLogFile( const char* the_file )
{
   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   if( log ) log->SetFileName( the_file );
}

//------------------------------------------------------------------------------
void UTL_ResetErrorLogFile()
{
   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   if( log ) log->ResetFileName();
}

//------------------------------------------------------------------------------
void UnitTestProgramErrorHandler()
{ // This should only be run when we are a Unit Test and Normal Mode
   UTL_ErrorTrace trace( "UnitTestProgramErrorHandler()" );

   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   if( log == NULL ) return;

   if( !( LtxUnitTestProgram && !log->IsUnitTestLearnMode() ))
      return;

   int num = log->GetErrorNum();
   if( num == 0 ) return;

   ifstream fin( log->GetFileName().c_str(), ios::in );
   if( fin.is_open() ) {
   //   {
     //     log -> PrintUnitTestDetails();
     //     return;
   //   }

     fin.seekg( log->GetUnitTestLogPosition() );
     fin.peek();
     if( fin.eof() )
       {
	 fin.close();
	 //     log -> PrintUnitTestDetails();
	 //     return;
       }
     else {

       std::string header( log->GetHeader() );
       if( !header.empty() )
	 {
	   std::string fheader( "" );
	   if( getline( fin, fheader ))
	     if( fin.eof() || header.compare( fheader ) != 0 )
	       {
		 fin.close();
		 //		 log -> PrintUnitTestDetails();
		 //	  return;
	       }
	 }
     }
   }
   
   bool printed = false;
   std::stack<int> match_stack;
   for( int ii = 0; ii < num; ++ii )
   {
      UTL_ErrorInfoBase* err = log->GetError( ii );
      if( err )
      {
         std::string err_text( err->GetLogMessageString( true ));
	 stripComment(err_text, true);
         std::string eff_text( "" );
         bool done    = false;
         int  start   = 0;
	 if (err -> GetSeverity() == UTL_ERR_ADVISORY && !log -> GetUnitTestCheckAdvisory())
            match_stack.push( ii );
	 else {
	   if( !fin.is_open() ) {
	     log -> IncUnitTestErrorNum();
	     if (!printed) {
	       printed = true;
	       log -> PrintUnitTestDetails();
	     }
	   }
	   else
	     {
	       while( !done && !fin.eof() && getline( fin, eff_text )) {
		 stripComment(eff_text, true);
		 int eff_len = eff_text.length();
		 if( err_text.compare( start, eff_len, eff_text ) == 0 )
		   {
		     start += eff_len + 1;
		     if( start >= err_text.length() )
		       {
			 done = true;
			 log->SetUnitTestLogPosition( fin.tellg() );
			 match_stack.push( ii );
		       }
		   }
		 else
		   {
		     log -> IncUnitTestErrorNum();
		     if (!printed) {
		       printed = true;
		       log -> PrintUnitTestDetails();
		     }
		   }
	       }
	       if (fin.eof())
		 log -> PrintUnitTestDetails();
	     }
	 }
      }
   }
   while( !match_stack.empty() )
     {
       log->DeleteError( match_stack.top() );
       match_stack.pop();
     }

   fin.close();
}

//------------------------------------------------------------------------------
// return true if there's still an error in the file
int UnitTestProgramUnexpectedErrors()
{
   UTL_ErrorTrace trace( "UnitTestProgramUnexpectedErrors()" );

   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   if( log == NULL ) return 0;

   if( !( LtxUnitTestProgram && !log->IsUnitTestLearnMode() ))
      return 0;

   if (log -> GetSuppressUTError())
     return 0;
   int num = log->GetUnitTestErrorNum();

   ifstream fin( log->GetFileName().c_str(), ios::in );
   if( !fin.is_open() )
	 return num;

   fin.seekg( log->GetUnitTestLogPosition() );
   fin.peek(); // Required to actually set EOF.
   if( fin.eof() ) 
	return num;

   return( num + 1 );
}

//==============================================================================
// The followings are also in UTLErrorHandler.cxx and the real code is in there.
//------------------------------------------------------------------------------
UTL_ERR_DIALOG_ANSWER UTL_ReportError( UTL_ERR_CODE the_code,
                                       const char*  the_message,
                                       statement_id the_statement,
                                       const char*  the_file_name,
                                       int          the_line_number )
{
   UTL_ERR_DIALOG_ANSWER answer = UTL_ERR_DIALOG_ANSWER_INVALID;
   UTL_ErrorLog*  log = UTL_ErrorLog::instance();
   if( log == NULL || log->IsErrorSuppressed()) return answer;

   LTXC::Cosmos::Mutex::Lock mutex_lock( utl_error_nestable_key );
   UTL_ErrorRecursion countSetup(log);
   UTL_ERR_CODE code = log->RecursiveDialogToFatal( the_code );
   if( log->IsRecursiveTooDeep() == false )
   {
      UTL_ErrorInfoBase* err = new UTL_ErrorInfoBase( code,
                                                      the_message,
                                                      the_statement,
                                                      the_file_name,
                                                      the_line_number );
      answer = log->ProcessFromReportError( err );
   }
   return answer;
}

//------------------------------------------------------------------------------
UTL_ERR_SEVERITY UTL_ErrorInfoBase::ObtainSeverity( UTL_ERR_CODE  the_code )
{
   switch( the_code )
   {
      case UTL_ERR_GENERIC_ADVISORY:
         return UTL_ERR_ADVISORY;

      case UTL_ERR_GENERIC_WARNING:
         return UTL_ERR_WARNING;

      case UTL_ERR_XLEGACY_CRITICAL:
      case UTL_ERR_GENERIC_CRITICAL:
      case UTL_ERR_INVALID_PIN:
      case UTL_ERR_INVALID_SITE:
      case UTL_ERR_INVALID_PARAMETER:
      case UTL_ERR_INVALID_OBJECT:
      case UTL_ERR_INVALID_CONTEXT:
      case UTL_ERR_INVALID_NAME:
      case UTL_ERR_INVALID_SETUP:
      case UTL_ERR_PARAMETER_OUT_OF_RANGE:
      case UTL_ERR_OBJECT_NOT_FOUND:
      case UTL_ERR_TYPE_MISMATCH:
      case UTL_ERR_TYPE_CHANGE:
      case UTL_ERR_DELETE_NOT_ALLOWED:
      case UTL_ERR_CHANGE_NOT_ALLOWED:
      case UTL_ERR_RESOURCE_UNAVAILABLE:
      case UTL_ERR_INSUFFICIENT_DATA:
      case UTL_ERR_INSUFFICIENT_CRITICAL_MEMORY:
         return UTL_ERR_CRITICAL;

      case UTL_ERR_RECURSIVE_ERROR_HANDLER:
      case UTL_ERR_INTERNAL:
      case UTL_ERR_INSUFFICIENT_FATAL_MEMORY:
         return UTL_ERR_FATAL;

      case UTL_ERR_GENERIC_YES_NO_DIALOG:
         return UTL_ERR_DIALOG_YES_NO;

      case UTL_ERR_GENERIC_OK_DIALOG:
         return UTL_ERR_DIALOG_OK;

      default:
         break;
   }
   return UTL_ERR_INVALID;
}

//------------------------------------------------------------------------------
void UTL_ErrorInfoBase::SetProgramContext()
{
   if( ProgramContext.empty() ) return;

   ProgramContext.clear();
}

//------------------------------------------------------------------------------
void UTL_ErrorInfoBase::SetProcessName()
{
   if( ProcessName.empty() ) return;

   ProcessName.clear();
}

//------------------------------------------------------------------------------
std::string UTL_ErrorLog::GetFileName()
{
   if( Filename.empty() == false ) return Filename;

   const char* ltxhome = getenv( "LTXHOME" );
   const char* ltxtester = getenv( "LTX_TESTER" );
   if( ltxhome && ltxhome[0] && ltxtester && ltxtester[0] )
      Filename = ( ltxhome + std::string( "/testers/" ) + ltxtester +
                   std::string( "/log/" ) + UTL_ERR_LOG_FILENAME );
   else Filename = UTL_ERR_LOG_FILENAME;
   return Filename;
}

//------------------------------------------------------------------------------
UTL_ERR_DIALOG_ANSWER UTL_ErrorLog::ProcessFromReportError( UTL_ErrorInfoBase* the_err )
{
   if( the_err == NULL ) return UTL_ERR_DIALOG_ANSWER_INVALID;

   bool done = AddError( the_err );

   // if we are recursive AND non-fatal, nothing else to do.
   if(( GetRecursive() == 1 ) ||
      ( the_err->GetSeverity() == UTL_ERR_FATAL ) || 
      ( the_err->GetSeverity() == UTL_ERR_DIALOG_YES_NO )
      || ( the_err->GetSeverity() == UTL_ERR_DIALOG_OK )
      )
   {  // when this error causes the process to occur, it should be on the
      // list of error, so force it if it isn't.
      if( !done )
         ForceAddError( the_err );
      return ProcessErrorLog( UTL_ERR_PROCESS_CONTEXT_ALL );
   }
   return UTL_ERR_DIALOG_ANSWER_INVALID;
}

//------------------------------------------------------------------------------
// Intended for calling by both UTL_ReportError and UTL_ProcessErrorLog.
UTL_ERR_DIALOG_ANSWER UTL_ErrorLog::ProcessErrorLog( UTL_ERR_PROCESS_CONTEXT the_context )
{
   ErrorHandlerFlag = true;
   switch( the_context )
   {
      case UTL_ERR_PROCESS_CONTEXT_CURRENT:
         // doing this test method handler ???
         break;

      case UTL_ERR_PROCESS_CONTEXT_GLOBAL:
         // doing a loop on all test method handler ???
         break;

      case UTL_ERR_PROCESS_CONTEXT_ALL:
         // doing a loop on all test method handler ???
         if (!utl_program_error_handler_stack.empty())
         {
            void (*utl_program_error_handler)() = utl_program_error_handler_stack.top();
            if (utl_program_error_handler != NULL)
               (*utl_program_error_handler)();
         }
         break;

      case UTL_ERR_PROCESS_CONTEXT_NONE:
         break;
   }
   ErrorHandlerFlag = false;

   UTL_ERR_SEVERITY      severity = UTL_ERR_INVALID;
   UTL_ERR_DIALOG_ANSWER answer   = DisplayNSaveLogStdout( severity );
   Clear();

   switch( severity )
   {
      case UTL_ERR_FATAL:
         throw LTXC::Exception::ResetExecution();
      default:
         break;
   }
   return answer;
}

//------------------------------------------------------------------------------
// Intended for calling by both UTL_ReportError and UTL_ProcessErrorLog.
void UTL_ErrorLog::ProcessExtendedValidation ()
{
   if (!utl_program_error_handler_stack.empty() && LtxUnitTestProgram)
   {
      void (*utl_program_error_handler)() = utl_program_error_handler_stack.top();
            if (utl_program_error_handler != NULL)
               (*utl_program_error_handler)();
   }

    if (true == LtxUnitTestProgram) {
	UTL_ERR_SEVERITY severity = UTL_ERR_INVALID;
	DisplayNSaveLogStdout(severity);
    }
    Clear();
}

//------------------------------------------------------------------------------
UTL_ERR_DIALOG_ANSWER UTL_ErrorLog::DisplayNSaveLog( UTL_ERR_SEVERITY& )
{
   return UTL_ERR_DIALOG_ANSWER_INVALID;
}

//------------------------------------------------------------------------------
int UTL_ErrorLog::GetOperationMode()
{
   return OperationMode;
}

//------------------------------------------------------------------------------
//*/
//==============================================================================
//==============================================================================

#include <dlfcn.h>


extern "C" void extm_to_utl_report_error(char * buf) // function to jam into cx_write_to_tester
{
   if( !buf && !buf[0] ) return;

   char ch[2];
   sprintf( ch, "%c", buf[0] );
   int   status = atoi( ch );
   char* str    = buf + 1;
   
   UTL_ReportError( status == 1 ? // STITRACE_STATUS_ERROR
                    UTL_ERR_XLEGACY_CRITICAL :
                    UTL_ERR_GENERIC_ADVISORY, str );
}

static void* liboem_g_hdl = NULL;

void UTL_InstallStiTraceForEnvisionErrorHandler()
{  // copied from EVO_GDT::x_error_init() in $ms/4gl/class/GDT/EVO_GDT.cxx per
   // Paul T. suggestion.  Also similarly is done in UTLResource.cxx
   void (*fptr)( void(*)( char* )) = NULL;

   if( !liboem_g_hdl )
   {
      liboem_g_hdl = dlopen( "liboem_g.so", RTLD_LAZY ); 
      if( !liboem_g_hdl )
      {
         string error( "Cannot open liboem_g.so to get to SetExtmWriteToUtlReportError. " );
         error += dlerror();
         UTL_ReportError( UTL_ERR_GENERIC_ADVISORY, error.c_str(), NULL,
                          __FILE__, __LINE__ );
         return;
      }
      dlerror(); // reset dl error
      // 122919 add error routing to error tool in /vobs/testscape/Source/Core/SolarisPort/SystemInit.cpp
      fptr = ( void(*)(void(*)(char*)) )dlsym( liboem_g_hdl, "SetExtmWriteToUtlReportError" );
      const char* dlsym_error = dlerror();
      if( dlsym_error )
      {
         string error( "Cannot load symbol SetExtmWriteToUtlReportError(). " );
         error += dlsym_error;
         UTL_ReportError( UTL_ERR_GENERIC_ADVISORY, error.c_str(), NULL,
                          __FILE__, __LINE__ );
         dlclose( liboem_g_hdl );
         return;
      }
   }
   if( fptr )
      (*fptr)( extm_to_utl_report_error );
}

namespace
{
  static __thread bool inUipcUseExceptions = false;
  static __thread bool uipcErrorHasOccurred = false;
  static __thread const char * currentUipcErrorText = NULL;
}

bool & InUipcUseExceptions()
{
  return inUipcUseExceptions;
}
bool & UipcErrorHasOccurred()
{
  return uipcErrorHasOccurred;
}

void SetUipcErrorText(const char * error)
{
  if (!currentUipcErrorText)
    currentUipcErrorText = error;
}
