#pragma once
#ifndef __TASK_BASE__H__
#define __TASK_BASE__H__


//////////////////////////////////////////////////////////////////////////////////
/// \file dcTaskBase.h
/// \brief contains definitions of CTakBase - the base class for SMC interface
///
/// The header file for CTakBase SMC interface wrapper class. 
/// \n See \ref pgTaskManual1 "Creating SMC Task Code" for usage
//////////////////////////////////////////////////////////////////////////////////

#include "dcInterfaceDef.h"

#include <sstream>
#include <stdarg.h>
#include "CSCInstrumentTypes.h"
#include <string>

#include "genericDlog.h"
#include "UDSDiagSupport.h"

#include <cstring>
#include <cstdio>
#include <cstdlib>

using namespace DCV;

/// \brief A pure virtual base class each task uses for communications with SMC shell.
/// 
/// 
/// CTaskBase is a virtual base class for all tasks' interfaces.
///  
///  To add a new task to a task library a new class has to be derived from CTaskBase and 
///  the following pure virtual functions \a must be overridden:\n
///     - registerTask() \n
///     - runTask()
///
///  Use CTaskBase member functions to communicate with System Maintenance Controller (SMC)
class CTaskBase
{
protected:
//  static IDCDataGeneral   m_IDCDataGeneral;

#ifndef HIDE_FROM_DOXYGEN
// For internal use only. Do not use these members.
    char                    m_szName[256];
    teDcTaskType            m_type; // keTSKTYPE_??? values defined in "dcInterfaceDef.h"
public:
    void*                   m_hTask;
#endif // HIDE_FROM_DOXYGEN
	DCV::GenericDlog *m_dlog; // declare m_dlog only in the "most basic" base class
public:
/// \name Constructor / Destructor
//@{
    CTaskBase() { 
		m_szName[0] = '\0';  
		m_hTask = NULL;
		// SPR131372 - Create m_dlog only in the "most basic" base class
		m_dlog = new DCV::GenericDlog();
	}
    virtual ~CTaskBase() {
		// SPR131372 - Delete m_dlog only in the "most basic" base class
		// If this crashes, remove the redundant delete in the derived class.
		delete m_dlog;
		m_dlog = NULL;
	}
//@}

/// \name Pure virtual functions.
/// The following two pure virtual functions MUST be overridden by derived class. \n
/// See \ref pgTaskManual1 "Creating SMC Task code" for how to do it
//@{
    virtual void registerTask() = 0;
    virtual int runTask() = 0;
//@}

//  ----------------------------------------------------------------------------------------------
/// \anchor tskBsGrpRegister
/// 
/// \name Functions to be used in registerTask().
/// The functions from this section should be called ONLY during overridden registerTask() call.
/// In general all functions from OTHER sections should be called ONLY during runTask() 
/// function call unless specially stated the opposite. See an example of usage \ref step2 "here". 
//  ==============================================================================================
//@{

    /// Introduces the task to SMC

    /// This function should be the first SMC interface function called from overridden registerTask().
    /// Only after registering itself the task is recognized by SMC.
    /// \param szName - the name of the task. Should be \e exactly the same as used in the task hierarchy definition file (dcTasTree.xml)
    /// \param type - the type of the task
    /// \param szSerialNumber - the serial number (as text string). Currently it is advised to use 
    /// ((std::string(__FILE__) + std::string(__func__)).c_str()
    /// \param szRevisionNumber - the revision number (as text string)
    /// \param szDescription - a short description which will appear to the User in SMC GUI.
    /// \note This function should be called \e only from overridden registerTask() and \e only \e once ! 
    void Register(const char* szName, teDcTaskType type, const char* szSerialNumber, const char* szRevisionNumber, const char* szDescription)
         { strcpy(m_szName, szName); m_type = type; }
            //g_IDCDataGeneral.Register(this, szName, type, szSerialNumber, szRevisionNumber, szDescription); }

    /// Informs SMC about which instrument the task is going to work.

    /// Current version of SMC allows the task to declare only single target. So, this function should be called only once for each task.
    /// \param idTarget - a target instrument ID according csc::teIstrumentType from \e $DMD/include/common/CSCInstrumentTypes.h
    /// \note This function should be called \e only from overridden registerTask()!
			void DeclareTargetType(int idTarget) {}//return g_IDCDataGeneral.DeclareTargetType(this, idTarget); }


    /// you can assign an attribute to the task for filtering purposes.

    /// After you assign an attribute to the task the User will be able to filter your task in the GUI by
    /// \b szAttributeName having \b szAttributeValue. See an \ref exAttrib "example of usage here".
    /// Attributes can be assigned to the tasks also from task hierarchy definition file (\e dcTaskTree.xml)
    /// \param szAttributeName - the attribute name.
    /// \param szAttributeValue - the attribute value.
    /// \note This function should be called \e only from overridden registerTask()!
    void AssignTaskAttribute(const char* szAttributeName, const char* szAttributeValue)
	{ return; }//g_IDCDataGeneral.AssignTaskAttribute( this, szAttributeName, szAttributeValue);  }

    
    /// Informs SMC that the task does not support flow control protocol.

