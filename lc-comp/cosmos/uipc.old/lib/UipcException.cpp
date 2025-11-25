#include "UipcException.h"

using namespace std;
using namespace LTXC::Uipc;


CommsException::CommsException(const string& message) throw()
    : message(message)
{
}


CommsException::~CommsException() throw()
{
}


void CommsException::addContext(const string& extra)
{
    message += extra;
}


const char* CommsException::what() const throw()
{
    return message.c_str();
}


NotImplementedException::NotImplementedException(const string& message) throw()
    : message(message)
{
}


NotImplementedException::~NotImplementedException() throw()
{
}


const char* NotImplementedException::what() const throw()
{
    return message.c_str();
}


RemoteException::RemoteException(const string& message) throw()
    : message(message)
{
}


RemoteException::~RemoteException() throw()
{
}


const char* RemoteException::what() const throw()
{
    return message.c_str();
}
