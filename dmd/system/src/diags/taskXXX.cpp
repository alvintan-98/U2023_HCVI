//////////////////////////////////////////////////////////////////////////////
//
// File: taskXXX.cpp
//
// Copy this file with another name (by replacing XXX with short task name)
// to add a new task to task (.so) library.
// Replace also all "XXX" below in this file.
// Do the same tith taskXXX.h.
// Change sample implenetation of RegisterTask() and RunTask() functions
// according to new task needs.
// Add this file to appropriate task library makefile.
// Do not forget to add AddTask(new taskYouTask); call to OnLoadLibrary()
// function in initYourLibrary.cpp file.
//
//////////////////////////////////////////////////////////////////////////////

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>

#include "taskXXX.h"

using namespace std;

void
taskXXX::RegisterTask()
{
    // First register the task in Diag.Controller's task repository
    
    // Parameters used:
    // 1) "XXX" is the human readable task name (replace it with a proper name)
    // 2) the task type, either keTSKTYPE_CALIBRATION, 
    // keTSKTYPE_DIAGNOSTICS or keTSKTYPE_VERIFICATION. Do not use other values for 1st version.
    // 3) "11111" stands for task serial number
    // 4) "012" stands for task revision number
    // 5) The last parameter is a short description of the task
    Register("XXX", keTSKTYPE_CALIBRATION, "11111", "012", 
                            "Put here a short task description");

    // Then declare target instrument type (in this example - "DPIN96").
    // For this version use single call. Multiple targets are not supported yet.
    DeclareTargetType(csc::keInstrumentType_DPin96);

    // Attention! Not implemented in current version
//    // Declare dependencies from other tasks
//    DeclareDependency("Task 1");
//    DeclareDependency("Task 2");
//    DeclareDependency("Task 3");
}

////////////////////////////////////////////////////////////////////////////////
// The main requirements and recommendations of task run implementation:
// 
//  1. Task must start and finish in RunTask() function
//
//  2. The following information is ready to ask from Diag.Controller:
//
//      bool GetTargetLocation(int* piModule, int* piSlot);
//
//	    bool GetStringParameter(const char* szParameterName, std::string& str);
//	    bool GetIntParameter(const char* szParameterName, int* piPtr);
//	    bool GetFloatParameter(const char* szParameterName, double* pfPtr);
//                      return FALSE if parameter not found.
//
//  3.  Use LogMessage() and Trace() to inform the user about what you need
//      usage:
//
//          LogMessage(const char* szMessage, int logLevel, int flag = 0);
//      , where "logLevel" is one of the keDCLOG_PASS, keDCLOG_FAIL or keDCLOG_ALL
//      and "flag" is 0 or (|)-ed combination of keLF_AddTimeStump and keLF_AddNewLine
//
//          Trace(const char* szText, int traceLevel);
//      , where "logLevel" is the combination of keDCTRACE_VERBOSE, 
//      keDCTRACE_EXPANDED, keDCTRACE_MODERATE or keDCTRACE_TERSE.
//      You may use keDCTRACE_ALL for combinations of all.
//
//  4.  You have to return from RunTask() with one of the following values:
//          keTR_PASSED  - if whole task has passed;
//          keTR_FAILED  - if whole task has failed;
//          keTR_ABORTED - if the task has been interrupted;
//
//  5.  After EACH measurement (Important!) you have to call:
//
//          int ReportMsrmntResult(int result);
//
//      and pass the measurement result (keTR_PASSED or keTR_FAILED) to DiagController.
//      Check return value. If it is:
//          keCMD_REPEAT_MEASUREMENT - keep making that measurement until return value is changed.
//          keCMD_STOP  -  put the hardware in safe state and return with keTR_ABORTED;
//          keCMD_CONTINUE - proceed with next measurement;
//
//      (Andranik - may be we don't need this paragraph here?)
//      ReportMsrmntResult() is used by DiagController to provide the following features:
//          - pause/continue
//          - pause on PASS, FAIL or both
//          - repeating the measurement in case of pause on Pass/Fail
//          - loop on PASS, FAIL or both
//          - terminating the task by User
//          - terminating the task after specified number of Fails
//
//  6.  Task has to call ReportMsrmntResult frequently enough.
//      If, anyway, for some reason, this is inconvenient then call:
//
//          int CheckState();
//
//      Check return values and react on:
//          keCMD_STOP  -  put the hardware in safe state and return with keTR_ABORTED;
//          keCMD_CONTINUE - continue your job;
//
//  7.  If you need to ask the User for commit then call:
//
//          int AskCommit(const char* szMessage);
//
//      The szMessage you provide would be shown to the User when asked for response.
//      Check return value against:
//          keCommit_NOTCOMMIT      - not commit
//          keCommit_COMMIT         - commit
//          keCommit_COMMIT_ON_PASS - commit only if passed
//          keCommit_CANCEL - put the hardware in safe state and return with keTR_ABORTED;
//
//
//
//  Below is a demo/debug example of RunTask() function which you are not 
//  obliged to follow.
//