    /// SMC manages task flow by allowing the User to choose among different flow scenarios as well
    /// as to pause/continue/stop currently running task. See ReportMsrmntResult() and CheckState() functions
    /// descriptions for more info. It is highly advised for each task to support it. However if the task calls none
    /// of these functions by some reason it should inform SMC about it by calling this function.
    /// \note This function should be called \e only from overridden registerTask()!
    void DisableFlowControl() { return; }//return g_IDCDataGeneral.SetSupportedFeatures(this, 0); }

    /// allows to disable another task in SMC GUI.

    /// Call this function to disable (ghost) another task in the GUI. The disabled task 
    /// will appear inactive (grayed) in the SMC task tree and the User will not be able to select it.\n
    /// It is also ok for a task to call DisableTask() for itself.
    /// \param szNameOfTaskToDisable - the name of the task to disable. If SMC finds
    /// the task with given name it will disable it.
    /// \note This function should be called \e only from overridden registerTask()!
    void DisableTask(const char* szNameOfTaskToDisable)
	{return; }// return g_IDCDataGeneral.DisableTask(this, szNameOfTaskToDisable);  }

#ifndef HIDE_FROM_DOXYGEN
    // Call this function to declare all parameters the task is going to ask from smc later
    // when the task runs. This will enable SMC for parameter completeness checking before 
    // running the task. 
    // ATTENTION! Not used currently.
    void DeclareParameter(const char* szFullParameterPath) 
	{ return; }// return g_IDCDataGeneral.DeclareParameter(this, szFullParameterPath); }
#endif

//@}


//       --------------------
/// \name Data log functions
/// Data log functions are used for conditional output into SMC log output window.
//       ====================
//@{

    /// Conditional output of log text

    /// This function provides filtered log text output to SMC log output window and (if selected by the User)
    /// also to a log file. 
    /// \param szMessage - the message text to output
    /// \param logLevel - the log level - one of the keDCLOG_*** values (See \ref teDcLogLevel in \a dcInterfaceDef.h). It allows SMC to filter logs according internal settings. (see GetCurrentLogFilter())
    /// \param flags - can be an "or"-ed combination with '|' of keLF_*** values (see \ref teLogFlag in \a dcInterfaceDef.h) 
    void LogMessage(const char* szMessage, int logLevel, int flags = 0)
       { 
		   m_dlog->DLogTestMessage(1,szMessage);
		   //g_IDCDataGeneral.LogMessage(m_hTask, szMessage, logLevel, flags); 
	   }

    /// stringstream version of the LogMessage() function above.

    /// \anchor StrStrmSample This wrapper function allows clients to call LogMessage()
    /// with a \b stringstream instead of a \b const \b char*. \n
    /// Usage example: \code
    ///       int dataRead, dataExpected;
    ///        . . . . .
    ///       // Get your 'dataRead' and 'dataEexpected'
    ///        . . . . .
    ///       std::stringstream strStrm;
    ///       strStrm << "  0x" << std::setw(5) << setfill('') << hex << dataRead;
    ///       strStrm << "  0x" << std::setw(5) << setfill('') << hex << dataEexpected;
    /// 
    ///       bool bFailed = false;
    ///       if(dataRead != dataEexpected)
    ///       {
    ///           strStrm << "  *FAIL*  ";
    ///           bFailed = true;            
    ///       }
    /// 
    ///       strStrm << std::endl;
    /// 
    ///       LogMessage(strStrm, bFailed ? keDCLOG_FAIL : keDCLOG_PASS);
    /// \endcode
    void LogMessage(std::stringstream& ssMessage, int logLevel, int flags = 0)
        {
            LogMessage(ssMessage.str().c_str(), logLevel, flags);
            // Clear the string-stream, so additional datalog writes to not append
            // to the previous one.
            ssMessage.clear();
            ssMessage.str("");
        }

	/// Print test message to Datalog stream.
	/// Overloaded version of LogMessage which has interface similar to DLogTestMessage's interface
	/// but accept std::stringsream instead of const char*.
	/// WARNING : After logging this function clears stringstream's string buffer content.
	void LogMessage(const int verbose, std::stringstream& ssMessage){
		m_dlog->DLogTestMessage(verbose, ssMessage.str().c_str());

		ssMessage.clear();
        ssMessage.str("");
	}

	/// Print fail message to Datalog stream.
	/// This function has almost same interface as DLogFailMessage but 
	/// accept std::stringsream instead of const char*.
    /// WARNING : After logging this function clears stringstream's string buffer content.
	void LogFail(int slot,
				 int channel,
				 int testId,
				 const char *testname,
				 std::stringstream& ssMessage
				 ){
		m_dlog->DLogFailMessage(slot, channel, testId, testname, ssMessage.str().c_str());

		ssMessage.clear();
        ssMessage.str("");
	}

    /// Conditional trace output in SMC

    /// This function provides filtered trace output to SMC log output window and (if selected)
    /// to a log file.
    /// \param szText - the message text to output
    /// \param traceLevel - the trace level - one of the keDCTRACE_*** values (See \ref teDcTraceLevel in \a dcInterfaceDef.h). It allows SMC to filter outputs according internal settings. (see GetCurrentTraceFilter())
    /// \param flags - can be an "|"-ed combination of keLF_*** values (see \ref teLogFlag in \a dcInterfaceDef.h) 
    void Trace(const char* szText, int traceLevel, int flags=0)  
        { 
			m_dlog->DLogTestMessage(1,szText);
			//g_IDCDataGeneral.Trace(m_hTask, szText, traceLevel, flags); 
		}

