/*************************************************************************\
*
*
*
*
*
\*************************************************************************/
#pragma once
#ifndef RFMACROSFUNCTIONS_H_
#define RFMACROSFUNCTIONS_H_

#include <stdio.h>
#include <unistd.h>
#include <string>
#include <sys/stat.h>
#include "DcvTypedefs.h"
#include "../../../idrivers/support_lib/rf/rf_library.h"
#include "DiagCommonSupport.h"

#define IF_TESTER  if(!SYS.TesterSimulated())
#define IF_SIM     if( SYS.TesterSimulated())
#define IS_TESTER  !SYS.TesterSimulated()
#define IS_SIM     SYS.TesterSimulated()

//------------------------------
// Simple Tracing Macros to cout
//------------------------------

// std::cout << "ID=" << testID << ", \tPort=" << srcPin << ", \tVal=" << dlogValue << ", \tTarget=" << dlogTargetS << ", \tLLim=" << dlogLoLimS << ", \tHLim=" << dlogHiLimS << "\t" << commentString << std::endl; 

namespace RFMacros
{
    #define TRACE_COUT     if(Trace) cout << __FILE__ << " " << __LINE__ << " : "
    #define TRACE_VAR(var) if(Trace) cout << __FILE__ << " " << __LINE__ << " : " << #var << " = " << var << endl;
    #define ERROR_COUT  cout << "Error: " << __FILE__ << " " << __LINE__ << " : " 

    #define DLOG_VAL( testID, srcPin, dlogValue, dlogTargetS, dlogLoLimS, dlogHiLimS, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits, STDF_RATIO_LINEAR ) \
    if(UseAppsDlog) \
    { \
        thisPass = (dlogValue>=dlogLoLimS) && (dlogValue<=dlogHiLimS); \
        StringS   binName    = UTL_VOID; \
        BoolM     testFail; \
        DLOG.Value( srcPin, dlogValue, dlogLoLimS, dlogHiLimS, "dB", commentString, binName, testFail, testID); \
    } \
    else \
    { \
        thisPass = pDatalogger->DLog(testID, srcPin, dlogValue, dlogTargetS, dlogLoLimS, dlogHiLimS, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits, STDF_RATIO_LINEAR); \
    }

    #define DLOG_TITLE( title) \
    if(UseAppsDlog) \
        std::cout << "Test: " << title << std::endl << std::endl; \
    else \
        pDatalogger->DLogTestTitle(title); 


    #define DLOG_MESSAGE(n, message) \
    if(UseAppsDlog) \
        std::cout << message << std::endl; \
    else \
        pDatalogger->DLogTestMessage(n, message); 


   
} // RFMacros

//---------------------------------
// For Logging and Tracing to files
//---------------------------------

using std::string;
using std::setw;
using std::endl;
using std::ofstream;

extern void RFS::SetTraceFilePointer(const std::string &filename); // function to set trace file pointer in driver
extern void RFS::DelTraceFilePointer(); // function to delete trace file pointer in driver
extern int RFS::GetTraceFileLineCounter(); // function to get trace file line counter in driver
extern void RFS::ResetTraceFileLineCounter(); // function to reset trace file line counter in driver

namespace RFMacros
{
    extern bool traceOn;
    extern int traceFileLineNum; // trace file line counter
    extern int traceFileSuffix; // trace file name suffix counter
    extern string traceFilePath; // trace file path
    extern ofstream* diagTraceStream; // trace file stream

    extern bool logOn;
    extern int logFileLineNum; // log file line counter
    extern int logFileSuffix; // log file name suffix counter
    extern string logFilePath; // log file path
    extern ofstream* diagLogStream; // log file stream

    extern int plotNum; // saved plot file counter

    void CreateTraceLogFilePath(const string &filepath); // Function create trace/log directory and file
    void DiagTraceStreamUpdate(); // Function update diagTraceStream in DIAG_TRACE_STREAM macro
    void UpdateFilePointer(ofstream* &filePointer, int &lineNum, string &filenpath, int &suffix, bool &on); // Function update file pointer when file line number reaches limit
    void UpdateTraceFileLineCounter(); // Function update trace file line number counter
    void UpdateTraceLogFileName(string &name, int &suffix); // Function update trace/log file name when trace/log file line reach limitation
    void TraceLogFileName(const int &index, string &filename); // Function add task name to file name due to task enum index
    string TraceLogFormatted(const char* format, ...); // Function format message
    bool DiagTraceInputType(const string &type); // Function return true if input is char array
    
