#include "CWarningException.h"

using namespace std;


CSCWarningException::CSCWarningException(const std::string &message_in):
  CSCException( message_in)
{
	setFile(__FILE__); 
	setLine(__LINE__);
}

//##ModelId=3F1D7E830245
CSCWarningException::CSCWarningException()
{
	setFile(__FILE__);
	setLine(__LINE__);
}

//##ModelId=3EBAEC830131
CSCWarningException::~CSCWarningException() throw()
{                                           
}

//##ModelId=3FC2927300DB
std::string CSCWarningException::getMessage()
{
    string message;
    message = CSCException::getMessage();
    if ( m_component.empty() ) {
        message = "CSCWARNING: " + message;
    }
    else {
        message = "CSCWARNING:" + m_component + ": " + message;
    }
    return message;
}