    /// stringstream version of the Trace() function above.

    /// This alternate interface allows clients to call Trace() with a stringstream instead of a "char *".
    /// If you prefer create data using a stream output '>' you can use this version.
    /// See \ref StrStrmSample "LogMessage() function description" for example.
    void Trace(std::stringstream& ssText, int traceLevel, int flags=0)  
        {
           Trace(ssText.str().c_str(), traceLevel, flags);
           // Clear the string-stream, so additional datalog writes to not
           // append to the previous one.
           ssText.clear();
           ssText.str("");
        }

    /// Sets header of the table which is repeated after each \a \b nLinesCount lines

    /// Sets \a szHeaderString as a header string which will be repeatedly printed after 
    /// each \a nLinesCount call to LogMessage(). \a nLinesCount should be positive.
    /// Call with \a szHeaderString = \b "" or \b NULL to set no header string (switch off previously set header).
    /// Useful for outputting long tables. Does not affect trace output
    /// \param szHeaderString - the header string text. An empty string or NULL will turn datalog header off.
    /// \param nLinesCount - a number of lines after which header string should be printed to logs again
    /// \note This function has no effect on Trace() outputs!
    void SetDatalogHeaders(const char* szHeaderString, int nLinesCount)
	{}// g_IDCDataGeneral.SetDatalogHeaders(m_hTask, szHeaderString, nLinesCount); }

    /// A version of SetDatalogHeaders() with \a std::stringstream instead of \a char*.

    /// If you prefer create data using stream output '>' you can use this version.
    /// See \ref StrStrmSample "LogMessage() function description" for an example.
    void SetDatalogHeaders(std::stringstream& ssHeader, int nLinesCount)
      { 
        //g_IDCDataGeneral.SetDatalogHeaders(m_hTask, ssHeader.str().c_str(), nLinesCount); 
        //ssHeader.clear();
        //ssHeader.str("");
      }

    /// Returns current SMC settings of the Log filter affecting LogMessage() outputs.

    /// Useful to avoid extra data retrieving and formatting work in case if it is not 
    /// going to be displayed because of the User choice.
    int GetCurrentLogFilter()
	{ return 0;} //return g_IDCDataGeneral.GetCurrentLogFilter(m_hTask); }

    /// Returns current SMC settings of the Trace filter, affecting Trace() outputs. 

    /// Useful to avoid extra data retrieving and formatting work in case if it is not 
    /// going to be displayed because of the User choice.
    int GetCurrentTraceFilter()
	{ return 0;} //return g_IDCDataGeneral.GetCurrentTraceFilter(m_hTask); }

#ifndef HIDE_FROM_DOXYGEN
    // You do not need to use this function in tasks
    // Adapted from dlg_hdr() in temp_datalog.cpp, 2005-JUL-05, BJW.
    int spe_dlg_hdr(unsigned int /*txt_flags*/, const char *fmt, ...)
        {
            //int rtn;
            char txt[4096];
            va_list vaList;

            // Format the message into a big buffer. There's no way to limit
            // the output of vsprintf so use a big one to ensure it won't
            // overrun.
            va_start(vaList, fmt);
            /*rtn =*/ vsprintf(txt, fmt, vaList);
            va_end(vaList);

            // Do Not truncate for Diamond.  BJW, 2005-03-23.
            #if 0
            if (rtn > 70)
                strcpy(txt + 70, "...");
            #endif

            strcat(txt, "\n");     // BJW, 2005-03-24

            //LogMessage(txt, keDCLOG_ALL);
            Trace(txt, keDCTRACE_ALL);

            return 0;
        }
#endif // HIDE_FROM_DOXYGEN

//@}

/// \name Flow control / statistics support functions
/// These functions help the task to provide the support of various run options 
/// available to the User from SMC.
//       =============================================
//@{

    /// provides SMC with measurements statistics data and used for task flow control.

    /// This function provides the following task flow control features:
    ///   - \b "pause/continue" (the function doesn't return until pause state is exited)
    ///   - \b "pause on PASS, FAIL or both" (the function doesn't return until pause state is exited)
    ///   - repeating the measurement bu the User's choice when SMC is in paused state (keCMD_REPEAT_MEASUREMENT is returned)
    ///   - \b "loop on PASS, FAIL" or both (keCMD_REPEAT_MEASUREMENT is returned when necessary)
    ///   - terminating the task by the User (keCMD_STOP is returned)
    ///   - terminating the task after User-specified number of fails (if set) (keCMD_MAX_FAIL is returned)
    /// 
    /// \param result - the result of the intermediate measurement keTR_PASSED or keTR_FAILED
    /// 
    /// \return
    ///   The task should react on the returned value by the following:\n
    ///   \ref keCMD_REPEAT_MEASUREMENT - repeat last measurement.\n
    ///   \ref keCMD_STOP  -  put the hardware in safe state and return from runTask() function with \ref keTR_ABORTED.\n
    ///   \ref keCMD_CONTINUE - proceed with the next measurement.
    ///   \ref keCMD_MAX_FAIL - depends on your task. Most common way is to return immediately with keTR_FAILED.
    teDcState ReportMsrmntResult(teTaskResult result) 
        { return DiagSupportLib::DiagUserReset() ? keCMD_STOP : keCMD_CONTINUE; }

