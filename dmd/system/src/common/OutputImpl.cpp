#include "OutputImpl.h"
#include "CException.h"
#include "fstream"


#include <cstdlib>

CSCOutputImpl   *CSCOutputImpl::m_instance = 0;


using namespace csc;
using namespace std;

const int MAX_BUF = 8096;

// this is for file handler.
void CSCOutputImpl::close(csc::CSCOutputTypes outputDes)
{
       CSCMsgType type = csc::Message_T;
    
        switch (outputDes) {
        case CSC_DEBUG:
            type = csc::Message_T;
            break;
        case CSC_SUMMARY:
            type = csc::Summary_T;
            break;
        case CSC_SCRIPT:
            type = csc::Script_T;
            break;
        default:
            break;
        }
        vector <CSCOutputHandler *>::iterator pos;
    
		lock();
        for ( pos = m_handlers.begin(); pos != m_handlers.end(); ++pos) {
              if ( (*pos)->isSameType(type) == true ) {
                   (*pos)->close();
                   delete (*pos);
                   m_handlers.erase(pos);
					unlock();
                   return;
               }
        }
		unlock();
}


void CSCOutputImpl::debugprintf(const char *format, ...)
{
	va_list pvar;

	va_start(pvar, format);
	_output(csc::Message_T, 0, 0, format, pvar);
	va_end(pvar);
}
#if 0
void CSCOutputImpl::debugprintf(CSCMessageType msgType, const char *format, ...)
{
   // CSCOutputMessage *msg = CSCDebugMessage::getInstance();
    va_list pvar;

    va_start(pvar, format);
    switch (msgType) {
    case Error:
     //   msg->output(csc::Error_T, format, pvar);
        _output(csc::Error_T, 0, 0, format, pvar);
        break;
    case Warning:
        // msg->output(csc::Warning_T, format, pvar);
        _output(csc::Warning_T, 0, 0, format, pvar);
        break;
    case Message:
    default:
        // msg->output(csc::Message_T, format, pvar);
        _output(csc::Message_T, 0, 0, format, pvar);
        break;
    }
    va_end(pvar);
}
#endif
CSCOutputImpl::CSCOutputImpl()
{
	m_logF = false;
	m_debugF = false;
    // Initialize the pause object
#if defined(_MSC_VER)
	::InitializeCriticalSection(&m_handlersCritical);
#else
	::pthread_mutexattr_t attr;
	::pthread_mutexattr_init(&attr);
	::pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE_NP);
	::pthread_mutex_init(&m_handlersMutex, &attr);
#endif
}


CSCOutputImpl::~CSCOutputImpl()
{
    // close the opened file.
    close(csc::CSC_SUMMARY);
}

CSCOutputImpl *CSCOutputImpl::getInstance()
{
    if (m_instance == 0) {
        m_instance = new CSCOutputImpl;
    }
    return m_instance;
}

void CSCOutputImpl::output(CSCMsgType type, const char *format, ...)
{
    // only output high level message. It normaly the error/warning message.
    if ( type < CSCOutputHandler::getOutputLevel() )
        return;

    va_list pvar;
    va_start(pvar, format);
    _output(type, 0, 0, format, pvar);
    va_end(pvar);
}

void CSCOutputImpl::_output(CSCMsgType type, std::vector<int>*excludeFds,
  std::vector<int>*exclusiveFds, const char *format, va_list pvar) 
{
    vector <CSCOutputHandler *>::iterator pos;

    char *buf;
	int size = MAX_BUF;
   
	buf = (char *) malloc(size);
	if (buf == 0) {
		return;
	}
#ifndef CODEMAN
    // only output high level message. It normaly the error/warning message.
    if ( type < CSCOutputHandler::getOutputLevel() ) {
	    return;
    }
#endif
#if defined(_MSC_VER)
#pragma warning(disable : 4127)
#endif
	while ( 1 ) {
#if defined(_MSC_VER)
    	int n = _vsnprintf(buf, size, format, pvar);
#else
    	int n = vsnprintf(buf, size, format, pvar);
#endif
		if ( n <= -1 || n >= size ) {
			// oversize.
			size += MAX_BUF;
			buf = (char *)realloc(buf, size);
			if ( buf == 0 ) {
				return;
			}
		}
		else {
			break;
		}
	}
	lock();
	if (exclusiveFds != 0) {
		for ( pos = m_handlers.begin(); pos != m_handlers.end(); ++pos) {
			for (std::vector<int>::const_iterator fdpos = exclusiveFds->
			  begin(); fdpos != exclusiveFds->end(); ++fdpos) {
				if ((*pos)->isMatch(*fdpos) == true) {
				   	(*pos)->output(type, buf);
					break;
				}
			}
		}
	}
	for ( pos = m_handlers.begin(); pos != m_handlers.end(); ++pos) {
		if (excludeFds != 0) {
			for (std::vector<int>::const_iterator fdpos = excludeFds->begin();
			  fdpos != excludeFds->end(); ++fdpos) {
				if ((*pos)->isMatch(*fdpos) == true) {
					break;
				} else {
					(*pos)->output(type, buf);
				}
			}
		} else {
			(*pos)->output(type, buf);
		}
    }
	unlock();
	free(buf);
}
