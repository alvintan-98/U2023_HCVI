#include "CErrorException.h"

using namespace std;

CSCErrorException::CSCErrorException(const std::string &message_in) 
  :CSCException( message_in)
{
}

CSCErrorException::CSCErrorException()
{
}

CSCErrorException::~CSCErrorException() throw()
{
}

std::string CSCErrorException::getMessage()
{
    string message;
    message = CSCException::getMessage();
    if (CSCException::m_component.empty()) {
        message = "CSCERROR: " + message;
    }
    else {
        message = "CSCERROR:" + m_component + ": " + message;
    }

    return message;
}