    /// an alternate task flow control support function.

    /// This function is used istead of ReportMsrmntResult() in specific tasks, which make 
    /// no intermediate measurements at all or for special cases when an expected time gap 
    /// between ReportMsrmntResult() calls is long (more than half a second, for instance). 
    /// Calling this function is necessary to support timely reaction on Pause/Continue and 
    /// Stop commands if the User choses.
    /// If task is paused, the function returns only after Continue or Stop is selected by the User.
    /// 
    /// \return
    ///   \ref keCMD_CONTINUE - proceed with the next step of your task.\n
    ///   \ref keCMD_STOP  -  put the hardware in safe state and return from runTask() function with \ref keTR_ABORTED.\n
    teDcState CheckState()  
	    { return DiagSupportLib::DiagUserReset() ? keCMD_STOP : keCMD_CONTINUE; }
//@}

/// \name User interactive interface functions
/// These functions allow to get an input from the User by showing him a dialog
/// and asking for a simple choice.
//       ======================================
//@{
    /// For \b "Commit", \b "No commit", \b "Always commit", \b "Commit on pass" features.

    /// In GUI mode shows a dialog with above mentioned buttons to the User asking to choose.
    /// \param szMessage - message to show in the dialog.
    /// \return Returns one of the \ref teDcCommitResult values.
    teDcCommitResult AskCommit(const char* szMessage) 
	{ return teDcCommitResult (0); }//return g_IDCDataGeneral.AskCommit(m_hTask, szMessage); }

    /// used to get an input from the User

    /// With this function you can make SMC ask a question to the User and get an answer if interactive
    /// mode is on. 
    /// \param szQuestion - the message to be shown to the User in the dialog
    /// \param type - the type of expected input answers. Can be keDlgType_OK, keDlgType_YESNO, keDlgType_OKCANCEL or keDlgType_YESNOCANCEL
    /// \param defaultAnswer - the default answer offered. This value will be returned also if SMC is called in non-interactive command line mode.
    /// \return The possible answer values are keDC_OK, keDC_YES, keDC_NO, keDC_CANCEL (see \ref teDcAnswer)
    //teDcAnswer GetAnswer(const char* szQuestion, teDcAnswerChoice type, teDcAnswer defaultAnswer) 
    //    { return (teDcAnswer)g_IDCDataGeneral.GetAnswer(m_hTask, szQuestion, type, defaultAnswer); }

	//  poiter to function, used to call implemetation of "GetAnswer" in the file
	//  /vobs/idrivers/system/dmd_system/dmd_dcv_task.cpp
	//  this static variable is declared in the /vobs/dmd/system//src/diags/common/dcTaskBase.cpp
	static teDcAnswer (*m_getAnswer)(const char* szQuestion, teDcAnswerChoice type, teDcAnswer defaultAnswer) ;
		
	// Initiate pointer to function. Called from /vobs/idrivers/system/dmd_system//dmd_dcv_task.cpp
	void  SetGetAnswer(teDcAnswer (*func)(const char* szQuestion, teDcAnswerChoice type, teDcAnswer defaultAnswer))
	{
		m_getAnswer = func;
	}
	
	// Calling implemetation funcionn using poiter to function.
	teDcAnswer GetAnswer(const char* szQuestion, teDcAnswerChoice type, teDcAnswer defaultAnswer)
	{
		return (m_getAnswer)(szQuestion, type, defaultAnswer);
	}
		
    /// used to show conditional dialog to the User

    /// This function is very similar to GetAnswer() above, but the dialogs are shown to the user in a special way
    /// defined by 'flag' parameter (see teDcAnswerExFlag enumerated values in dcInterfaceDef.h).
    /// \param szQuestion - the message to be shown to the User in the dialog
    /// \param type - the type of expected input answers. Can be keDlgType_OK, keDlgType_YESNO, keDlgType_OKCANCEL or keDlgType_YESNOCANCEL
    /// \param defaultAnswer - the default answer offered. This value will be returned also if SMC is called in non-interactive command line mode.
    /// \param flag - The condition flag. Currently only two values are available:
    ///  - keDlgEx_REGULAR - (==0) this will do the same as when if you call the regular GetAnswer() function.
    ///  - keDlgEx_ONCEPERSESSION - the dialog will be shown to the User only at the first call during run session.
    /// Within one session if called again the function would not show the dialog to the User, but immediately return with the 
    /// value chosen by the User during the first call.
    /// \param questionID - a pozitive integer ID of the dialog. Should be unique within the task's runTask() function scope.\n
    /// If different tasks call this function with the same \a qestionID the dialogs will be different and always appear to the user.
    /// But if this function is called with the same \a qestionID two or more times during the same runTask() function 
    /// then only the first call will cause the dialog to be shown to the user if \a flag is keDlgEx_ONCEPERSESSION. 
    /// All other calls will return the answer chosen by the User during the first call without asking him/her again.\n
    /// So, if you want to ask several different questions to the User and want all of them appear 
    /// just once per session you can simply do it like this:
    /// \code
    /// 
    ///      int idQuestion = 1;
    ///      . . . . .
    ///      GetAnswerEx(..., idQuestion++);  
    ///      . . . . .
    ///      GetAnswerEx(..., idQuestion++);   // Call as many times as you need to.
    ///      . . . . . 
    /// \endcode
    /// \return See GetAnswer() for description. 
    /// \note In non-interactive batch (i.e. command line) mode this function returns immediately the value of \a defaultAnswer parameter.
    teDcAnswer GetAnswerEx(const char* szQuestion, teDcAnswerChoice type, teDcAnswer defaultAnswer, 
                                  int questionID, int flag = keDlgEx_ONCEPERSESSION) 
	{ return (teDcAnswer)0; }//g_IDCDataGeneral.GetAnswerEx(m_hTask, szQuestion, type, defaultAnswer, questionID, flag, 0); }

