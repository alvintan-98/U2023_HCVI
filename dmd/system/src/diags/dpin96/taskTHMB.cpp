//-------------------------------------------------------------------------------------------------
/**

\file    taskTHMB.cpp 
\version 0.9.1 

// Date: 04.10.2007

\author  Schröder Stefan
\brief   ABSTRACT: This file contains the wrapper classes for the THMB diags.

*/
//-------------------------------------------------------------------------------------------------


//////////////////////////////////////////////////////////////////////////////
//
// File: taskTHMB.cpp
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

#include <stdlib.h>
#include <stdio.h>
#include <string>
#include <sstream>

#include "CSCMessageDriverInterface.h"
#include "taskTHMB.h"
#include "THMBInterfaceImp.h"
#include "Util.h"
#include "UtilImpl.h"
#define DEBUG_TS
using namespace std;
using namespace csc;
using namespace CSC::DMD;
using namespace CSC::Services::THMB;


// Maximum delay time to writeReg
const double MaxDelayTime = 10.0;
// Maximum Voltage tolerance
const double MaxVoltageTol = 0.05;//0.05; // %


taskTHMBTestVersionRegister::taskTHMBTestVersionRegister()
{
}
taskTHMBTestVersionRegister::~taskTHMBTestVersionRegister()
{
}

void taskTHMBTestVersionRegister::registerTask()
{
} // registerTask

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

//-------------------------------------------------------------------------------
//------- Gets THMB software-version number and tests relevant routines ---------
//-------------------------------------------------------------------------------

/**------------------------------------------------------------------------------
\brief  shows version string if possible
\return test result constant
//------------------------------------------------------------------------------*/
bool taskTHMBTestVersionRegister::test()
{
   //stringstream sout;
   unsigned int versionInfo;
   //_______________________________________

   thmb()->getVersionInfo(versionInfo);
   msg("THMB software-version = ") << thmb()->convertVersionInfo(versionInfo) << endl;
   log(msg());

   if ( (versionInfo == 0xffff) || (versionInfo == 0x0000) )
     setFail();
   
   return result(); 
   

}

//-------------------------------------------------------------------------------
//-------- Tests of the ADC Interface Voltage and relevant routines -------------
//-------------------------------------------------------------------------------

taskTHMBTestADCInterfaceVoltage::taskTHMBTestADCInterfaceVoltage()
{
}
taskTHMBTestADCInterfaceVoltage::~taskTHMBTestADCInterfaceVoltage()
{
}

/**------------------------------------------------------------------------------
\brief  Registers the task in Diag.Controller's task repository
//------------------------------------------------------------------------------*/
void taskTHMBTestADCInterfaceVoltage::registerTask()
{
} // registerTask

/**------------------------------------------------------------------------------
\brief  Tests of the ADC Interface Voltage and relevant routines
\return test result constant
//------------------------------------------------------------------------------*/
bool taskTHMBTestADCInterfaceVoltage::test()
{
   //bool result_B =  false;
   double in0Val, in1Val, in2Val, in3Val, in4Val;
   const int inc_gain = 10;
   //_______________________________________________________________________________


   in0Val = thmb()->getADCInterfaceVoltage(IN0);
   in1Val = thmb()->getADCInterfaceVoltage(IN1);
   in2Val = thmb()->getADCInterfaceVoltage(IN2);
   in3Val = thmb()->getADCInterfaceVoltage(IN3);
   in4Val = thmb()->getADCInterfaceVoltage(IN4);


   if ( !  m_dlog->DLog(0, "IN0", in0Val, 1.2*(1 - MaxVoltageTol),  1.2*(1 + MaxVoltageTol), U_V, 0, DiagSupportLib::GetSlotNumber(), 0)) 
   {
      setFail();
   }
   if ( !  m_dlog->DLog(-inc_gain, "IN1", in0Val, 3.3*(1 - MaxVoltageTol),  3.3*(1 + MaxVoltageTol), U_V, 0, DiagSupportLib::GetSlotNumber(), 0)) 
   {
      setFail();
   }
   if ( !  m_dlog->DLog(-inc_gain, "IN4", in0Val, 5.0*(1 - MaxVoltageTol),  5.0*(1 + MaxVoltageTol), U_V, 0, DiagSupportLib::GetSlotNumber(), 0)) 
   {
      setFail();
   }
   if ( !  m_dlog->DLog(-inc_gain, "IN3", in0Val, 2.5*(1 - MaxVoltageTol),  2.5*(1 + MaxVoltageTol), U_V, 0, DiagSupportLib::GetSlotNumber(), 0)) 
   {
      setFail();
   }
   if ( !  m_dlog->DLog(-inc_gain, "IN4", in0Val, 1.8*(1 - MaxVoltageTol),  1.8*(1 + MaxVoltageTol), U_V, 0, DiagSupportLib::GetSlotNumber(), 0)) 
   {
      setFail();
   }

   return result();

} // runTask

