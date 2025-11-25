#ifndef CSError_H
#define CSError_H

/*=======================================================*
 |                                                       |
 |  Copyright (C) 2001, Credence Systems Corp.           |
 |  7899 Lexington Drive, Suite 201                      |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments.  |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments.    |
 |                                                       |
 *=======================================================*/

/*=======================================================*
 | Purpose: General Error/Warning management
 |
 |  CSError is a set of functions for error/warning/debug
 |  management. You can call Warning, Error, Debug, etc,
 |  and the information will be routed to the appropriate
 |  handlers.  Handlers can be registered for various
 |  levels of severity.
 |
 |  LoadOptions allows a set of options to be loaded from
 |  a file.  Routines can query the value of a flag by
 |  calling GetFlag. Get flag should only be called at
 |  initialization, since it can be a slow routine. A
 |  typical use is:
 |
 |  MyClass::MyClass()
 |  {
 |      myDebug = CSError::GetFlag("MyClass.debug");
 |      myLog   = CSError::GetFlag("MyClass.log");
 |      doStats = CSError::GetFlag("MyClass.stats");
 |  }
 |
 |  void MyClass::SomeRoutine()
 |  {
 |      if (myDebug)
 |      {
 |          CSError::Debug("MyClass", "Blah %d Blah Blah", someValue);
 |      }
 |  }
 |
 |  This technique allows debug and log information to be
 |  turned on from an options file. The options file in the
 |  above scenario might have entries such as:
 |
 |      MyClass.debug       1
 |      MyClass.log         0
 |      MyClass.stats       1
 |
 |  If the information does not exist in the options file,
 |  a zero is returned in the GetFlag call. You can also
 |  use wildcards in the options file:
 |
 |      MyClass.*           0
 |      *.debug             1
 |
 |  Names can have as many levels as desired:
 |
 |      Hardware.Receivers.Receiver1.log   1
 |  
 *=======================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSString.h"
#include "CSTypes.h"
#include <stdio.h>

INTERNAL_USE_FILE

/*============================================================*
    All handlers must have this signature
    Return: true if message was "handled"
    Return: false if message not handled
 *============================================================*/
typedef CSBoolean (*ErrorHandler)(
    CSUInt32 severityMask, 
    const CSChar* message
);

class CSStatus;
class CSString;

class RFTOOLS_LINKSPEC CSError  
{

public:

    typedef enum {
        LOG         = 0x0001,
        DEBUG       = 0x0002,
        WARNING     = 0x0004,
        FATAL       = 0x0008,
        ALL_LEVELS  = 0x000f
    } ErrorSeverity;

    typedef enum {
        CSE_RELATIVE,           // (The default)
        CSE_DATE_TIME
    } LogMode;