    int LogGetChanFromPinM(const PinM &pinm); // Function get chan number from pin for data log digitizer
    void ReadTimeAndFreqDomainAndWrite(bool enable, const PinML &pinm, IntS& testID, StringS& conditionsString); // function read time and freq domain and write to files when task fails
    // Function send data log info to dataviewer and save plot when task fails
    void DataLogAndSaveFile(bool taskPassed, int testINumber, const UTL::PinM &pinm, double value, double expected, double loLimit, double hiLimit, DCV::DLOG_SCALE_ENUM displayScaling, 
    DCV::DLOG_UNIT_ENUM baseUnit, const char* comment, int numDigits = DCV::DlogDefaultPrecision, DCV::STDF_RATIO_ENUM stdfRatio = DCV::STDF_RATIO_LINEAR); 
}

using RFMacros::diagTraceStream;
using RFMacros::diagLogStream;

#define LOG_FILE_NAME "log.txt"
#define TRACE_FILE_NAME "trace.txt"
#define LOG_TRACE_DIR "/tmp/dcv_log/"
#define MAX_FILE_SAVE_NUM 100
#define TRACE_LOG_FILE_MAX_LINE_NUM 2000000

//------- LOGGING ---------
// macro set up log by default
// usage in task: LOG_SETUP("RAVEN", RAVEN_DIAG_TYPE(diagType));
//-------------------------------------------
#define LOG_SETUP(name, index) \
if( RFMacros::logOn ) \
{ \
   string filepath = string(LOG_TRACE_DIR) + string(name); \
   RFMacros::TraceLogFileName(index, filepath); \
   filepath += LOG_FILE_NAME; OPEN_LOG( filepath ); \
}

// open data log stream before using other data log macros
// usage in task: OPEN_LOG( "LOG_FILE_DIRECTORY" + "LOG_FILE_NAME" );
//-------------------------------------------
#define OPEN_LOG(filepath) \
if( RFMacros::logOn ) \
{ \
   RFMacros::CreateTraceLogFilePath(filepath); \
   diagLogStream = new ofstream(filepath, ofstream::out | ofstream::app); \
   RFMacros::logFilePath = filepath; \
} \
if(diagLogStream == NULL) RFMacros::logOn = false; 

// close data log stream
// usage in task: CLOSE_LOG;
//-------------------------------------------
#define CLOSE_LOG \
if(diagLogStream != NULL) \
{ \
   delete diagLogStream; \
   diagLogStream = NULL; \
   RFMacros::logFileLineNum = 0; \
   RFMacros::logFileSuffix = 0; \
} 

// output test name to dataviewer and data log file
// usage in task: DATA_LOG_TEST_TITLE( "TASK_NAME" );
//-------------------------------------------
#define DATA_LOG_TEST_TITLE(val) \
if( RFMacros::logOn && diagLogStream != NULL ) \
{ \
   *diagLogStream << "DATA_LOG " << left << setw(35) << __FILE__  << " " << setw(10) << __LINE__ << val << endl; \
   DATA_LOG_FORMAT("test number", "pin", "value", "expected", "low Limit", "hi Limit", "display Scaling", "base Unit", "comment", "Digits number", "stdfRatio"); \
} \
pDatalogger -> DLogTestTitle( val ); 

// output data log info to dataviewer and data log file
// usage in task: DATA_LOG(testINumber, pinm, value, expected, loLimit, hiLimit, displayScaling, baseUnit, comment, numDigits, stdfRatio);
//-------------------------------------------
#define DATA_LOG(...) \
pDatalogger -> DLog(__VA_ARGS__); \
RFMacros::UpdateFilePointer(diagLogStream, RFMacros::logFileLineNum, RFMacros::logFilePath, RFMacros::logFileSuffix, RFMacros::logOn); \
DATA_LOG_FORMAT(__VA_ARGS__); \
++RFMacros::logFileLineNum; 

// output data log info to dataviewer and data log file and save time and freq domain when task fails
// usage in task: 	DATA_LOG_DIGITIZER(testINumber, pinm, value, expected, loLimit, hiLimit, displayScaling, baseUnit, comment, numDigits, stdfRatio);
//-------------------------------------------
#define DATA_LOG_DIGITIZER(...) \
DATA_LOG_IMPL(__VA_ARGS__); \
RFMacros::UpdateFilePointer(diagLogStream, RFMacros::logFileLineNum, RFMacros::logFilePath, RFMacros::logFileSuffix, RFMacros::logOn); \
DATA_LOG_FORMAT(__VA_ARGS__); \
++RFMacros::logFileLineNum; 