    /// used to ask a text input from the User

    /// This function shows a dialog asking for the user to enter a string. If necessary, the \a questionID and \a flag
    /// parameters can be used to ask this string only once per session the same way as in GetAnswerEx(). Leave default
    /// values if you don't want to use that feature.
    /// \param szQuestion - the message to be shown to the User in the dialog
    /// \param szDefaultAnswer - the default answer offered. This value will be returned also if SMC is called in non-interactive command line mode.
    /// \param questionID - usually 0. A runTask function scope unique pozitive integer ID of the dialog if you want it to appear only once per session.
    /// \param flag - The condition flag. See GetAnswer() for description.\n
    /// Here a a few examples of how to use this function:
    /// \code
    ///      // Simplest use:
    ///      char* szUserName = GetTextAnswer("What is your name?");
    /// 
    ///      // Suggest some default string
    ///      char* szWeird = GetTextAnswer("Are you drinking petrol?", "Mmm... Usually no!");
    ///
    ///      // Ask for a string input only once per session
    ///      int idQuestion = 1;
    ///      char* szName GetTextAnswerEx("Tell me your name and I'll remember it", "", 1, keDlgEx_ONCEPERSESSION);  
    ///
    /// \endcode
    /// \return the text entered by the User (the pointer is valid until end of the whole task session) or an empty string if the user presed Cancel. 
    /// \note In non-interactive batch (i.e. command line) mode this function returns immediately the value of \a szDefaultAnswer parameter.
    const char* GetTextFromUser(const char* szQuestion, const char* szDefaultAnswer = "", int questionID = 0, int flag = keDlgEx_REGULAR)
	{ return ""; }// return g_IDCDataGeneral.GetTextFromUser(m_hTask, szQuestion, szDefaultAnswer, questionID, flag, 0); }
//@}

/// \name Data and status requesting functions
/// With these functions you can acquire various information from SMC. Most of these functions can be called
/// also during registerTask() function call.
//       ======================================
//@{
    /// \return the Part Number for the board at given slot \n
    /// Returns an empty string if board not found
    const char *GetPartNumber(int idSlot) {
        return ""; //g_IDCDataGeneral.GetPartNumber(idSlot);
	}

    /// \return \a true if board at given \a slot is DPin96 and it is the first DPin96 board 
    /// in current tester configuration
    bool IsDpin96First(int idSlot)
	{return 1;}
//        {  return (1 == g_IDCDataGeneral.GetOrderOfBoardType(m_hTask, idSlot, csc::keInstrumentType_DPin96)); }

    /// \return 1-based order of requested slot board among other \a 'type' boards in current configuration \n
    ///         0 in case of an error  (i.e if no single board of \a 'type' found, 
    /// board at given slot is not one of a \a 'type', no configuration loaded at all, etc.)
    int GetOrderOfBoardType(int idSlot, csc::teInstrumentType type)
	{ return 0;}// g_IDCDataGeneral.GetOrderOfBoardType(m_hTask, idSlot, type); }

    /// \return returns the Serial Number for the board at given slot \n
    /// Returns an empty string if board not found
    const char* GetSerialNumber(int idSlot)
        {  //return g_IDCDataGeneral.GetSerialNumber(idSlot); 
		return "";
	}

    /// Call this function from runTask() body to get slot of the board currently tested.
    bool GetTargetLocation(int *piSlotID) 
	{ return true; }// return g_IDCDataGeneral.GetTargetLocation(m_hTask, piSlotID); }

#ifndef HIDE_FROM_DOXYGEN
    // Deprecated. Created for compatibility with old version only.
    bool GetTargetLocation(std::string& strSlot)
        {
			return true;
 /*
			int m, s; 
            if(g_IDCDataGeneral.GetTargetLocation(m_hTask, &s)) 
            {
                char buf[256];
                sprintf(buf, "%d", s);
                strSlot = buf;
                return true;
            } 
            return false; 
*/			
        }
#endif // HIDE_FROM_DOXYGEN

    /// For the period sweeping feature.

    /// SMC may use period sweeping feature. That means, that it sweeps a period value. 
    /// The task can ask current period value from SMC by calling GetCurrentPeriod() .
    /// \return current positive period value (in picoseconds)
    /// or -1 if period sweeping is currently disabled.
    /// \note This function should be called only during overridden runTask() call.
    int GetCurrentPeriod()
	{  return 0; }//return g_IDCDataGeneral.GetCurrentPeriod(m_hTask);  }

