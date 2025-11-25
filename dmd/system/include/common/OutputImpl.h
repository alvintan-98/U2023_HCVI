#ifndef INCLUDE_EXEUTIL_OUTPUTIMPL_H_HEADER_INCLUDED_C0BD2F86
#define INCLUDE_EXEUTIL_OUTPUTIMPL_H_HEADER_INCLUDED_C0BD2F86
#include "CSCOutputHandler.h"
#include <vector>
#if defined(_MSC_VER)
#include <Windows.h>
#else
#include <pthread.h>
#endif
#include "stdarg.h"
#include "CscDmdApi.h"

// **********************************************************************
// CLASS
//     CSCOutputImpl
// Description:
//     The implementation class output messages.
// *********************************************************************
class CSCOutputImpl
{
 public:
   // Name
   // close
   // 
   // Description
   // This API close the output destination file. All output goes to the
   // stdout, not to a file. If there is no file opened, it just do nothing.
   // 
   // Synopsis
   // Void cscExec->close(enum CSCOutputTypes type);
   // 
   // Return value
   // NONE.
   // 
   // Arguments
   // outputDes  - Enum CSCOutputs {DATALOG, SUMMARY, DEBUG, SCRIPT};
   // 
   // Example
   // user_main() {
   // cscExec->open(DATALOG, "mylog");
   // cscExec->close(DATALOG);
   // }
   void close(csc::CSCOutputTypes type);


   // Name
   // debugprintf
   // 
   // Description
   // Output the message to the datalog file or screen or both. By default,
   // it goes to the stdout. If need generate the report file, which includes
   // the internal diagnose message, all information on the screen will goes
   // to the report file.
   // 
   // Synopsis
   // void cscExec->debugprintf(CSCMessageType msgType, char *format, …);
   // 
   // Return value
   //  none
   // Arguments
   // format - the format to be display. It is same as the printf() format.
   // 
   // Example
   // user_main() {
   // cscExec->debugprintf("File %s, Line %d", _FILE_,  _LINE_);
   // }
   void debugprintf(CSC::DMD::CSCMessageType msgType, const char *format, ...);

   void debugprintf(const char *format, ...);

   // output the message for all handlers.
   void output(csc::CSCMsgType type, const char *format, ...);
   bool isLogOn() { return m_logF; }

   void setLogOn(bool flag) { m_logF = flag; }

   void setDebugOn(bool flag) { m_debugF = flag; }

   bool isDebugOn() { return m_debugF; }

   virtual ~CSCOutputImpl();

   static CSCOutputImpl * getInstance();

	void lock() {
#if defined(_MSC_VER)
		::EnterCriticalSection(&m_handlersCritical);
#else
		::pthread_mutex_lock(&m_handlersMutex);
#endif
	}

	void unlock() {
#if defined(_MSC_VER)
		::LeaveCriticalSection(&m_handlersCritical);
#else
		::pthread_mutex_unlock(&m_handlersMutex);
#endif
	}

    void _output(csc::CSCMsgType type, std::vector<int>*excludeFds,
	  std::vector<int>*exclusiveFds, const char *format, va_list pvar);
private:
    CSCOutputImpl();

    static CSCOutputImpl *m_instance;

	std::vector <CSCOutputHandler *> m_handlers;
#if defined(_MSC_VER)
	CRITICAL_SECTION m_handlersCritical;
#else
	pthread_mutex_t m_handlersMutex;
#endif

    bool m_logF;
    bool m_debugF;
};



#endif /* INCLUDE_EXEUTIL_OUTPUTIMPL_H_HEADER_INCLUDED_C0BD2F86 */
