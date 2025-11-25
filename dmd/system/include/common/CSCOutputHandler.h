#ifndef INCLUDE_COMMON_CSCOUTPUTHANDLER_H_HEADER_INCLUDED_C01E32D8
#define INCLUDE_COMMON_CSCOUTPUTHANDLER_H_HEADER_INCLUDED_C01E32D8

#include <string>
#if defined(_MSC_VER)
#include <Windows.h>
#pragma warning(disable : 4100)
#else
#include <pthread.h>
#endif
#include "CSCMessageTypes.h"

// *********************************************************************
// Name
//         CSCOutputHandler
// Description
//         The base class for all output handlers. It is abstract class.
// *********************************************************************
class CSCOutputHandler
{
 public:
   // *********************************************************************
   // Name
   //       output
   // Synopsis
   //       output(CSCMsgType type, const std::string &msg)
   // Description
   //       output the message to all handlers have been registered.
   // Return:
   //        None.
   // Arguments:
   //       CSCMsgType  type - the message type to be display on certain
   // handlers.
   //       const char * format - the message formatter.
   // **********************************************************************
   virtual void output(csc::CSCMsgType type, const std::string &msg) = 0;

   // this is for closing different file handler. The file handler class
   // need override this func.  
   virtual bool isSameType(csc::CSCMsgType type) { return false;}

   // this is for socket handler compare.
   virtual bool isMatch(int fd) { return false;}

   // this is to close the file handler. For other handler, just do nothing.
   virtual void close() {};

   inline static void setOutputLevel(csc::CSCMsgType level) { m_outputLevel = level; }

   inline static csc::CSCMsgType getOutputLevel() { return m_outputLevel; }

   CSCOutputHandler() ;

   virtual ~CSCOutputHandler() ;

   void lock() {
#if defined(_MSC_VER)
      ::EnterCriticalSection(&m_outputCritical);
#else
      ::pthread_mutex_lock(&m_outputMutex);
#endif
   };

   void unlock() {
#if defined(_MSC_VER)
      ::LeaveCriticalSection(&m_outputCritical);
#else
      ::pthread_mutex_unlock(&m_outputMutex);
#endif
   };

 protected:
#if defined(_MSC_VER)
   CRITICAL_SECTION m_outputCritical;
#else
   pthread_mutex_t m_outputMutex;
#endif

 private:
   static csc::CSCMsgType m_outputLevel;
};

#endif /* INCLUDE_COMMON_CSCOUTPUTHANDLER_H_HEADER_INCLUDED_C01E32D8 */