    /// With this function you can determine if SMC is running in interactive GUI mode or command-line (batch) mode.
    /// \note This function can be called from either registerTask() or runTask() bodies.
    bool IsInteractiveMode()
	{ return true; }//return g_IDCDataGeneral.IsInteractiveMode(m_hTask);  }
    
    /// \return if task chain loops or task repeats are used in smc then returns current task call's loop and repeat
    /// (zero-based). \a pCurrTaskChainLoop or \a pCurrTaskRepeat may be NULL if you are not interested in.
    bool GetCurrentLoop(int* pCurrTaskChainLoop, int* pCurrTaskRepeat)
	{return 1;}
          //{ return g_IDCDataGeneral.GetCurrentLoop(m_hTask, pCurrTaskChainLoop, pCurrTaskRepeat); }

    /// Gets current user choice of task chain loops and task repeats.
    /// \a pTotalTaskChainLoopNmb or \a pTotalCurrTaskRepeatNmb can be NULL if you are not interested in.
    bool GetTotalLoopsNmb(int* pTotalTaskChainLoopNmb, int* pTotalCurrTaskRepeatNmb)
	{return 1;}
        //  { return g_IDCDataGeneral.GetTotalLoopsNmb(m_hTask, pTotalTaskChainLoopNmb, pTotalCurrTaskRepeatNmb); }

    /// \return \a true if the task is called from special inhouse built version of SMC 
    bool IsInternalVersion()
	{ return true;}//return g_IDCDataGeneral.IsInternalVersion(m_hTask);  }

#ifndef HIDE_FROM_DOXYGEN
    const char* GetName() { return m_szName; }
#endif
         
    /// Retrieves string parameter value:

    /// \param szParameterName - full path to a parameter according parameter definition XML file.
    /// \param strVal - will contain string value upon return, if successful.
    /// return \a false if parameter not found.
    bool GetStringParameter(const char* szParameterName, std::string& strVal) {// const char* szVal; if(g_IDCDataGeneral.GetStringParameter(m_hTask, szParameterName, &szVal)) { strVal=szVal; return true; } return false;  
		const char *CStrVal;		
		bool ret = DiagSupportLib::GetCharParameter(szParameterName,CStrVal);
		if(ret)
			strVal = CStrVal;
		return ret;
	}

    /// Retrieves integer parameter value:

    /// \param szParameterName - full path to a parameter according parameter definition XML file.
    /// \param piPtr - an address where the value will be saved upon return.
    /// return \a false if parameter not found.
    bool GetIntParameter(const char* szParameterName, int* piPtr) { // return g_IDCDataGeneral.GetIntParameter(m_hTask, szParameterName, piPtr); 
		int pi;
		bool ret = DiagSupportLib::GetCharParameter(szParameterName, pi);
		if(ret)
			*piPtr = pi;
		return ret;
	}
		

    /// Retrieves floating point parameter value:

    /// \param szParameterName - full path to a parameter according parameter definition XML file.
    /// \param pfPtr - an address where the value will be saved upon return.
    /// return \a false if parameter not found.
    bool GetFloatParameter(const char* szParameterName, double* pfPtr) { // return g_IDCDataGeneral.GetFloatParameter(m_hTask, szParameterName, pfPtr); 
		double pf;
		bool ret = DiagSupportLib::GetCharParameter(szParameterName,pf);
		if(ret)
			*pfPtr = pf;
		
		return ret;
	}

    /// Returns guardband high value

    /// Returns guardband high value chosen by the user (smc_inernal only) in range of 0-400%.
    /// 100% is set as default. For customer version returns the value set in $HOME/.smc. 
    double GetGuardBandLow() { return 0.0;}//return g_IDCDataGeneral.GetGuardBandLow(this); }

    /// Returns guardband low value

    /// Returns guardband low value chosen by the user (smc_internal only) in range of 0-400%.
    /// 100% is set as default. For customer version returns the value set in $HOME/.smc. 
    double GetGuardBandHigh() { return 0.0;}//return g_IDCDataGeneral.GetGuardBandHigh(this);  }

    /// Returns the number of failed intermediate measurements

    /// Returns the number of intermediate measurements failed for this task
    /// during current run (i.e. for currently selected target, loop and repeat) up to calling moment.
    /// \note Not to be used with partallel task. Currently SMC doesn't associate
    /// reported failed measurement with particullar target board.
    int GetFailedMsrmntsCount() { return 0;}//g_IDCDataGeneral.GetFailedMsrmntsCount(m_hTask, 0);  }
//@}

/// \name Functions for parallel tasks
/// Unlike regular tasks, which work with a single board per run PARALLEL tasks can work with
/// all selected boards of their type during single run. Look for an example of usage \ref step4 "here".
//       ==============================
//@{

    /// Returns all selected targets for the task. Used for parallel tasks.