// output formatted data log info to dataviewer and data log file
// usage in task: EXPANDED_DATA_LOG(args);
//-------------------------------------------
#define EXPANDED_DATA_LOG(code, ...) \
RFMacros::UpdateFilePointer(diagLogStream, RFMacros::logFileLineNum, RFMacros::logFilePath, RFMacros::logFileSuffix, RFMacros::logOn); \
{ \
   string message = RFMacros::TraceLogFormatted(__VA_ARGS__); \
   pDatalogger -> DLogTestMessage( code, message.c_str() ); \
   if( RFMacros::logOn ) \
   { \
      *diagLogStream << "DATA_LOG " << left << setw(35) << __FILE__ << " " << __LINE__ << ": " << message << endl; \
      ++RFMacros::logFileLineNum; \
   } \
}
//-------------------------

//------- TRACING ---------
// macro set up trace by default
// usage in task: DIAG_SETUP("RAVEN", RAVEN_DIAG_TYPE(diagType));
#define TRACE_SETUP(name, index) \
if( RFMacros::traceOn ) \
{ \
   string filepath = string(LOG_TRACE_DIR) + string(name); \
   RFMacros::TraceLogFileName(index, filepath); \
   filepath += TRACE_FILE_NAME; \
   OPEN_TRACE( filepath ); \
}

// macro open trace stream before using other tracing macros
// usage in task: OPEN_TRACE("filepath.txt");
//-------------------------------------------
#define OPEN_TRACE(filepath) \
if( RFMacros::traceOn ) \
{ \
   RFMacros::CreateTraceLogFilePath(filepath); \
   diagTraceStream = new ofstream(filepath, ofstream::out | ofstream::app); \
   RFMacros::traceFilePath = filepath; \
   RFMacros::traceFileLineNum = 0; \
   RFMacros::traceFileSuffix = 0; \
} \
if( diagTraceStream == NULL ) RFMacros::traceOn = false; \
else {RFS::SetTraceFilePointer(filepath);} 

// macro output task trace info to trace file
// usage in task: DIAG_TRACE(value);
//-------------------------------------------
#define DIAG_TRACE(var) \
UPDATE_TRACE_FILE_POINTER; \
if( RFMacros::traceOn && diagTraceStream != NULL ) \
{ \
   string temp = typeid(var).name(); \
   if( RFMacros::DiagTraceInputType(temp) ) *diagTraceStream<< "DIAG_TRACE " << __FILE__ << " " << __LINE__ /*<< " " << GetDateTimeString()*/ << ": " << var << endl; \
   else *diagTraceStream<< "DIAG_TRACE " << __FILE__ << " " << __LINE__ /*<< " " << GetDateTimeString()*/ << ": " << #var << " = " << var << endl; \
   RFMacros::UpdateTraceFileLineCounter(); \
}; 

// macro in code you append to the stream to create custome output
// usage in task: DIAG_TRACE_STREAM << "statement" << val << endl;
//-------------------------------------------
#define DIAG_TRACE_STREAM \
if( RFMacros::traceOn && diagTraceStream != NULL ) \
   RFMacros::DiagTraceStreamUpdate(), \
   *diagTraceStream << "DIAG_TRACE " << __FILE__ << " " << __LINE__ /*<< " " << GetDateTimeString()*/ << ": " 

// macro output formatted task trace info to trace file
// usage in task: DIAG_TRACE_FORMATTED(args);
//-------------------------------------------
#define DIAG_TRACE_FORMATTED(...) \
UPDATE_TRACE_FILE_POINTER; \
if( RFMacros::traceOn && diagTraceStream != NULL ) \
{ \
   *diagTraceStream << "DIAG_TRACE " << __FILE__ << " " << __LINE__ /*<< " " << GetDateTimeString()*/ << ": " << RFMacros::TraceLogFormatted(__VA_ARGS__) << endl; \
   RFMacros::UpdateTraceFileLineCounter(); \
} 

// macro
// usage
//-------------------------------------------
#define RF_DUMP_TRACE \
if(RFDumpTrace) \
{ \
int numBricks = RFDIAG.GetNumBricks(); \
*diagTraceStream << "DIAG_TRACE " << __FILE__ << " " << __LINE__ << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl; \
for( UnsignedS brickNum = 1, ravenBrick = 3 - numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick ) RFDIAG.Dump(ravenBrick); \
*diagTraceStream << "DIAG_TRACE " << __FILE__ << " " << __LINE__ << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl; \
}