//-------------------------------------------------------------------------------
//----------------- Tests of the Input Output connecitions ----------------------
//-------------------------------------------------------------------------------
taskTHMBTestSetInputOutput::taskTHMBTestSetInputOutput()
{

}
taskTHMBTestSetInputOutput::~taskTHMBTestSetInputOutput()
{
}
 
/**------------------------------------------------------------------------------
\brief  Registers the task in Diag.Controller's task repository
//------------------------------------------------------------------------------*/
void taskTHMBTestSetInputOutput::registerTask()
{
} // registerTask

/**------------------------------------------------------------------------------
\brief  Inpu/Output connections of the THMB board and relevant routines
\return test result constant
//------------------------------------------------------------------------------*/
bool taskTHMBTestSetInputOutput::test()
{
   unsigned int i, l;
   double singleEventRoutdelay = -1.0; // write dalay in µ seconds in setSingleEventRoutingSel
   //_______________________________________________________________________________
   newMsg();
   msg() << "start set_Input_Output_Test()." << endl;
   log(msg());
   // reset all outputs
   for(i=1; i <= (MAX_THMB_BUCKET_EVENT_NUMBER + 2);i++)
   {
      thmb()->resetOutputAt(i);
      CSCUtilImpl::DMD_wait(10.0e-3);
      //cout << "0 " ;
      thmb()->resetInputAt(i);
      CSCUtilImpl::DMD_wait(10.0e-3);
   }
   
/*#ifdef DEBUG
   cout << endl;
   cout << endl;
   cout << "printEventInputs();" << endl;
   cout << endl;
   printEventInputs();
   cout << endl;
   cout << endl;
   printEventOutputs();
   cout << endl;
   cout << endl;
#endif*/
   // All intputs 1 for walking 1
   for(i=1; i <= (MAX_THMB_BUCKET_EVENT_NUMBER + 2);i++)
   {
      // set input at 1 and reset others to 0 if there is no signal comming in
      thmb()->setInputAt(i);
      
      // print all in signals
      bool res = false;
      newMsg();
      for(l = 1; l<= (MAX_THMB_BUCKET_EVENT_NUMBER + 2); l++)
      {
         res = thmb()->getEventInReadback(l);
         msg()   << setw(2) << ((res)?"1":"0");
      }
      
      
      // look ap debug port i if there is a signal
      if (thmb()->getEventInReadback(i))
      {
         // connect inport i to outport i
         res = thmb()->setSingleEventRoutingSel(i,i,false,false,singleEventRoutdelay);
         if (not thmb()->getEventOutReadback(i) or not res)
         {
            setFail();
            msg() << " FAIL"<< endl;
            log(msg(), LOG_FAIL);
         }
         else
         {
            msg()  << setw(2) << " ok" << endl;
            log(msg(), LOG_PASS);
         }

         // reset outport at i
         thmb()->resetOutputAt(i);
      }
      else
      {
         setFail();
      }
            
      thmb()->resetInputAt(i);

      CSCUtilImpl::DMD_wait(10.0e-3);

   }


   return result();
   
} // runTask