    /// This function is used for parallel tasks, which works with all selected targets per single run. (Versus
    /// regular asks which work on one target instrument per run.)
    /// \param pNumTargets - If returns \a true, then \a *pNumTargets will contain the number of all selected targets for this task
    /// \param parrTargets - If returns \a true, then \a *parrTargets will contain a pointer to an array of \a *pNumTargets 
    /// elements of STargetLocation type.
    /// No cleanup of parrTargets is necessary. The pointers of this array will be valid until the task is running.
    /// \note The task which processes multiple targets per run should assign keTR_PASSED or keTR_FAILED
    /// to STargetLocation::result member for \e each received board in arrpTargets before exit. \n \n
    /// Usage example:
    /// \code
    ///  {   
    ///      int numTargets;
    ///      STargetLocation* arrpTargets;
    ///      if(GetAllTargetsLocation(&numTargets, &arrpTargets))
    ///      {
    ///          for(int i=0; i<numTargets; i++)
    ///          {
    ///              slot = arrpTargets[i].slotID;
    ///              // do target processing.....
    ///              arrpTargets[i].result = keTR_PASSED;  // or keTR_FAILED
    ///          }
    ///       . . . . .
    /// \endcode
    /// IMPORTANT! After you call GetAllTargetLocations() SMC will consider your task as multitarget (parallel)
    /// and you are supposed to fill 'result' member of STargetLocation items received before return from runTask() function.
    /// In this case any result returned by runTask() function but keTR_ABORTED is ignored.\n
    /// \b Attention! Never call \b GetAllTargetLocations() for non-parallel task!
    bool GetAllTargetsLocation(int* pNumTargets, STargetLocation** parrTargets)
	{return 1;}
        //{  return g_IDCDataGeneral.GetAllTargetsLocation(m_hTask, pNumTargets, parrTargets); }

    /// Call this function when switching from one board to another.

    /// This function should be called when module change takes place when switching from 
    /// one board to another in parallel tasks to provide correct module (bucket) switching activities.
    /// For regular tasks (running on one board per call) SMC takes care itself about this.
    /// It is not necessary for task to track if switching the boards would switch also the module.
    /// ProcessModuleChange() remembers the last module and performs the check if current module has changed.
    /// So, there is no harm (and even it is advised) to call this function each time you switch to another board.
    /// \param idNewModule - the module of the board the task is switching to
    /// \return 0 - there was no need to switch module because currently active module is the same as requested.
    ///         1 - module has been changed successfully
    ///        -1 - module switching procedure failed. The error report is shown in SMC log window.
    int ProcessModuleChange(int idNewModule)
        {return 0;}  
	//{ return g_IDCDataGeneral.ProcessModuleChange(m_hTask, idNewModule); }
//@}

//      ==================================
/// \name Interface for PER-CHANNEL work
/// Per-channel work assumes that the task returns except the general output result (pass/fail) also 
/// the output result for each channel from the list selected by the User. \n
/// Look for an example of usage \ref step5 "here".
//@{

    /// returns the number of channels selected by the User

    /// In case if the task needs to know total number of selected channels in advance
    /// \return the total number of selected channels. If 0 is returned this should be interpreted as 
    /// "All channels selected". See note at GetFirstSelectedChannelID() for explanation.
    int GetNumberOfSelectedChannels()
		{  return 0; }	
        //{  return g_IDCDataGeneral.GetNumberOfSelectedChannels(m_hTask, -1); }
 
    // Iteration functions

    /// Iteration function. Returns the first selected channel

    /// \return Returns the first selected channel ID. Use returned value to pass to GetNextSelectedChannelID();
    /// If returned value is -1 this should be interpreted as "All channels selected". 
    /// See note for explanation.
    /// \note \e IMPORTANT! Unlike the task, which works with particular instrument, SMC has no information about total 
    /// number of channels for different instruments. That is why in some functions invalid return values are used to 
    /// identify "All channels" selection. For the same reason SMC can not check if channel IDs entered 
    /// by the User are in valid range for selected board type. The task is responsible for performing this validity check itself.
    /// See also the code example at SetChannelResult()
    int GetFirstSelectedChannelID()
        {  /*return g_IDCDataGeneral.GetNextSelectedChannelID(m_hTask, -1, -1);*/ return 0; }

    /// Iteration function. Returns the last selected channel

    /// \return Returns the last selected channel ID. If returned value is -1 this should be interpreted 
    /// the same way as for GetFirstSelectedChannelID().
    int GetLastSelectedChannelID()
        {  return 0; }
        //{  return g_IDCDataGeneral.GetLastSelectedChannelID(m_hTask, -1); }

    /// Iteration function. Iterates by selected channels. 

    /// Returns the channel selected next to the 'prevSelectedChannelID' 
    /// \param prevSelectedChannelID - is the value returned by GetFirstSelectedChannelID() or previous call
    /// to GetNextSelectedChannelID(); 
    /// \return Returns an integer ID of the next selected channel (in sorted order, incrementally)
    /// or -1 if no channel is selected higher than given 'prevSelectedChannelID'. 
    /// See note at GetFirstSelectedChannelID() for explanation. 
    int GetNextSelectedChannelID(int prevSelectedChannelID)
	{ return 0; }//return g_IDCDataGeneral.GetNextSelectedChannelID(m_hTask, prevSelectedChannelID, -1); }
 
    /// Set per-channel test results

