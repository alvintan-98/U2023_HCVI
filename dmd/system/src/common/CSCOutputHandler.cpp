#include "CSCOutputHandler.h"

csc::CSCMsgType CSCOutputHandler::m_outputLevel = csc::Message_T;
//##ModelId=3FE1E09000CA
CSCOutputHandler::CSCOutputHandler()
{
#if defined(_MSC_VER)
	::InitializeCriticalSection(&m_outputCritical);
#else
	::pthread_mutexattr_t attr;
	::pthread_mutexattr_init(&attr);
	::pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE_NP);
	::pthread_mutex_init(&m_outputMutex, &attr);
#endif
}


//##ModelId=3FE1E090016A
CSCOutputHandler::~CSCOutputHandler()
{
#if defined(_MSC_VER)
	DeleteCriticalSection(&m_outputCritical);
#endif
}