    static CSBoolean    debug;              // if off, debug messages are discarded
    static LogMode      logMode;
    static bool         loggingEnabled;
    static bool         flushAfterLog;

/*======================================================================*
    Attaches a log file with handler 
 *======================================================================*/
    static void AttachLogFile
    (
        FILE*           pLogFile,      // [in] FILE* for new log file
        CSUInt32        severityMask,  // [in] mask of severities to handle
        ErrorHandler    handler        // [in] pointer to handler routine
    );

/*============================================================*
    Fatal Error
    This will not return
 *============================================================*/
    static void Fatal(
        const CSChar* location,         // (Input) class or routine where it occurred
        const CSChar* formatString,     // (Input) printf style format string
        ...                             // (Input) error elements
    );

/*============================================================*
    Display warning
 *============================================================*/
    static void Warning(
        const CSChar* location,         // (Input) class or routine where it occurred
        const CSChar* formatString,     // (Input) printf style format string
        ...                             // (Input) error elements
    );

/*============================================================*
    Debug message
    These are discarded if MiError::debug is set to 0
 *============================================================*/
    static void Debug(
        const CSChar* location,         // (Input) class or routine where it occurred
        const CSChar* formatString,     // (Input) printf style format string
        ...                             // (Input) error elements
    );

/*============================================================*
    Log message
    This will be written to the Log file selected by SetLogFile
    or to stderr by default
 *============================================================*/
    static void Log(
        const CSChar* location,         // (Input) class or routine where it occurred
        const CSChar* formatString,     // (Input) printf style format string
        ...                             // (Input) error elements
    );

/*============================================================*
    Log message
 *============================================================*/
    static void Log(
        const CSChar* location,     // (Input) class or routine where it occurred
        const CSString& string      // (Input) printf style format string
    );

/*============================================================*
    Write stats to the log file
 *============================================================*/
    static void Stats(
        const CSChar* location,         // (Input) class or routine where it occurred
        const CSChar* description,      // (Input) additional description
        CSFloat64 totalTime,            // (Input) total time spent in routine
        CSInt32 executeCount            // (Input) number of times executed
    );

/*=======================================================*
    Get the value of a dotted name
    Dotted names are formatted:
        Hardware.Receivers.Receiver1.DSP.debug
 *=======================================================*/
    static long GetFlag(
        const CSString& dottedName      // (Input) dotted name representing the location
    );

/*=======================================================*
    Get the value of a dotted name
    Dotted names are formatted:
        Hardware.Receivers.Receiver1.DSP.debug
 *=======================================================*/
    static long GetFlag(
        const CSChar* dottedName        // (Input) dotted name representing the location
    );

/*======================================================================*
    Reads last error string from Windows 
 *======================================================================*/
    static const char* GetLastErrorString
    (
        CSUInt32*   pErrorNumber = NULL
    );

/*=======================================================*
    Load an options file
    Calls to GetFlag must be made AFTER this
 *=======================================================*/
    static void LoadOptions(
        const CSChar* filename,
        CSStatus& status
    );

/*=======================================================*
    Load an options string
    The string is formatted like an options file and must
    have a <NL> after each item
    Calls to GetFlag must be made AFTER this
 *=======================================================*/
    static void LoadOptionsString(
        const CSChar* optionsString,
        CSStatus& status
    );

/*=======================================================*
    Write the default options file
 *=======================================================*/
    static void WriteOptionDefaults(
        const CSChar* filename,
        CSStatus& status
    );

/*============================================================*
    All severity levels which are selected in the severity mask
    will go to the log file in addition to their normal behavior
    Default is to log LOG calls only
 *============================================================*/
    static void SetLogMask(
        CSUInt32    severityMask        // (Input) mask of severities to log
    );

/*============================================================*
    Set the log file pointer
    All logged messages (See SetLogMask) will be sent to this file
 *============================================================*/
    static void SetLogFile(
        FILE* logFP                     // (Input) pointer to opened log file
    );

/*============================================================*
    Close the log file
    No write allowed to log file until reopened
 *============================================================*/
    static void CloseLogFile();

/*============================================================*
    Add a handler
 *============================================================*/
    static void AddHandler(
        CSUInt32        severityMask,   // (Input) mask of severities to handle
        ErrorHandler    handler         // (Input) pointer to handler routine
    );

/*============================================================*
    remove a handler
 *============================================================*/
    static void RemoveHandler(
        CSUInt32        severityMask,   // (Input) mask of severities to handle
        ErrorHandler    handler         // (Input) pointer to handler routine
    );

/*============================================================*
    Indent log messages one more level
 *============================================================*/
    static void Indent();

/*============================================================*
    Indent log messages one less level
 *============================================================*/
    static void Exdent();

/*============================================================*
    Print a delta time to the log file
 *============================================================*/
    static void Delta();

/*============================================================*
    Throws a CSStatus exception of type CS_PLATFORM_API and 
    also calls Log to log the error.
 *============================================================*/
    static void ThrowPlatformAPIException
    (
        const CSChar* pHeader,
        const CSChar* pBody
    );

/*======================================================================*
    Writes a standard formatted header to log
 *======================================================================*/
    static void WriteHeaderToLog
    (
        const CSChar* pVersion,         // [in] software version string
        const CSChar* pLocation,        // [in] class or routine where it occurred
        const CSChar* pHeader = NULL    // [in] optional header string
    );

/*======================================================================*
    Reset the initial time
    This should be called when CPUMHZ changes
 *============================================================*/
    static void ResetStartTime();


private:

/*============================================================*
    Handle message
 *============================================================*/
    static void HandleMessage(
        ErrorSeverity severity,         // (Input) severity level
        const CSChar* messageStr        // (Input) formatted message
    );

/*============================================================*
    Get the time as a formatted string
 *============================================================*/
    static void GetTimeString(
        CSChar* timeString
    );

/*============================================================*
    Handler for log files
 *============================================================*/
    static CSBoolean LogHandler(
        CSUInt32 severityMask, 
        const CSChar* message
    );

/*============================================================*
    Default Handler
 *============================================================*/
    static CSBoolean DefaultHandler(
        CSUInt32 severityMask, 
        const CSChar* message
    );
};

#endif