    /// When working with channels separately the task is assumed to assign the test result for 
    /// each selected channel separately.
    /// \param result - the result of channel testing. Should be either keTR_PASSED or keTR_FAILED.
    /// \param channelID - the ID of tested channel
    /// \param slotID - the slot ID for currently testing board. Can be -1 for non-parallel task.
    /// \note For single-target tasks (i.e. which process single target during one RunTask() call)
    ///  slotID allowed to be set to -1. SMC will determine itself the correct slot.
    /// In case of multitarget (parallel processing) tasks (which use GetAllTargetsLocation() to get
    /// slot information for all selected targets) slotID must be set to their appropriate values.

    /// An example of usage per-channel functions:
    /// Suppose you have created for your task MyWrapper class derived  from CTaskBase.
    /// \code
///    void MyWrapper::RunTask()
///    {
///
///        // ....
///
///        bool bAllChannels = false;
///        teTaskResult result;
///
///        int idChannel = GetFirstSelectedChannelID();
///        if(idChannel < 0)
///        {
///            // if idCnannel is negative then all channels are selected
///            idChannel = 0;
///            bAllChannels = true;
///        }
///
///        // Suppose you know that your instrument has total 192 channels
///        while(idChannel >= 0   &&   idChannel < 192)
///        {
///            // do your measurements or whatever
///            // (do not forget to call ReportMsrmntResult() for flow control support)
///
///            // Set the measurement result  keTR_PASSED  or  keTR_FAILED  in the 'result' variable;
///            // and let the SMC set it by calling: 
///            SetChannelResult(result, idChannel);
///
///            // NOTE! For multitarget (parallel) tasks you have to call
///            //         SetChannelResult(result, idChannel, slotID);
///            // for each selected slot target.
///
///            if(bAllChannels)
///                idChannel++;
///            else
///                idChannel = GetNextSelectedChannelID(idChannel);
///        }
///
///        // ....
///        // ....
///
///        return keTR_PASSED; // or keTR_FAILED
///
///    }
///    \endcode
///    See also an \ref step5 "Example for Per-Channel Task".
    void SetChannelResult(teTaskResult result, int channelID, int slotID = -1)
        {  /* g_IDCDataGeneral.SetChannelResult(m_hTask, result, channelID, slotID, -1); */}

//@}


//       ===========================================
/// \name Interface for Progress Indication Support
/// If the task takes long time to run it can be a good idea to update the User about what is going on 
/// with progress indication. The progress bar with description can be shown n SMC status bar. 
/// The task can show progress of one or several consecutive stages of its work using the functions below.
//@{
    /// Starts the progress indication in SMC.

    /// Initializes SMC progress indication control with szText and make it indicate 0%.
    /// \param szText - the text string which will appear in SMC status bar till the end of this progress.
    /// NULL value will reset progress indicator to show nothing. 
		void SetProgressText(const char* szText) {}//g_IDCDataGeneral.SetProgressText(m_hTask, szText);  }


    /// Updates SMC progress indication control state. 

    /// The tasks, which use SMC progress indication control should call this to update indicated value in SMC.
    /// \param dPercentValue - the percents of the progress done. Should be in the range 0.0 - 100.0 
    /// SMC will round it if necessary to show only two digit after floating point to make the nuber easier to percieve.
		void SetProgressState(double dPercentValue) {} //g_IDCDataGeneral.SetProgressState(m_hTask, dPercentValue); }
//@}


/// \name Other...
//       ==========
//@{
    /// Calls an external executable from the task. The output is redirected to SMC log window.

    /// Use this CallExternalAPI() to call external executable instead of other ways to let SMC 
    /// to redirect its output to SMC log window. SMC will also allow to abort the task.

    /// Normally the tasks calling 3rd party executable might want to  
    /// call DisableFlowControl() from registerTask() function. However you can not doing that  called with and also allow SMC to abort the task. 

    /// However have in mind that if the User aborts the task SMC stops called executable by simply 
    /// killing the process at random point. Use it only if you have good reason to believe that it is not going to have 
    /// bad consequences for hardware. If you want to avoid it simply call
    /// DisableFlowControll() from registerTask() function for that task.
    /// \param szCommand - is a null-terminated command string of executable (with arguments if necessary).
    /// \param retValueForPass - is used to compare return value of executable, which should be interpreted as success.
    /// For example, the return value of CallExternalAPI("myTest", 0) will be equivalent to
    /// \code
    /// return (0 == system("myTest")  ?  keTR_PASSED  :  keTR_FAILED);
    /// \endcode
    /// (Please make sure 'retValueForPass' does not interfere with some system error code returns);\n
    /// Look \ref step6 "here" to see an example of usage.
    /// \return Returns keTR_PASSED, keTR_FAILED or keTR_ABORTED in case of execution failure (or aborted by User
    /// if flow control is enabled for this task).
    teTaskResult CallExternalAPI(const char* szCommand, int retValueForPass)  
          {  //int d=retValueForPass; return (teTaskResult)g_IDCDataGeneral.CallExternalAPI(m_hTask, szCommand, &d);  
			  return (retValueForPass == system(szCommand)  ?  keTR_PASSED  :  keTR_FAILED);
		  }
//@}
};


#endif  // __TASK_BASE__H__
