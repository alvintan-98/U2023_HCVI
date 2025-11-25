#include <time.h>
#include "CSCFileHandler.h"

using namespace std;
using namespace csc;

//##ModelId=3FFB00E3034D
void CSCFileHandler::output(CSCMsgType msgType, const string &msg)
{
    if (msgType == csc::Error_T ||
        msgType == csc::Warning_T ) {
        // when create the file handler, debug file use Message_T.
        // so convert the Error_T and Warning_T to Message_T.
        msgType = csc::Message_T;
    }
    if ( msgType == m_msgType ) {
        if ( m_fstream.is_open()) {
            m_fstream << msg;
        }
    }
}

//##ModelId=3FFB00E30357
CSCFileHandler::CSCFileHandler(CSCMsgType msgType, const string &filename)
{
    m_msgType = msgType;
    m_file = filename;
}


//##ModelId=3FFB00E3036C
CSCFileHandler::~CSCFileHandler()
{
}


//##ModelId=3FFB00E30361
bool CSCFileHandler::isSameType(CSCMsgType type)
{
    if ( m_msgType == type ) {
        return true;
    }
    else {
        return false;
    }
}

//##ModelId=40C4F19603CA
void CSCFileHandler::close()
{
		if ( m_fstream.is_open()) {
				m_fstream.close();
		}
}