int
taskXXX::RunTask()
{
   char buf[500];

   Trace(GetName(), keDCTRACE_TERSE);
   Trace("\nStarting the test:\n", keDCTRACE_ALL);

   // Get Module and Slot of the board being tested
   int iModule, iSlot;
   if(!GetTargetLocation(&iModule, &iSlot))
   {
       // React on missing module/slot information (theoretically, this cannot happen)
       Trace("No module/slot information provided.\n", keDCTRACE_ALL);
       return keTR_ABORTED;
   }

   // Get parameters (examples)
   string str;
   int intParam;
   double floatParam;
   if(!GetStringParameter("My parameter 1", str)
       || !GetIntParameter("Parameter 2", &intParam)
       || !GetFloatParameter("Parameter 3", &floatParam))
   {
       // react on missing parameters here
   }

   // This is an example of log message with timestump 
   // AND newline added at the end.
   // NOTE: Usage of trailing '\n' is more preferable, than using 
   // keLF_AddNewLine flag.
   LogMessage("An example of log message with timestump and newline", 
                keDCLOG_ALL, keLF_AddTimeStump | keLF_AddNewLine);

   // Start making 100 measurements
   for (int i = 0; i < 100; i++) 
   {
       // Suppose we are making measurement
       sprintf(buf, "Making measurement %d\n", i+1);
       Trace(buf, keDCTRACE_ALL);

       int msrResult;
       // Simulate some measurement results
       // (each 20-th failed)
       if (i%20 != 0)
       {
          msrResult = keDCLOG_FAIL;
          strcpy(buf, "*FAIL*\n");
       }
       else 
       {
          msrResult = keDCLOG_PASS;
          strcpy(buf, " PASS \n");
       }
       // we used keDCLOG_FAIL and keDCLOG_PASS just as a simple
       // way to indicate the result. Just to use ready values.

       // --- BJW, 2005-03-07
       // Changed DCLOG_ALL to a variable
       LogMessage(buf, msrResult);


       //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	   // TODO: Suppose we made our measurement here
	   //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

       // Report measurement result to Diag Controller Server.
       // In case of "Pause on Pass(Fail)" DC Server would return from that 
       // function only after the User pressed "Continue" or "Abort" button 
       // (return values in that case would be keCMD_CONTINUE or keCMD_STOP.)
       // In case of "Loop on Pass(Fail)" (which is processed in DC server) or
       // if the User chooses "Repeat" in "Pause on Pass(Fail)" case the return 
       // value would be keCMD_REPEAT_MEASUREMENT.
       int ret = ReportMsrmntResult((msrResult == keDCLOG_PASS)? keTR_PASSED : keTR_FAILED);
       if (ret == keCMD_REPEAT_MEASUREMENT) 
       {
           // Repeat last measurement ("Repeat" on "Pause on pass/fail" 
           // or "Loop on pass/fail")
           i--;
           Trace("Repeating the measurement\n", keDCTRACE_TERSE);

           continue;
       }
       else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) 
       {
           str = GetName();
           str += " Interrupted by User\n";
           Trace( str.c_str(), keDCTRACE_ALL);

           // TODO: Put the tester in a safe state and...
           return keTR_ABORTED;
       }
   }

    // If you need to ask for a commitment do it as in the following example
    //======================================================================

    Trace("Requesting commit...\n", keDCTRACE_ALL);
    // A dialog would be shown to the User. The function returns after 
    // the User closes dialog by pressing "Commit", "Not commit", 
    // "Commit on pass" or "Stop task" buton.
    // The result is saved in 'commit' variable.
    // This feature is typically used in a calibration task.
    int commit = AskCommit("Place here the commit text which would appear in GUI dialog to the User");

    switch (commit) 
    {
        case keCommit_NOTCOMMIT:    
                LogMessage("Commit rejected\n", keDCLOG_ALL);
                break;
        case keCommit_COMMIT:
                LogMessage("Commit confirmed\n", keDCLOG_ALL);
                break;
        case keCommit_COMMIT_ON_PASS:
                LogMessage("Commit confirmed only if passed\n", keDCLOG_ALL);
                break;
        case keCommit_CANCEL:
                str = GetName();
                str += " Interrupted by User\n";
                Trace( str.c_str(), keDCTRACE_ALL);

                // TODO: Put the tester in a safe state and...
                return keTR_ABORTED;
        default:
                // Theoretically impossible:
            LogMessage("Unknown commit command received\n", keDCLOG_ALL);
    }


   // All measurements have been done
   // Decide what to return Pass or Fail and...

   return keTR_FAILED; // or keTR_PASSED
}

