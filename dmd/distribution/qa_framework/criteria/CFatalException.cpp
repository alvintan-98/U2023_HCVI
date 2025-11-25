#include "CFatalException.h"

using namespace std;

CSCFatalException::CSCFatalException(const std::string &message_in):
  CSCException( message_in)
{
  
}
CSCFatalException::CSCFatalException()
{
}
CSCFatalException::~CSCFatalException() throw()
{

}

std::string CSCFatalException::getMessage()
{
    string message;
    message = CSCException::getMessage();
    if (m_component.empty() ) {
        message = "CSCFATAL: " + message;
    }
    else {
        message = "CSCFATAL:" + m_component + ": " + message;
    }
    return message;
}