// macro close trace stream
// usage in task: CLOSE_TRACE;
//-------------------------------------------
#define CLOSE_TRACE if( diagTraceStream != NULL ) {delete diagTraceStream; diagTraceStream = NULL; RFS::DelTraceFilePointer(); RFMacros::traceFileLineNum = 0; RFMacros::traceFileSuffix = 0;} 

// macro turn on driver trace
// usage in task: DRIVER_TRACE_ON; RF_DEBUG_INFO | RF_DEBUG_TRACE | RF_DEBUG_FILE
//-------------------------------------------
#define DRIVER_TRACE_ON if( RFMacros::traceOn ) RFDIAG.SetDebug( (UTL::RF_DEBUG)(RF_DEBUG_INFO | RF_DEBUG_TRACE | RF_DEBUG_FILE) ); 

// macro turn off driver trace
// usage in task: DRIVER_TRACE_OFF;
//-------------------------------------------
#define DRIVER_TRACE_OFF RFDIAG.SetDebug( RF_DEBUG_OFF ); 

// macro turn off driver trace and then turn on driver trace when get env DIAG_DRIVER_TRACE_ON
// usage in task: DRIVER_TRACE_CONDITION_ON
//-------------------------------------------
#define DRIVER_TRACE_CONDITION_ON DRIVER_TRACE_OFF; if(getenv("DIAG_DRIVER_TRACE_ON")) DRIVER_TRACE_ON; 

// macro turn off driver trace, close trace and log
// usage in task: TRACE_LOG_CLEANUP;
//-------------------------------------------
#define TRACE_LOG_CLEANUP DRIVER_TRACE_OFF; CLOSE_TRACE; CLOSE_LOG;

//-------------------------

//----- Supplement --------
#define DATA_LOG_IMPL(...) ({bool taskPassed = true; taskPassed &= pDatalogger -> DLog(__VA_ARGS__); RFMacros::DataLogAndSaveFile(taskPassed, __VA_ARGS__); taskPassed;})

#define DATA_LOG_11_ARGS(comment, numDigits, stdfRatio) if( RFMacros::logOn && diagLogStream != NULL ) *diagLogStream << internal << setw(80) << comment << setw(20) << numDigits << setw(20) << stdfRatio << endl; // data log macro for 11 arguments

#define DATA_LOG_10_ARGS(comment, numDigits) if( RFMacros::logOn && diagLogStream != NULL ) *diagLogStream << internal << setw(80) << comment << setw(20) << numDigits << endl; // data log macro for 10 arguments

#define DATA_LOG_9_ARGS(comment) if( RFMacros::logOn && diagLogStream != NULL ) *diagLogStream << internal << setw(80) << comment << endl; // data log macro for 9 arguments

#define GET_DATA_LOG_MACRO(_f1, _f2, _f3, _f4, ...) _f4 // data log macro selector

#define DATA_LOG_MACRO_SELECTOR(...) GET_DATA_LOG_MACRO(__VA_ARGS__, DATA_LOG_11_ARGS, DATA_LOG_10_ARGS, DATA_LOG_9_ARGS)  // return data log macro due to arguments amount

#define DATA_LOG_FORMAT(testINumber, pinm, value, expected, loLimit, hiLimit, displayScaling, baseUnit, ...) \
if( RFMacros::logOn && diagLogStream != NULL) *diagLogStream << left << "DATA_LOG " << setw(35) << __FILE__  << " " << setw(10) << __LINE__ << internal << setw(20) << testINumber << setw(20) << pinm << setw(20) \
<< value << setw(20) << expected << setw(20) << loLimit << setw(20) << hiLimit << setw(20) << displayScaling << setw(20) << baseUnit; \
DATA_LOG_MACRO_SELECTOR(__VA_ARGS__)(__VA_ARGS__)

// supplement macro update trace file pointer
//-------------------------------------------
#define UPDATE_TRACE_FILE_POINTER \
if( RFMacros::traceFileLineNum >= TRACE_LOG_FILE_MAX_LINE_NUM ) \
{ \
   RFMacros::UpdateFilePointer(diagTraceStream, RFMacros::traceFileLineNum, RFMacros::traceFilePath, RFMacros::traceFileSuffix, RFMacros::traceOn); \
   if( diagTraceStream != NULL ) \
   { \
      RFS::DelTraceFilePointer(); \
      RFS::SetTraceFilePointer(RFMacros::traceFilePath); \
   } \
}

//-------------------------
#endif
